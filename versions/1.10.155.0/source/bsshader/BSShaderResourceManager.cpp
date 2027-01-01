#include "f4_common.h"
#include <windows.h>
#include "MemoryManager.h"
#include <stdlib.h>
#include "BSSpinLock.h"
#include <type_traits>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x1428e0730
// BSShaderResourceManager::CreateTriShape   bsshaderresourcemanager.cpp:40
namespace f4m_1428e0740 {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_CreateTriShape(void*);

void* BSShaderResourceManager_CreateTriShape(void) {
    return BSGraphics_Renderer_CreateTriShape(&BSGraphics_gRenderer);
}
}   // namespace f4m_1428e0740

// @f4 0x1428e0750
// BSShaderResourceManager::CreateTriShape   bsshaderresourcemanager.cpp:46
namespace f4m_1428e0760 {
void BSGraphics_Utility_CreateTriShape(unsigned int, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

void BSShaderResourceManager_CreateTriShape_2(void*, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6)
{
	BSGraphics_Utility_CreateTriShape((unsigned int)auiArg1, auiArg6, auiArg2, auiArg3, auiArg4, 0, 0, 0, 0, auiArg5, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_1428e0760

// @f4 0x1428e07c0
// BSShaderResourceManager::CreateTriShape   bsshaderresourcemanager.cpp:53
namespace f4m_1428e07d0 {
class BSShaderResourceManager;

void* BSGraphics_Utility_CreateTriShape(uint32_t a, void* b, uint32_t c, void* p4, void* p5, void* p6, void* p7, void* p8, void* p9, void* p10, void* p11, void* p12, void* p13, void* p14, void* p15, bool p16);  // the renderer's creation call behind this slot

// src: RTTI (slot 1 of BSShaderResourceManager's vtable); the function's name is not known. It forwards all its
// arguments to BSGraphics_Utility_CreateTriShape unchanged.
void* BSShaderResourceManager_CreateTriShape_3(BSShaderResourceManager* manager, uint32_t a, void* b, uint32_t c, void* p4, void* p5, void* p6, void* p7, void* p8, void* p9, void* p10, void* p11, void* p12, void* p13, void* p14, void* p15, bool p16)
{
    return BSGraphics_Utility_CreateTriShape(a, b, c, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15, p16);
}
}   // namespace f4m_1428e07d0

// @f4 0x1428e0890
// BSShaderResourceManager::CreateTriShapeRendererData   bsshaderresourcemanager.cpp:59
namespace f4m_1428e08a0 {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_CreateTriShape_2(void*);

void* BSShaderResourceManager_CreateTriShapeRendererData(void) {
    return BSGraphics_Renderer_CreateTriShape_2(&BSGraphics_gRenderer);
}
}   // namespace f4m_1428e08a0

// @f4 0x1428e08b0
// BSShaderResourceManager::CreateSubIndexTriShape   bsshaderresourcemanager.cpp:66
namespace f4m_1428e08c0 {
void BSGraphics_Utility_CreateSubIndexTriShape(int a, int b, void* c, int d, void* e, void* f, void* g, void* h, void* i, void* j, void* k,
                   void* l, void* m, void* n, void* o, void* p);

// src: reasoned name (forwards every argument but the first to the worker)
void BSShaderResourceManager_CreateSubIndexTriShape(void* owner, int a, int b, void* c, int d, void* e, void* f, void* g, void* h, void* i, void* j,
                   void* k, void* l, void* m, void* n, void* o, void* p)
{
    BSGraphics_Utility_CreateSubIndexTriShape(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p);
}
}   // namespace f4m_1428e08c0

// @f4 0x1428e0980
// BSShaderResourceManager::IncRefTriShape   bsshaderresourcemanager.cpp:72
namespace f4m_1428e0990 {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_IncRef(void*);

void* BSShaderResourceManager_IncRefTriShape(void) {
    return BSGraphics_Renderer_IncRef(&BSGraphics_gRenderer);
}
}   // namespace f4m_1428e0990

// @f4 0x1428e09a0
// BSShaderResourceManager::DecRefTriShape   bsshaderresourcemanager.cpp:78
namespace f4m_1428e09b0 {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_DecRef(void*);

void* BSShaderResourceManager_DecRefTriShape(void) {
    return BSGraphics_Renderer_DecRef(&BSGraphics_gRenderer);
}
}   // namespace f4m_1428e09b0

// @f4 0x1428e09c0
// BSShaderResourceManager::CreateDynamicTriShape   bsshaderresourcemanager.cpp:84
namespace f4m_1428e09d0 {
class BSShaderResourceManager;

void* BSGraphics_Utility_CreateDynamicTriShape(uint32_t a, uint32_t b, void* c, void* d, void* e, void* f, void* g, void* h, void* i, void* j, void* k,
                    void* l, void* m, void* n, void* o, void* p);  // the renderer's creation call behind this slot

// src: RTTI (slot 9 of BSShaderResourceManager's vtable); the function's name is not known. It forwards its
// arguments to BSGraphics_Utility_CreateDynamicTriShape in that call's order, with the parameters this slot does not take left at 0.
void* BSShaderResourceManager_CreateDynamicTriShape(BSShaderResourceManager* manager, uint32_t a, uint32_t b, void* d, void* e, void* f, void* k, void* c)
{
    return BSGraphics_Utility_CreateDynamicTriShape(a, b, c, d, e, f, 0, 0, 0, 0, k, 0, 0, 0, 0, 0);
}
}   // namespace f4m_1428e09d0

// @f4 0x1428e0a50
// BSShaderResourceManager::CreateDynamicTriShape   bsshaderresourcemanager.cpp:91
namespace f4m_1428e0a60 {
// The worker that performs the operation with the forwarded arguments.
void BSGraphics_Utility_CreateDynamicTriShape(uint32_t a1, uint32_t a2, void* a3, uint32_t a4,
                   uint64_t a5, uint64_t a6, uint64_t a7, uint64_t a8,
                   uint64_t a9, uint64_t a10, uint64_t a11, uint64_t a12,
                   uint64_t a13, uint64_t a14, uint64_t a15, uint64_t a16);

// Forwards the operation's arguments to the worker.
void BSShaderResourceManager_CreateDynamicTriShape_2(uint32_t a1, uint32_t a2, uint32_t a3, void* a4,
                   uint32_t a5,
                   uint64_t a6, uint64_t a7, uint64_t a8, uint64_t a9,
                   uint64_t a10, uint64_t a11, uint64_t a12, uint64_t a13,
                   uint64_t a14, uint64_t a15, uint64_t a16, uint64_t a17)
{
    BSGraphics_Utility_CreateDynamicTriShape(a2, a3, a4, a5,
                  a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17);
}
}   // namespace f4m_1428e0a60

// @f4 0x1428e0b20
// BSShaderResourceManager::IncRefDynamicTriShape   bsshaderresourcemanager.cpp:97
namespace f4m_1428e0b30 {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_IncRef_2(void*);

void* BSShaderResourceManager_IncRefDynamicTriShape(void) {
    return BSGraphics_Renderer_IncRef_2(&BSGraphics_gRenderer);
}
}   // namespace f4m_1428e0b30

// @f4 0x1428e0b40
// BSShaderResourceManager::DecRefDynamicTriShape   bsshaderresourcemanager.cpp:103
namespace f4m_1428e0b50 {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_DecRef_2(void*);

void* BSShaderResourceManager_DecRefDynamicTriShape(void) {
    return BSGraphics_Renderer_DecRef_2(&BSGraphics_gRenderer);
}
}   // namespace f4m_1428e0b50

// @f4 0x1428e0b60
// BSShaderResourceManager::ConvertBSTriShapeToBSDynamicTriShape   bsshaderresourcemanager.cpp:115
namespace f4m_1428e0b70 {
struct Node_1428e0b70;
struct Leaf_1428e0b70;

class Object_1428e0b70 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node_1428e0b70* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual Leaf_1428e0b70* unk50();
};

struct Node_1428e0b70 {
    uint8_t unk00[0x128];
    Object_1428e0b70** children;    
    uint16_t capacity;              
    uint16_t count;                 
};

struct Leaf_1428e0b70 {
    uint8_t unk00[0x140];
    void* unk140;                   
};

class Visitor_1428e0b70 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(Node_1428e0b70* node, void* arg);
};

void* BSGraphics_Utility_ConvertBSTriShapeToBSDynamicTriShape(Leaf_1428e0b70* leaf, void* arg);

void BSShaderResourceManager_ConvertBSTriShapeToBSDynamicTriShape(Visitor_1428e0b70* visitor, Node_1428e0b70* node, void* arg)
{
    for (uint32_t i = 0; i < node->count; ++i) {
        Object_1428e0b70* child = node->children[i];
        if (!child)
            continue;

        Node_1428e0b70* childNode = child->unk20();
        Leaf_1428e0b70* childLeaf = child->unk50();

        if (childNode) {
            visitor->unk60(childNode, arg);
        } else if (childLeaf && childLeaf->unk140 != 0) {
            void** vtable = *(void***)node;
            void* result = BSGraphics_Utility_ConvertBSTriShapeToBSDynamicTriShape(childLeaf, arg);
            ((void (*)(Node_1428e0b70*, uint32_t, void*))vtable[0x208 / 8])(node, i, result);
        }
    }
}
}   // namespace f4m_1428e0b70

// @f4 0x1428e0c30
// BSShaderResourceManager::ApplyMaterials   bsshaderresourcemanager.cpp:134
namespace f4m_1428e0c40 {
// src: PC_PDB_2019 void BSShaderResourceManager::ApplyMaterials(NiAVObject*) (bsshaderresourcemanager.cpp:134, vtable slot 13)
struct BSShaderData {
    static void ApplyMaterials(void* object);
};

struct BSShaderResourceManager {
    void ApplyMaterials(void* object);
};

void BSShaderResourceManager::ApplyMaterials(void* object)
{
    BSShaderData::ApplyMaterials(object);
}
}   // namespace f4m_1428e0c40

// @f4 0x1428e0c40
// BSShaderResourceManager::SetTriShapeStreamDynamicFlags   bsshaderresourcemanager.cpp:139
namespace f4m_1428e0c50 {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_SetTriShapeStreamDynamicFlags(void*);

void* BSShaderResourceManager_SetTriShapeStreamDynamicFlags(void) {
    return BSGraphics_Renderer_SetTriShapeStreamDynamicFlags(&BSGraphics_gRenderer);
}
}   // namespace f4m_1428e0c50

// @f4 0x1428e0c60
// BSShaderResourceManager::CreateParticleShape   bsshaderresourcemanager.cpp:148
namespace f4m_1428e0c70 {
class BSShaderResourceManager;

int BSShaderResourceManager_CreateParticleShape(const BSShaderResourceManager*)
{
    return 0;
}
}   // namespace f4m_1428e0c70

// @f4 0x1428e0c70
// BSShaderResourceManager::IncRefParticleShape   bsshaderresourcemanager.cpp:153
namespace f4m_1428e0c80 {
class BSShaderResourceManager;

void BSShaderResourceManager_IncRefParticleShape(BSShaderResourceManager*)
{
}
}   // namespace f4m_1428e0c80

// @f4 0x1428e0c80
// BSShaderResourceManager::DecRefParticleShape   bsshaderresourcemanager.cpp:157
namespace f4m_1428e0c90 {
class BSShaderResourceManager;

void BSShaderResourceManager_DecRefParticleShape(BSShaderResourceManager*)
{
}
}   // namespace f4m_1428e0c90

// @f4 0x1428e0c90
// BSShaderResourceManager::CreateLineShape   bsshaderresourcemanager.cpp:165
namespace f4m_1428e0ca0 {
class BSShaderResourceManager;

void* BSGraphics_Utility_CreateLineShape(uint32_t a, void* b, uint32_t c, void* p4, void* p5, void* p6, void* p7, void* p8, void* p9, void* p10, void* p11, void* p12, void* p13, void* p14, void* p15);  // the renderer's creation call behind this slot

// src: RTTI (slot 18 of BSShaderResourceManager's vtable); the function's name is not known. It forwards all its
// arguments to BSGraphics_Utility_CreateLineShape unchanged.
void* BSShaderResourceManager_CreateLineShape(BSShaderResourceManager* manager, uint32_t a, void* b, uint32_t c, void* p4, void* p5, void* p6, void* p7, void* p8, void* p9, void* p10, void* p11, void* p12, void* p13, void* p14, void* p15)
{
    return BSGraphics_Utility_CreateLineShape(a, b, c, p4, p5, p6, p7, p8, p9, p10, p11, p12, p13, p14, p15);
}
}   // namespace f4m_1428e0ca0

// @f4 0x1428e0d60
// BSShaderResourceManager::CreateDynamicLineShape   bsshaderresourcemanager.cpp:172
namespace f4m_1428e0d70 {
// The worker that performs the operation with the forwarded arguments.
void BSGraphics_Utility_CreateDynamicLineShape(uint32_t a1, uint32_t a2, void* a3, uint32_t a4,
                   uint64_t a5, uint64_t a6, uint64_t a7, uint64_t a8,
                   uint64_t a9, uint64_t a10, uint64_t a11, uint64_t a12,
                   uint64_t a13, uint64_t a14, uint64_t a15, uint64_t a16);

// Forwards the operation's arguments to the worker.
void BSShaderResourceManager_CreateDynamicLineShape(uint32_t a1, uint32_t a2, uint32_t a3, void* a4,
                   uint32_t a5,
                   uint64_t a6, uint64_t a7, uint64_t a8, uint64_t a9,
                   uint64_t a10, uint64_t a11, uint64_t a12, uint64_t a13,
                   uint64_t a14, uint64_t a15, uint64_t a16, uint64_t a17)
{
    BSGraphics_Utility_CreateDynamicLineShape(a2, a3, a4, a5,
                  a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17);
}
}   // namespace f4m_1428e0d70

// @f4 0x1428e0e30
// BSShaderResourceManager::CreateDynamicLineShape   bsshaderresourcemanager.cpp:178
namespace f4m_1428e0e40 {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_CreateDynamicLineShape(void*);

void* BSShaderResourceManager_CreateDynamicLineShape_2(void) {
    return BSGraphics_Renderer_CreateDynamicLineShape(&BSGraphics_gRenderer);
}
}   // namespace f4m_1428e0e40

// @f4 0x1428e0e50
// BSShaderResourceManager::CreateDynamicLineShape   bsshaderresourcemanager.cpp:184
namespace f4m_1428e0e60 {
class BSShaderResourceManager;

void* BSGraphics_Utility_CreateDynamicLineShape(uint32_t a, uint32_t b, void* c, void* d, void* e, void* f, void* g, void* h, void* i, void* j, void* k,
                    void* l, void* m, void* n, void* o, void* p);  // the renderer's creation call behind this slot

// src: RTTI (slot 19 of BSShaderResourceManager's vtable); the function's name is not known. It forwards its
// arguments to BSGraphics_Utility_CreateDynamicLineShape in that call's order, with the parameters this slot does not take left at 0.
void* BSShaderResourceManager_CreateDynamicLineShape_3(BSShaderResourceManager* manager, uint32_t a, uint32_t b, void* d, void* e, void* f, void* k, void* c)
{
    return BSGraphics_Utility_CreateDynamicLineShape(a, b, c, d, e, f, 0, 0, 0, 0, k, 0, 0, 0, 0, 0);
}
}   // namespace f4m_1428e0e60

// @f4 0x1428e0ee0
// BSShaderResourceManager::IncRefLines   bsshaderresourcemanager.cpp:202
namespace f4m_1428e0ef0 {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_IncRef_3(void*);

void* BSShaderResourceManager_IncRefLines(void) {
    return BSGraphics_Renderer_IncRef_3(&BSGraphics_gRenderer);
}
}   // namespace f4m_1428e0ef0

// @f4 0x1428e0f00
// BSShaderResourceManager::DecRefLines   bsshaderresourcemanager.cpp:208
namespace f4m_1428e0f10 {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_DecRef_3(void*);

void* BSShaderResourceManager_DecRefLines(void) {
    return BSGraphics_Renderer_DecRef_3(&BSGraphics_gRenderer);
}
}   // namespace f4m_1428e0f10

// @f4 0x1428e0f20
// BSShaderResourceManager::IncRefDynamicLines   bsshaderresourcemanager.cpp:190
namespace f4m_1428e0f30 {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_IncRef_4(void*);

void* BSShaderResourceManager_IncRefDynamicLines(void) {
    return BSGraphics_Renderer_IncRef_4(&BSGraphics_gRenderer);
}
}   // namespace f4m_1428e0f30

// @f4 0x1428e0f40
// BSShaderResourceManager::DecRefDynamicLines   bsshaderresourcemanager.cpp:196
namespace f4m_1428e0f50 {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_DecRef_4(void*);

void* BSShaderResourceManager_DecRefDynamicLines(void) {
    return BSGraphics_Renderer_DecRef_4(&BSGraphics_gRenderer);
}
}   // namespace f4m_1428e0f50

// @f4 0x1428e0f60
// BSShaderResourceManager::LoadTexture   bsshaderresourcemanager.cpp:214
namespace f4m_1428e0f70 {
struct Resource_1428e0f70
{
    char pad00[0x3d];
    uint8_t value;              // 0x3d
};

struct Request_1428e0f70
{
    char pad00[0x18];
    uint32_t flags;             // 0x18
    char pad1c[0x30 - 0x1c];
    char name[8];               // 0x30
    Resource_1428e0f70* resource; // 0x38
    uint8_t priority;           // 0x40
    uint8_t pad41;
    uint8_t options;            // 0x42

    bool IsPinned() const { return (flags >> 6) & 1; }
};

struct Temp_FUN_141b93a00;
Temp_FUN_141b93a00* BSResourceNiBinaryStream_ctor(Temp_FUN_141b93a00* self, void* name, bool flag, void* extra) throw();

// A temporary object; its destructor is BSResourceNiBinaryStream_dtor.
struct Temp_FUN_141b93a00
{
    ~Temp_FUN_141b93a00() throw();

    char data[0x30];
};

extern char BSGraphics_gRenderer;
void BSGraphics_Renderer_SetTextureLoadLevel(void* manager, uint8_t value) throw();
Resource_1428e0f70* BSGraphics_Renderer_CreateTextureFromStream(void* manager, Temp_FUN_141b93a00* temp, bool a, bool b, bool c) throw();
bool BSGraphics_Renderer_CanTextureDegrade(void* manager, Resource_1428e0f70* resource) throw();

class BSShaderResourceManager
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void BSShaderResourceManager_LoadTexture(Request_1428e0f70* request);     // slot 26
};

void BSShaderResourceManager::BSShaderResourceManager_LoadTexture(Request_1428e0f70* request)
{
    Temp_FUN_141b93a00 temp;
    BSResourceNiBinaryStream_ctor(&temp, request->name, true, 0);
    BSGraphics_Renderer_SetTextureLoadLevel(&BSGraphics_gRenderer, request->priority);
    bool pinned = request->IsPinned();
    Resource_1428e0f70* resource = BSGraphics_Renderer_CreateTextureFromStream(&BSGraphics_gRenderer, &temp, request->options & 1, (request->options >> 1) & 1, pinned);
    request->resource = resource;
    if (resource)
    {
        if (request->IsPinned() && BSGraphics_Renderer_CanTextureDegrade(&BSGraphics_gRenderer, resource))
            request->flags |= 0x40;
        else
            request->flags &= ~0x40;
        request->priority = resource->value;
        BSGraphics_Renderer_SetTextureLoadLevel(&BSGraphics_gRenderer, 0);
    }
}
}   // namespace f4m_1428e0f70

// @f4 0x1428e1030
// BSShaderResourceManager::CreateStreamingTexture   bsshaderresourcemanager.cpp:228
namespace f4m_1428e1040 {
class BSShaderResourceManager;

extern char BSGraphics_gRenderer;  // the renderer the data is registered with

// src: reasoned layout from this function: a BSGeometry (its flags at +0x18, renderer data at +0x38, the bytes at +0x40/+0x42)
struct ShaderResourceCreateGeometry {
    uint8_t unk00[0x18];
    uint32_t flags;          // 18
    uint8_t unk1C[0x38 - 0x1c];
    void* rendererData;      // 38
    uint8_t unk40;           // 40
    uint8_t unk41;
    uint8_t option0 : 1;     // 42 bit 0
    uint8_t option1 : 1;     // 42 bit 1
    uint8_t unk42 : 6;

    bool HasFlag40() const
    {
        return ((flags >> 6) & 1) != 0;
    }
};

void BSGraphics_Renderer_SetTextureLoadLevel(void* renderer, uint8_t state);  // switches the renderer's resource state
void* BSGraphics_Renderer_CreateStreamingTexture(void* renderer, void* vertices, bool option0, bool option1, void* indices, bool flag40);  // creates the renderer data

// src: RTTI (slot 27 of BSShaderResourceManager's vtable); the function's name is not known. Creates the geometry's
// renderer data from the two buffers it is given, under the geometry's resource state.
void BSShaderResourceManager_CreateStreamingTexture(BSShaderResourceManager* manager, ShaderResourceCreateGeometry* geometry, void* vertices, void* indices)
{
    BSGraphics_Renderer_SetTextureLoadLevel(&BSGraphics_gRenderer, geometry->unk40);
    geometry->rendererData = BSGraphics_Renderer_CreateStreamingTexture(&BSGraphics_gRenderer, vertices, geometry->option0, geometry->option1, indices, geometry->HasFlag40());
    BSGraphics_Renderer_SetTextureLoadLevel(&BSGraphics_gRenderer, 0);
}
}   // namespace f4m_1428e1040

// @f4 0x1428e10c0
// BSShaderResourceManager::ReadStreamingTextureData   bsshaderresourcemanager.cpp:258
namespace f4m_1428e10d0 {
struct Object
{
    uint8_t unknown000[0x38];
    void* item;
};

extern unsigned char BSGraphics_gRenderer[];

extern "C" bool BSGraphics_Renderer_ReadStreamingTextureData(void* data, void* item);

bool BSShaderResourceManager_ReadStreamingTextureData(void* context, Object* object)
{
    void* item = object->item;
    if (item != nullptr)
        return BSGraphics_Renderer_ReadStreamingTextureData(BSGraphics_gRenderer, item);
    return false;
}
}   // namespace f4m_1428e10d0

// @f4 0x1428e10e0
// BSShaderResourceManager::CreateStreamingTextureArraySlice   bsshaderresourcemanager.cpp:269
namespace f4m_1428e10f0 {
class BSShaderResourceManager;
class BSRenderState;

// src: reasoned layout from this function: the geometry (its render data at +0x38, a mode byte at +0x40)
struct ShaderResourceGeometryView {
    uint8_t unk00[0x38];
    void* renderData;   // 38
    uint8_t mode;       // 40
};

extern BSRenderState BSGraphics_gRenderer;   // the shared render state
void BSGraphics_Renderer_SetTextureLoadLevel(BSRenderState* state, uint8_t mode);                                                   // sets the state's mode
bool BSGraphics_Renderer_CreateStreamingTextureArraySlice(BSRenderState* state, void* renderData, void* a, void* b, uint32_t c);              // the work under that mode

// src: RTTI (slot 29 of BSShaderResourceManager's vtable); the function's name is not known. With render data, runs
// the work under the geometry's mode on the shared render state, then resets the mode; false without render data.
bool BSShaderResourceManager_CreateStreamingTextureArraySlice(BSShaderResourceManager* manager, ShaderResourceGeometryView* geometry, void* a, void* b, uint32_t c)
{
    void* renderData = geometry->renderData;
    if (renderData) {
        BSGraphics_Renderer_SetTextureLoadLevel(&BSGraphics_gRenderer, geometry->mode);
        bool result = BSGraphics_Renderer_CreateStreamingTextureArraySlice(&BSGraphics_gRenderer, renderData, a, b, c);
        BSGraphics_Renderer_SetTextureLoadLevel(&BSGraphics_gRenderer, 0);
        return result;
    }
    return false;
}
}   // namespace f4m_1428e10f0

// @f4 0x1428e1170
// BSShaderResourceManager::ReadStreamingTextureDataToArraySlice   bsshaderresourcemanager.cpp:285
namespace f4m_1428e1180 {
extern uint8_t BSGraphics_gRenderer[]; // the shared registry

bool BSGraphics_Renderer_ReadStreamingTextureDataToArraySlice(void* registry, void* key);

struct FUN_1428e1180_Item
{
    uint8_t unk00[0x38];
    void*   key; // 0x38
};

// Reasoned: looks the item's key up in the shared registry (the owner is not used).
struct FUN_1428e1180_Owner
{
    bool BSShaderResourceManager_ReadStreamingTextureDataToArraySlice(const FUN_1428e1180_Item* item) const;
};

bool FUN_1428e1180_Owner::BSShaderResourceManager_ReadStreamingTextureDataToArraySlice(const FUN_1428e1180_Item* item) const
{
    void* key = item->key;
    if (key)
        return BSGraphics_Renderer_ReadStreamingTextureDataToArraySlice(BSGraphics_gRenderer, key);
    return false;
}
}   // namespace f4m_1428e1180

// @f4 0x1428e1190
// BSShaderResourceManager::FinishStreamingTexture   bsshaderresourcemanager.cpp:297
namespace f4m_1428e11a0 {
class BSShaderResourceManager;

// src: reasoned layout from this function: the geometry's renderer data (a byte at +0x3D)
struct ShaderResourceRendererData {
    uint8_t unk00[0x3d];
    uint8_t unk3D;  // 3D
};

extern char BSGraphics_gRenderer;  // the renderer the data is registered with

void BSGraphics_Renderer_FinishStreamingTexture(void* renderer, ShaderResourceRendererData* data);  // refreshes the renderer data
bool BSGraphics_Renderer_CanTextureDegrade(void* renderer, ShaderResourceRendererData* data);  // whether the data keeps the bit-6 state

// src: reasoned layout from this function: a BSGeometry (its flags at +0x18, renderer data at +0x38)
struct ShaderResourceGeometry {
    uint8_t unk00[0x18];
    uint32_t flags;                     // 18
    uint8_t unk1C[0x38 - 0x1c];
    ShaderResourceRendererData* data;   // 38
    uint8_t unk40;                      // 40

    bool HasFlag40() const
    {
        return ((flags >> 6) & 1) != 0;
    }
};

// src: RTTI (slot 31 of BSShaderResourceManager's vtable); the function's name is not known. Refreshes the geometry's
// renderer data and recomputes the geometry flags that follow from it.
void BSShaderResourceManager_FinishStreamingTexture(BSShaderResourceManager* manager, ShaderResourceGeometry* geometry)
{
    ShaderResourceRendererData* data = geometry->data;
    if (data) {
        BSGraphics_Renderer_FinishStreamingTexture(&BSGraphics_gRenderer, data);
        if (geometry->HasFlag40() && BSGraphics_Renderer_CanTextureDegrade(&BSGraphics_gRenderer, data)) {
            geometry->flags |= 0x40;
        } else {
            geometry->flags &= ~0x40u;
        }
        uint8_t value = data->unk3D;
        geometry->flags &= ~0x400u;
        geometry->unk40 = value;
    }
}
}   // namespace f4m_1428e11a0

// @f4 0x1428e1200
// BSShaderResourceManager::IncRefTexture   bsshaderresourcemanager.cpp:309
namespace f4m_1428e1210 {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_IncRef_5(void*);

void* BSShaderResourceManager_IncRefTexture(void) {
    return BSGraphics_Renderer_IncRef_5(&BSGraphics_gRenderer);
}
}   // namespace f4m_1428e1210

// @f4 0x1428e1220
// BSShaderResourceManager::DecRefTexture   bsshaderresourcemanager.cpp:315
namespace f4m_1428e1230 {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_DecRef_5(void*);

void* BSShaderResourceManager_DecRefTexture(void) {
    return BSGraphics_Renderer_DecRef_5(&BSGraphics_gRenderer);
}
}   // namespace f4m_1428e1230

// @f4 0x1428e1240
// BSShaderResourceManager::GetTextureWidthHeight   bsshaderresourcemanager.cpp:321
namespace f4m_1428e1250 {
// name: vtable BSShaderResourceManager slot 34

extern char BSGraphics_gRenderer;

void BSGraphics_Renderer_GetTextureDimensions(void* target, void* source);

// src: reasoned name (resolves a form from a reference; clears two out-params when the reference is null)
void BSShaderResourceManager_ForwardRendererData_1428e1250(void* unused, void* ref, uint32_t* outA, uint32_t* outB)
{
    void* form = *(void**)((char*)ref + 0x38);
    if (form) {
        BSGraphics_Renderer_GetTextureDimensions(&BSGraphics_gRenderer, form);
        return;
    }
    *outA = 0;
    *outB = 0;
}
}   // namespace f4m_1428e1250

// @f4 0x1428e1270
// BSShaderResourceManager::GetTextureFormat   bsshaderresourcemanager.cpp:332
namespace f4m_1428e1280 {
extern uint8_t BSGraphics_gRenderer[]; // the shared registry

uint32_t BSGraphics_Renderer_GetTextureFormat(void* registry, void* key);

struct FUN_1428e1280_Item
{
    uint8_t unk00[0x38];
    void*   key; // 0x38
};

// Reasoned: looks the item's key up in the shared registry (the owner is not used).
struct FUN_1428e1280_Owner
{
    uint32_t BSShaderResourceManager_GetTextureFormat(const FUN_1428e1280_Item* item) const;
};

uint32_t FUN_1428e1280_Owner::BSShaderResourceManager_GetTextureFormat(const FUN_1428e1280_Item* item) const
{
    void* key = item->key;
    if (key)
        return BSGraphics_Renderer_GetTextureFormat(BSGraphics_gRenderer, key);
    return 0;
}
}   // namespace f4m_1428e1280

// @f4 0x1428e1290
// BSShaderResourceManager::UpdateTextureToDesiredMipLevel   bsshaderresourcemanager.cpp:336
namespace f4m_1428e12a0 {
// src: reasoned name; a virtual method of BSShaderResourceManager (RTTI). Its own name is not known yet.
struct BSShaderResourceManager;

// Holder object referenced by a resource entry. Only the level byte is named; the other fields are unnamed
// scalars that keep the members in place.
struct ShaderResourceHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint8_t unk3c;
    uint8_t level;
};

// Resource entry passed by the caller. Its flags word carries a one-shot marker that is consumed here.
struct ShaderResourceEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t flags;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    ShaderResourceHolder* holder;
    uint8_t requestedLevel;
};

// Global spin lock that guards the holder switch.
extern BSSpinLock BSGraphics_gRenderer;

// Placeholder callees (names not known yet); their parameter types are inferred from the uses below.
bool BSGraphics_Renderer_TextureUpgrade(BSSpinLock* lock, ShaderResourceHolder* holder, uint32_t wanted, bool keep,
                   ShaderResourceHolder** replacement);
void BSGraphics_Renderer_DecRef_5(BSSpinLock* lock, ShaderResourceHolder* holder);
ShaderResourceHolder* BSGraphics_Renderer_TextureDegrade(BSSpinLock* lock, ShaderResourceHolder* holder, uint32_t wanted, bool keep);

bool BSShaderResourceManager_UpdateTextureToDesiredMipLevel(BSShaderResourceManager* self, ShaderResourceEntry* entry, uint32_t* outLevel) {
    uint32_t* out = outLevel;
    ShaderResourceHolder* holder = entry->holder;
    uint8_t wanted = entry->requestedLevel;
    uint32_t level = holder->level;
    bool result;
    if (level > wanted) {
        ShaderResourceHolder* replacement = nullptr;
        result = BSGraphics_Renderer_TextureUpgrade(&BSGraphics_gRenderer, holder, wanted, (entry->flags >> 7) & 1, &replacement);
        entry->flags &= ~0x80u;
        if (replacement != holder) {
            entry->holder = replacement;
            BSGraphics_Renderer_DecRef_5(&BSGraphics_gRenderer, holder);
        }
        if (!result) {
            entry->flags &= ~0x10u;
        }
    } else if (level < wanted) {
        ShaderResourceHolder* replacement = BSGraphics_Renderer_TextureDegrade(&BSGraphics_gRenderer, holder, wanted, false);
        if (replacement != holder) {
            entry->holder = replacement;
            BSGraphics_Renderer_DecRef_5(&BSGraphics_gRenderer, holder);
        }
        entry->flags &= ~0x10u;
        result = true;
    } else {
        result = false;
    }
    *out = level;
    return result;
}
}   // namespace f4m_1428e12a0

// @f4 0x1428e1390
// BSShaderResourceManager::LoadUpgradeTextureData   bsshaderresourcemanager.cpp:376
namespace f4m_1428e13a0 {
struct ResourceStream;
struct ShaderRegistry;
struct ShaderEntry;

struct StreamRef
{
    ResourceStream* stream;
};

struct ShaderResource
{
    std::aligned_storage<0x18, 8>::type header;
    uint32_t flags;
    std::aligned_storage<0x14, 4>::type resourceSettings;
    StreamRef backingStream;
    ShaderEntry* registryEntry;
};

struct ResourceBinaryStream
{
    std::aligned_storage<0x30, 8>::type streamState;
};

extern ShaderRegistry BSGraphics_gRenderer;

void BSResourceNiBinaryStream_ctor(ResourceBinaryStream* stream, const StreamRef& source, bool read, bool buffered);
void BSGraphics_Renderer_LoadUpgradeTextureDataFromStream(ShaderRegistry* registry, ShaderEntry* entry, ResourceBinaryStream* stream);
void BSResourceNiBinaryStream_dtor(ResourceBinaryStream* stream);

struct ShaderResourceManager;

void BSShaderResourceManager_LoadUpgradeTextureData(ShaderResourceManager*, ShaderResource* resource)
{
    const StreamRef& source = resource->backingStream;
    if (source.stream)
    {
        ResourceBinaryStream stream;
        BSResourceNiBinaryStream_ctor(&stream, source, true, false);
        BSGraphics_Renderer_LoadUpgradeTextureDataFromStream(&BSGraphics_gRenderer, resource->registryEntry, &stream);
        BSResourceNiBinaryStream_dtor(&stream);
    }
    resource->flags &= ~0x10u;
}
}   // namespace f4m_1428e13a0

// @f4 0x1428e13f0
// BSShaderResourceManager::UpdateStreamingTextureToDesiredMipLevel   bsshaderresourcemanager.cpp:389
namespace f4m_1428e1400 {
class BSTSmartPointerIntrusiveRefCount;
template<class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer { T* pPtr; };
namespace BSResource { class Stream; }

namespace BSTextureStreamer {
    struct ChunkDesc;
    struct ChunkReadDesc;
}

namespace BSGraphics {
    class Texture {
    public:
        unsigned __int64 uiUnknown00;  // meaning unknown
        unsigned __int64 uiUnknown08;  // meaning unknown
        unsigned __int64 uiUnknown10;  // meaning unknown
        unsigned __int64 uiUnknown18;  // meaning unknown
        unsigned __int64 uiUnknown20;  // meaning unknown
        unsigned __int64 uiUnknown28;  // meaning unknown
        unsigned __int64 uiUnknown30;  // meaning unknown
        unsigned int uiUnknown38;      // meaning unknown
        unsigned char ucUnknown3C;     // meaning unknown
        unsigned char ucDegradeLevel;  // guess: current mip degrade level
    };

    class Renderer {
    public:
        bool StreamingTextureUpgrade(Texture* apTexture, unsigned int auiLevel, bool abSRGB,  // guess: parameter names
            Texture*& arpNewTexture, BSTextureStreamer::ChunkDesc* apChunkDesc,
            BSTextureStreamer::ChunkReadDesc& arChunkReadDesc);
        Texture* TextureDegrade(Texture* apTexture, unsigned int auiLevel, bool abFlag);  // meaning unknown
        void DecRef(Texture* apTexture);
    };
}

// The renderer singleton (not bound in the symbol map).
extern BSGraphics::Renderer BSGraphics_gRenderer;

class NiTexture : public NiObject {
public:
    enum {
        STREAMING_PENDING = 0x10   // guess: texture still needs a level change
    };

    BSFixedString m_kName;
    unsigned int uiFlags;
    NiTexture* m_pkPrev;
    NiTexture* m_pkNext;
    BSTSmartPointer<BSResource::Stream> spStream;
    BSGraphics::Texture* pRendererTexture;
    unsigned char DesiredDegradeLevel;
    unsigned char SavedDegradeLevel;
};

class IRendererResourceManager {
public:
    virtual ~IRendererResourceManager();
};

class BSShaderResourceManager : public IRendererResourceManager {
    virtual bool UpdateStreamingTextureToDesiredMipLevel(NiTexture* apTexture,
        unsigned int& aruiOldLevel, void* apUserData0, void* apUserData1);
};

// src: PC_PDB_2019 0x1428e1400
bool BSShaderResourceManager::UpdateStreamingTextureToDesiredMipLevel(NiTexture* apTexture,
    unsigned int& aruiOldLevel, void* apUserData0, void* apUserData1)
{
    BSGraphics::Texture* pOldTexture = apTexture->pRendererTexture;
    unsigned int uiDesiredLevel = apTexture->DesiredDegradeLevel;
    unsigned int uiOldLevel = pOldTexture->ucDegradeLevel;
    bool bDone = false;

    if (uiOldLevel > uiDesiredLevel) {
        BSGraphics::Texture* pnewbsgtex = NULL;
        bDone = BSGraphics_gRenderer.StreamingTextureUpgrade(pOldTexture, uiDesiredLevel,
            ((apTexture->uiFlags >> 7) & 1) != 0, pnewbsgtex,
            (BSTextureStreamer::ChunkDesc*)apUserData0,
            *(BSTextureStreamer::ChunkReadDesc*)apUserData1);
        apTexture->uiFlags &= ~0x80;  // meaning unknown
        if (pnewbsgtex != pOldTexture) {
            apTexture->pRendererTexture = pnewbsgtex;
            BSGraphics_gRenderer.DecRef(pOldTexture);
        }
        if (!bDone)
            apTexture->uiFlags &= ~NiTexture::STREAMING_PENDING;
    } else if (uiOldLevel < uiDesiredLevel) {
        BSGraphics::Texture* pnewbsgtex = BSGraphics_gRenderer.TextureDegrade(pOldTexture, uiDesiredLevel, false);
        if (pnewbsgtex != pOldTexture) {
            apTexture->pRendererTexture = pnewbsgtex;
            BSGraphics_gRenderer.DecRef(pOldTexture);
        }
        bDone = pOldTexture->ucDegradeLevel == uiDesiredLevel;
        if (!bDone)
            apTexture->uiFlags |= NiTexture::STREAMING_PENDING;
        else
            apTexture->uiFlags &= ~NiTexture::STREAMING_PENDING;
    }

    aruiOldLevel = uiOldLevel;
    return bDone;
}
}   // namespace f4m_1428e1400

// @f4 0x1428e1500
// BSShaderResourceManager::FinishStreamingTextureUpgade   bsshaderresourcemanager.cpp:434
namespace f4m_1428e1510 {
uint64_t BSGraphics_Renderer_FinishStreamingTextureUpgrade(uint64_t, uint64_t);

extern unsigned char BSGraphics_gRenderer[];

void BSShaderResourceManager_FinishStreamingTextureUpgade(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x38);
    if (value1 == 0) {
        *reinterpret_cast<uint32_t*>(arg2 + 0x18) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x18) & 0xffffffefu);
        return;
    }
    BSGraphics_Renderer_FinishStreamingTextureUpgrade(reinterpret_cast<uintptr_t>(BSGraphics_gRenderer), value1);
    *reinterpret_cast<uint32_t*>(arg2 + 0x18) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x18) & 0xffffffefu);
    return;
}
}   // namespace f4m_1428e1510

// @f4 0x1428e1530
// BSShaderResourceManager::CreateVertexBuffer   bsshaderresourcemanager.cpp:444
namespace f4m_1428e1540 {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_CreateVertexBuffer(void*);

void* BSShaderResourceManager_CreateVertexBuffer(void) {
    return BSGraphics_Renderer_CreateVertexBuffer(&BSGraphics_gRenderer);
}
}   // namespace f4m_1428e1540

// @f4 0x1428e1550
// BSShaderResourceManager::DecRefVertexBuffer   bsshaderresourcemanager.cpp:450
namespace f4m_1428e1560 {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_DecRef_6(void*);

void* BSShaderResourceManager_DecRefVertexBuffer(void) {
    return BSGraphics_Renderer_DecRef_6(&BSGraphics_gRenderer);
}
}   // namespace f4m_1428e1560

// @f4 0x1428e1570
// BSShaderResourceManager::CreateDefaultEffectShaderProperty   bsshaderresourcemanager.cpp:456
namespace f4m_1428e1580 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, bool a, bool b);
extern "C" void* BSEffectShaderProperty_ctor(void* self);
extern "C" void BSShaderProperty_SetFlag(void* self, uint32_t flag, uint8_t value);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void* BSShaderResourceManager_CreateDefaultEffectShaderProperty(void* self, uint8_t a, uint8_t b)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x88, false, false);
    void* obj;
    if (mem != nullptr) {
        obj = BSEffectShaderProperty_ctor(mem);
    } else {
        obj = nullptr;
    }
    BSShaderProperty_SetFlag(obj, 0x1f, 1);
    BSShaderProperty_SetFlag(obj, 0x20, 1);
    BSShaderProperty_SetFlag(obj, 0x25, a);
    BSShaderProperty_SetFlag(obj, 1, b);
    return obj;
}
}   // namespace f4m_1428e1580

// @f4 0x1428e1630
// BSShaderResourceManager::CreateMeshLODTriShape   bsshaderresourcemanager.cpp:466
namespace f4m_1428e1640 {
namespace BSGraphics
{
class TriShape;

class Renderer
{
public:
    void IncRef(TriShape* shape); // src: PC_PDB_2019 0x141d0c5c0
};
}

class NiTimeController;
class NiExtraData;
class NiNode;
class NiCollisionObject;
class NiShadeProperty;
class BSShaderProperty;
class NiSkinInstance;

struct NiBound
{
    NiPoint3 center;
    float radius;
};

struct NiTransform
{
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
};

class NiObjectNET : public NiObject
{
private:
    const char* name;
    NiTimeController* controller;
    NiExtraData** extraData;
    unsigned short extraDataSize;
    unsigned short extraDataCapacity;
};

class __declspec(align(16)) NiAVObject : public NiObjectNET
{
private:
    NiTransform localTransform;
    NiTransform worldTransform;
    NiTransform previousWorldTransform;
    NiBound worldBound;
    NiNode* parent;
    NiCollisionObject* collisionObject;
    unsigned int flags;
    void* userData;
};

class BSGeometry : public NiAVObject
{
public:
    NiBound modelBound;
    NiShadeProperty* alphaProperty;
    BSShaderProperty* shaderProperty;
    NiSkinInstance* skinInstance;
    BSGraphics::TriShape* rendererData;
    uint64_t vertexDesc;
    unsigned char geometryType;
};

// src: PC_PDB_2019 0x1428e1640
class BSTriShape : public BSGeometry
{
public:
    unsigned int TriangleCount;
    unsigned short VertexCount;
};

class BSMeshLODTriShape : public BSTriShape
{
public:
    explicit BSMeshLODTriShape(BSTriShape* shape) throw(); // src: PC_PDB_2019 0x1428e1b40

    unsigned int uiNumPrimitivesA[3];
};

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned); // src: PC_PDB_2019 0x141b0efd0

    static MemoryManager* GetSingleton() // src: reasoned from the initialization fence
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence); // src: PC_PDB_2019 0x141b0f450
};

// src: PC_PDB_2019 0x1428e1640
class __declspec(novtable) IRendererResourceManager
{
};

class __declspec(novtable) BSShaderResourceManager : public IRendererResourceManager
{
private:
    virtual BSMeshLODTriShape* CreateMeshLODTriShape(
        BSTriShape* apTriShape, unsigned int* apLevels, unsigned int auiNumLevels);
};

// src: PC_PDB_2019 0x1428e1640
BSMeshLODTriShape* BSShaderResourceManager::CreateMeshLODTriShape(
    BSTriShape* apTriShape, unsigned int* apLevels, unsigned int auiNumLevels)
{
    BSGraphics_gRenderer.IncRef(apTriShape->rendererData);

    MemoryManager* memoryManager = MemoryManager::GetSingleton();
    void* storage = memoryManager->Allocate(sizeof(BSMeshLODTriShape), 16, true);
    BSMeshLODTriShape* mesh = storage ? new (storage) BSMeshLODTriShape(apTriShape) : nullptr;

    for (unsigned int level = 0; level < auiNumLevels; ++level)
        mesh->uiNumPrimitivesA[level] = apLevels[level];

    float radius = apTriShape->modelBound.radius;
    mesh->modelBound.center = apTriShape->modelBound.center;
    mesh->modelBound.radius = radius;
    return mesh;
}
}   // namespace f4m_1428e1640

// @f4 0x1428e1730
// BSShaderResourceManager::CreateMeshLODTriShape   bsshaderresourcemanager.cpp:476
namespace f4m_1428e1740 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 0x141b0efd0
class MemoryManager
{
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    static MemoryManager& GetSingleton() // src: reasoned name for the shared allocator
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence); // src: PC_PDB_2019 0x141b0f450
};

class NiCloningProcess;

// src: RTTI
class NiAVObject
{
public:
    virtual NiObject* CreateClone(NiCloningProcess& cloning);

protected:
    // src: reasoned names for the scene object state and flags
    std::aligned_storage<0x100, 8>::type sceneObjectState;
    unsigned __int64 flags;
    std::aligned_storage<0x10, 8>::type updateState;
};

// src: RTTI
class BSGeometry : public NiAVObject
{
protected:
    enum GeometryType : unsigned char // src: reasoned name for the geometry discriminator
    {
        kMeshLOD = 5
    };

    std::aligned_storage<0x38, 8>::type geometryState; // src: reasoned name for the geometry data
    GeometryType geometryType;
};

// src: PC_PDB_2019 0x141bb65f0
class BSTriShape : public BSGeometry
{
public:
    BSTriShape(void* rendererData, unsigned __int64 vertexDesc, unsigned int vertexCount, unsigned int triangleCount)
        throw();
    NiObject* CreateClone(NiCloningProcess& cloning); // src: PC_PDB_2019 0x141bb5fa0

protected:
    std::aligned_storage<0x10, 8>::type triangleState; // src: reasoned name for the triangle data
};

// src: PC_PDB_2019 0x1428e1bd0
class BSMeshLODTriShape : public BSTriShape
{
public:
    BSMeshLODTriShape(void* rendererData, unsigned __int64 vertexDesc, unsigned int vertexCount,
                      unsigned int triangleCount) throw()
        : BSTriShape(rendererData, vertexDesc, vertexCount, triangleCount)
    {
        geometryType = kMeshLOD;
    }

    void InitializeLOD() // src: reasoned name for the LOD count initialization
    {
        flags |= kHasLOD;
        memset(uiNumPrimitivesA, 0, sizeof(uiNumPrimitivesA));
    }

    NiObject* CreateClone(NiCloningProcess& cloning); // src: PC_PDB_2019 0x1428bcdf0

    unsigned int uiNumPrimitivesA[3]; // src: PC_PDB_2019 0x1428e1740

private:
    enum // src: reasoned names for the mesh LOD type and flag
    {
        kHasLOD = 0x1000
    };
};

static_assert(sizeof(BSMeshLODTriShape) == 0x180, "BSMeshLODTriShape size");

// src: PC_PDB_2019 0x1428e1740
class BSShaderResourceManager
{
    virtual BSMeshLODTriShape* CreateMeshLODTriShape(unsigned int* apLevels, unsigned int auiNumLevels,
                                                   unsigned __int64 auiVertexDesc, unsigned int auiVertexCount,
                                                   unsigned int auiTriangleCount, void* apRendererData);
};

// src: PC_PDB_2019 0x1428e1740
BSMeshLODTriShape* BSShaderResourceManager::CreateMeshLODTriShape(
    unsigned int* apLevels, unsigned int auiNumLevels, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount,
    unsigned int auiTriangleCount, void* apRendererData)
{
    void* storage = MemoryManager::GetSingleton().Allocate(sizeof(BSMeshLODTriShape), 16, true);
    BSMeshLODTriShape* shape;
    if (storage)
    {
        shape = new (storage) BSMeshLODTriShape(apRendererData, auiVertexDesc, auiVertexCount, auiTriangleCount);
        shape->InitializeLOD();
    }
    else
    {
        shape = nullptr;
    }
    for (unsigned int level = 0; level < auiNumLevels;)
    {
        unsigned int primitiveCount = apLevels[level];
        shape->uiNumPrimitivesA[level++] = primitiveCount;
    }
    return shape;
}
}   // namespace f4m_1428e1740

// @f4 0x1428e1820
// BSShaderResourceManager::CreateTangentSpace   bsshaderresourcemanager.cpp:483
namespace f4m_1428e1830 {
// BSShaderResourceManager virtual function slot 47: forwards to the renderer's implementation BSGraphics_Utility_CreateTangentSpace.
// src: RTTI (owner class)

void* BSGraphics_Utility_CreateTangentSpace(uint32_t a_first, void* a_second, uint32_t a_third, void* a_fourth, void* a_fifth, void* a_sixth,
                    void* a_seventh, void* a_eighth);

class BSShaderResourceManager  // src: RTTI
{
public:
	void* BSShaderResourceManager_CreateTangentSpace(uint32_t a_first, void* a_second, uint32_t a_third, void* a_fourth, void* a_fifth,
	                    void* a_sixth, void* a_seventh, void* a_eighth);
};

void* BSShaderResourceManager::BSShaderResourceManager_CreateTangentSpace(uint32_t a_first, void* a_second, uint32_t a_third, void* a_fourth,
                                             void* a_fifth, void* a_sixth, void* a_seventh, void* a_eighth)
{
	return BSGraphics_Utility_CreateTangentSpace(a_first, a_second, a_third, a_fourth, a_fifth, a_sixth, a_seventh, a_eighth);
}
}   // namespace f4m_1428e1830

// @f4 0x1428e1880
// BSShaderResourceManager::UpdateIndexBufferForInstancing   bsshaderresourcemanager.cpp:489
namespace f4m_1428e1890 {
extern uint8_t BSGraphics_gRenderer;
void* BSGraphics_Renderer_UpdateIndexBufferForInstancing(void*);

void* BSShaderResourceManager_UpdateIndexBufferForInstancing(void) {
    return BSGraphics_Renderer_UpdateIndexBufferForInstancing(&BSGraphics_gRenderer);
}
}   // namespace f4m_1428e1890

// @f4 0x1428e18a0
// BSShaderResourceManager::FindIntersectionsTriShapeFastPath   bsshaderresourcemanager.cpp:495
namespace f4m_1428e18b0 {
void* BSGraphics_Utility_FindIntersectionsTriShapeFastPath(void* a, void* b, void* c, void* d);

// Calls BSGraphics_Utility_FindIntersectionsTriShapeFastPath with the arguments rotated (the first one dropped).
void* BSShaderResourceManager_FindIntersectionsTriShapeFastPath(void* unused, void* a, void* b, void* c, void* d)
{
    return BSGraphics_Utility_FindIntersectionsTriShapeFastPath(a, b, c, d);
}
}   // namespace f4m_1428e18b0

// @f4 0x1428e18c0
// BSShaderResourceManager::GetShaderFrameCount   bsshaderresourcemanager.cpp:501
namespace f4m_1428e18d0 {
extern float DAT_146721ba8;

float BSShaderResourceManager_GetShaderFrameCount()
{
    return DAT_146721ba8;
}
}   // namespace f4m_1428e18d0

// @f4 0x1428e18d0
// BSShaderResourceManager::GetShaderTimerDelta   bsshaderresourcemanager.cpp:507
namespace f4m_1428e18e0 {
extern float DAT_146721b9c;

float BSShaderResourceManager_GetShaderTimerDelta()
{
    return DAT_146721b9c;
}
}   // namespace f4m_1428e18e0

// @f4 0x1428e18e0
// BSShaderResourceManager::GetFadeNodeSettings   bsshaderresourcemanager.cpp:513
namespace f4m_1428e18f0 {
extern char BSFadeNode_pfFadeOutMultiplierA;   // the start of the first block handed out
extern char BSFadeNode_fMeshLODLevel1Fade;
extern char BSFadeNode_fMeshLODLevel2Fade;
extern float BSFadeNode_fFadeInTime;
extern float BSFadeNode_fFadeOutTime;
extern float BSFadeNode_fFadeInAlphaThreshold;
extern float BSFadeNode_fFadeOutAlphaThreshold;
extern float BSFadeNode_fMeshLODFadeTime;
extern float BSFadeNode_fMeshLODFadeBound;
extern float BSFadeNode_fMeshLODFadePercent;
extern float BSFadeNode_fDistanceMultiplier;
extern float BSFadeNode_maxFadeIncrement;
extern float BSFadeNode_fActorAlphaFadeSeconds;
extern uint32_t BSFadeNode_iFadeCounter;
extern bool BSFadeNode_bFadeEnabled;
extern bool BSFadeNode_bDrawFadingEnabled;

// src: reasoned layout. The settings record the renderer asks the shader resource manager for.
struct ShaderManagerSettings {
    void* block0;        // 00
    void* block1;        // 08
    void* block2;        // 10
    float value18;      // 18
    float value1c;      // 1C
    float value20;      // 20
    float value24;      // 24
    float value28;      // 28
    float value2c;      // 2C
    float value30;      // 30
    float value34;      // 34
    float value38;      // 38
    float value3c;      // 3C
    uint32_t value40;    // 40
    uint32_t flag44;     // 44
    uint32_t flag48;     // 48
};

class BSShaderResourceManager;

// src: RTTI (slot 50 of BSShaderResourceManager's vtable) and a reasoned name. Copies the current renderer settings,
// three of the manager's tables and its global parameters, into settings.
void GetSettings(BSShaderResourceManager* manager, ShaderManagerSettings* settings)
{
    settings->block0 = &BSFadeNode_pfFadeOutMultiplierA;
    settings->block1 = &BSFadeNode_fMeshLODLevel1Fade;
    settings->block2 = &BSFadeNode_fMeshLODLevel2Fade;
    settings->value18 = BSFadeNode_fDistanceMultiplier;
    settings->value1c = BSFadeNode_fMeshLODFadePercent;
    settings->value20 = BSFadeNode_fMeshLODFadeTime;
    settings->value24 = BSFadeNode_fFadeOutAlphaThreshold;
    settings->value28 = BSFadeNode_fFadeInAlphaThreshold;
    settings->value2c = BSFadeNode_maxFadeIncrement;
    settings->value30 = BSFadeNode_fActorAlphaFadeSeconds;
    settings->value34 = BSFadeNode_fFadeInTime;
    settings->value38 = BSFadeNode_fFadeOutTime;
    settings->value3c = BSFadeNode_fMeshLODFadeBound;
    settings->value40 = BSFadeNode_iFadeCounter;
    settings->flag44 = BSFadeNode_bFadeEnabled;
    settings->flag48 = BSFadeNode_bDrawFadingEnabled;
}
}   // namespace f4m_1428e18f0

// @f4 0x1428e19b0
// BSShaderResourceManager::GetCameraVectors   bsshaderresourcemanager.cpp:533
namespace f4m_1428e19c0 {
// src: modding community (NiPoint3)
struct NiPoint3 {
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    float x;
    float y;
    float z;
};

// src: reasoned layout. Part of the renderer's shared state: three direction vectors, 16 bytes apart.
struct ShaderRendererState {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
    float unk48;
    float unk4C;
    float unk50;
    float unk54;
    float unk58;
    float unk5C;
    float unk60;
    float unk64;
    float unk68;
    float unk6C;
    float vector70[4];  // 70
    float vector80[4];  // 80
    float vector90[4];  // 90
};

extern ShaderRendererState* BSShaderManager_spMainCamera;  // the renderer state

class BSShaderResourceManager;

// src: RTTI (slot 51 of BSShaderResourceManager's vtable) and a reasoned name. Copies three of the renderer's vectors
// out to the caller.
void GetRendererVectors(BSShaderResourceManager* manager, NiPoint3& first, NiPoint3& second, NiPoint3& third)
{
    first = NiPoint3(BSShaderManager_spMainCamera->vector80[0], BSShaderManager_spMainCamera->vector80[1], BSShaderManager_spMainCamera->vector80[2]);
    second = NiPoint3(BSShaderManager_spMainCamera->vector90[0], BSShaderManager_spMainCamera->vector90[1], BSShaderManager_spMainCamera->vector90[2]);
    third = NiPoint3(BSShaderManager_spMainCamera->vector70[0], BSShaderManager_spMainCamera->vector70[1], BSShaderManager_spMainCamera->vector70[2]);
}
}   // namespace f4m_1428e19c0

// @f4 0x1428e1a40
// <lambda_ebb22b8bb97c22ff6e37d1ae3a1defd6>::<lambda_ebb22b8bb97c22ff6e37d1ae3a1defd6>   bsqueuedresourcecollection.h:216
namespace f4m_1428e1a50 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_ebb22b8b_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1428e1a50

// @f4 0x1428e1a50
// <lambda_ebb22b8bb97c22ff6e37d1ae3a1defd6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1428e1a60 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_ebb22b8b_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1428e1a60

// @f4 0x1428e1ae0
// <lambda_8eb7cd8f55fd40ee1d4f35e5537ce4ee>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1428e1af0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8eb7cd8f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1428e1af0

// @f4 0x1428e1b00
// <lambda_8eb7cd8f55fd40ee1d4f35e5537ce4ee>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1428e1b10 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_8eb7cd8f(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1428e1b10

// @f4 0x1428e1b30
// BSMeshLODTriShape::BSMeshLODTriShape   bsmeshlodtrishape.h:48
namespace f4m_1428e1b40 {
// src: RTTI (vftable ??_7BSMeshLODTriShape@@6B@) plus the executable's symbol map:
// the copy constructor of BSMeshLODTriShape, built on the engine's base copy helper.
class BSMeshLODTriShape;

// The base copy constructor and the mesh-lookup helper, bound by address.
extern "C" void* BSGeometry_GetVertexDesc(const void* obj);
extern "C" void* BSTriShape_ctor(void* self, void* mesh, void* meshData, uint32_t state, uint32_t count);

// Inline base initializer: copies the geometry fields through the engine's
// BSTriShape copy constructor and installs the derived render state.
struct CopyHelper {
    CopyHelper(BSMeshLODTriShape* self, void* helper, void* mesh, uint32_t aux, uint32_t count);
};

// src: RTTI plus the class layout shared with BSTriShape/BSGeometry.
// The eight leading bytes hold the vftable pointer, so declared offsets are
// eight less than their positions in the complete object.
class BSMeshLODTriShape : public CopyHelper {
public:
    BSMeshLODTriShape(const BSMeshLODTriShape& other);
    virtual void Unk00();

    char pad0[0x100];
    volatile uint64_t flags;          // 0x108
    char pad1[0x140 - 0x108];
    void* mesh;              // 0x148
    void* meshData;          // 0x150
    uint8_t renderState;     // 0x158
    char pad3[0x158 - 0x151];
    uint32_t count;          // 0x160
    uint16_t aux;            // 0x164
    char pad4[0x168 - 0x15e];
    volatile uint64_t field170;       // 0x170
    volatile uint32_t field178;       // 0x178
};

inline CopyHelper::CopyHelper(BSMeshLODTriShape* self, void* helper, void* mesh, uint32_t aux, uint32_t count)
{
    BSTriShape_ctor(self, mesh, helper, aux, count);
}

BSMeshLODTriShape::BSMeshLODTriShape(const BSMeshLODTriShape& other)
    : CopyHelper(this, BSGeometry_GetVertexDesc(&other), other.mesh, other.aux, other.count)
{
    renderState = 5;
    flags |= 0x1000;
    field170 = 0;
    field178 = 0;
}
}   // namespace f4m_1428e1b40

// @f4 0x1428e1bc0
// BSMeshLODTriShape::BSMeshLODTriShape   bsmeshlodtrishape.h:42
namespace f4m_1428e1bd0 {
template <class T, class C>
class NiTFlags
{
public:
    void SetBit(bool bVal, T uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }

    T m_uFlags;
};

class NiAVObject;

class BSTriShape
{
public:
    BSTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount);
    virtual ~BSTriShape();

    char pad008[0x108 - 8];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;  // 0x108
    char pad110[0x158 - 0x110];
    unsigned char ucType;                             // 0x158
    char pad159[0x170 - 0x159];
};

// src: RTTI (class name)
class BSMeshLODTriShape : public BSTriShape
{
public:
    BSMeshLODTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount);
    virtual ~BSMeshLODTriShape();

    unsigned int uiNumPrimitivesA[3];  // 0x170
};

// src: PC_PDB_2019 0x1428e1bd0
BSMeshLODTriShape::BSMeshLODTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount)
    : BSTriShape(apRendererData, auiVertexDesc, auiVertexCount, auiTriangleCount)
{
    ucType = 5;
    m_uFlags.SetBit(true, 0x1000);
    memset(uiNumPrimitivesA, 0, sizeof(uiNumPrimitivesA));
}
}   // namespace f4m_1428e1bd0

// @f4 0x1428e1c40
// BSShaderResourceManager::`scalar deleting destructor'
namespace f4m_1428e1c50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IRendererResourceManager_dtor(void*, int);

void* BSShaderResourceManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    IRendererResourceManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_1428e1c50

// @f4 0x142b502f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b50300 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142b50300

// @f4 0x142b50300
// `dynamic initializer for 'gShaderResourceManagerInstance''   bsshaderresourcemanager.cpp:28
namespace f4m_142b50310 {
void atexit_f(void (*)());
void destroy_gShaderResourceManagerInstance();

void init_gShaderResourceManagerInstance()
{
    atexit_f(destroy_gShaderResourceManagerInstance);
}
}   // namespace f4m_142b50310

// @f4 0x142c0bc20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c0bc30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142c0bc30

// @f4 0x142c0bc30
// `dynamic atexit destructor for 'gShaderResourceManagerInstance''
namespace f4m_142c0bc40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char gShaderResourceManagerInstance_f;
void IRendererResourceManager_dtor(void *object);

void destroy_gShaderResourceManagerInstance() { IRendererResourceManager_dtor(&gShaderResourceManagerInstance_f); }
}   // namespace f4m_142c0bc40
