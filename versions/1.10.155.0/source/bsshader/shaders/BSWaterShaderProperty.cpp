#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x1428316d0
// BSWaterShaderProperty::CreateClone   bswatershaderproperty.cpp:195
namespace f4m_1428316e0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

// src: RTTI for the class; reasoned names for shader state and clone fields.
class BSWaterShaderProperty {
public:
    void* virtualTable;
    uint32_t referenceCount;
    uint32_t objectFlags;
    const char* name;
    void* controller;
    void* extraData;
    uint16_t extraDataCount;
    uint16_t extraDataCapacity;
    uint32_t shadeFlags;
    uint64_t shaderFlags;
    uint64_t shaderFeatures;
    float alpha;
    uint32_t renderFlags;
    void* effectData;
    void* material;
    void* renderPasses;
    void* debugRenderPasses;
    uint32_t renderPassState;
    uint32_t shaderType;
    uint32_t waterFlags;
    uint32_t waterType;

    BSWaterShaderProperty* CreateClone(void* cloneContext);
};

extern BSWaterShaderProperty* BSWaterShaderProperty_ctor(void* storage);
extern void BSShaderProperty_CopyMembers(BSWaterShaderProperty* source,
                         BSWaterShaderProperty* destination, void* cloneContext);

// src: reasoned name, allocates and copies a water shader property.
BSWaterShaderProperty* BSWaterShaderProperty::CreateClone(void* cloneContext)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* storage = DAT_1438cc980.Allocate(0xc0, 0, false);
    BSWaterShaderProperty* clone = storage ? BSWaterShaderProperty_ctor(storage) : 0;
    BSShaderProperty_CopyMembers(this, clone, cloneContext);
    clone->waterFlags = waterFlags;
    clone->waterType = waterType;
    return clone;
}
}   // namespace f4m_1428316e0

// @f4 0x142831760
// BSWaterShaderProperty::CopyMembers   bswatershaderproperty.cpp:206
namespace f4m_142831770 {
struct Object_142831770 {
    char pad00[0x70];
    uint32_t a;  // 70
    uint32_t b;  // 74
};
void BSShaderProperty_CopyMembers(Object_142831770* object, Object_142831770* other);

// Copies through BSShaderProperty_CopyMembers, then the two values at +0x70.
void BSWaterShaderProperty_CopyMembers(Object_142831770* object, Object_142831770* other)
{
    BSShaderProperty_CopyMembers(object, other);
    other->a = object->a;
    other->b = object->b;
}
}   // namespace f4m_142831770

// @f4 0x1428317a0
// BSWaterShaderProperty::LoadBinary   bswatershaderproperty.cpp:36
namespace f4m_1428317b0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, uint32_t size, uint32_t align);
extern "C" void* BSWaterShaderMaterial_ctor(void* mem);
extern "C" void BSShaderProperty_SetMaterial(void* self, uint32_t a, uint32_t b);
extern "C" void BSShaderProperty_LoadBinary(void* self, void* a, void* b);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_1428317b0 {
    uint8_t unk00[0x58];
    void* unk58;
    uint8_t unk60[0x10];
    uint8_t unk70[0x10];
};

struct Src_1428317b0 {
    uint8_t unk00[0x398];
    void* unk398;
};

extern "C" void BSWaterShaderProperty_LoadBinary(Cls_1428317b0* self, Src_1428317b0* src)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    void* mem = ScrapHeap_Allocate(heap, 0x168, 8);
    void* obj;
    if (mem != nullptr) {
        obj = BSWaterShaderMaterial_ctor(mem);
    } else {
        obj = nullptr;
    }
    BSShaderProperty_SetMaterial(self, 0, 0);
    self->unk58 = obj;
    BSShaderProperty_LoadBinary(self, src, obj);
    void* rbx = src->unk398;
    void** vtbl = *reinterpret_cast<void***>(rbx);
    uint64_t r = reinterpret_cast<uint64_t(*)(void*, void*, uint32_t)>(vtbl[5])(rbx, &self->unk70, 4);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx) + 8) += r;
}
}   // namespace f4m_1428317b0

// @f4 0x142831860
// BSWaterShaderProperty::LinkObject   bswatershaderproperty.cpp:55
namespace f4m_142831870 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void BSShaderProperty_LinkObject();
void BSShaderProperty_SetMaterial(uint64_t, uint64_t, uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_GetThreadScrapHeap(uint64_t);
void ScrapHeap_Deallocate(uint64_t, uint64_t);

void BSWaterShaderProperty_LinkObject(int64_t argument1)

{
  uint64_t *value1;
  uint64_t value2;
  
  BSShaderProperty_LinkObject();
  value1 = *(uint64_t **)(argument1 + 0x58);
  *(uint64_t *)(argument1 + 0x58) = 0;
  BSShaderProperty_SetMaterial((uint64_t)(argument1),(uint64_t)(value1),(uint64_t)(0));
  if (value1 != (uint64_t *)0x0) {
    (*reinterpret_cast<const StoredCallback1*>(*value1))((uint64_t)(value1), (uint64_t)(0));
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    value2 = MemoryManager_GetThreadScrapHeap((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)));
    ScrapHeap_Deallocate((uint64_t)(value2),(uint64_t)(value1));
  }
  return;
}
}   // namespace f4m_142831870

// @f4 0x1428318e0
// BSWaterShaderProperty::RegisterStreamables   bswatershaderproperty.cpp:76
namespace f4m_1428318f0 {
// src: PC_PDB_2019 0x1428318f0
class NiStream;

class BSWaterShaderProperty
{
public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

extern bool BSShaderProperty_RegisterStreamables(BSWaterShaderProperty* property, NiStream& kStream);

// src: PC_PDB_2019 0x1428318f0
bool BSWaterShaderProperty::RegisterStreamables(NiStream& kStream)
{
    return BSShaderProperty_RegisterStreamables(this, kStream);
}
}   // namespace f4m_1428318f0

// @f4 0x1428318f0
// BSWaterShaderProperty::SaveBinary   bswatershaderproperty.cpp:85
namespace f4m_142831900 {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x70.  src: reasoned name
struct Record {
    char unknown000[0x70];
    uint32_t value;

    void BSWaterShaderProperty_SaveBinary(File* file);
};

void BSShaderProperty_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::BSWaterShaderProperty_SaveBinary(File* file)
{
    BSShaderProperty_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace f4m_142831900

// @f4 0x142831940
// BSWaterShaderProperty::IsEqual   bswatershaderproperty.cpp:96
namespace f4m_142831950 {
class BSWaterShaderProperty;

bool BSWaterShaderProperty_IsEqual(const BSWaterShaderProperty*)
{
    return false;
}
}   // namespace f4m_142831950

// @f4 0x142831950
// BSWaterShaderProperty::CreateObject   bswatershaderproperty.cpp:28
namespace f4m_142831960 {
extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* BSWaterShaderProperty_ctor(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);

struct AutoTag_142831960 {
    uint32_t prev;

    AutoTag_142831960(uint32_t v)
    {
        prev = etMemContextS;
        etMemContextS = v;
    }

    ~AutoTag_142831960()
    {
        etMemContextS = prev;
    }
};

static inline void* GetMemMgr_142831960()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// Allocates and constructs a 0xc0-byte object under TLS tag 0x3b.
// src: reasoned name
void* AllocWithTag_142831960()
{
    AutoTag_142831960 guard(0x3b);
    void* obj = MemoryManager_Allocate(GetMemMgr_142831960(), 0xc0, 0, false);
    if (obj) {
        return BSWaterShaderProperty_ctor(obj);
    }
    return 0;
}
}   // namespace f4m_142831960

// @f4 0x1428319e0
// BSWaterShaderProperty::PostLinkObject   bswatershaderproperty.cpp:101
namespace f4m_1428319f0 {
void NiObjectNET_PostLinkObject();

void BSWaterShaderProperty_PostLinkObject(void)
{
    NiObjectNET_PostLinkObject();
    return;
}
}   // namespace f4m_1428319f0

// @f4 0x142831a70
// BSWaterShaderProperty::~BSWaterShaderProperty   bswatershaderproperty.cpp:122
namespace f4m_142831a80 {
struct Handle {
    uint64_t unk00;
};

void BSShaderProperty_RenderPassArray_Clear(Handle* handle) throw();
void BSTArrayBase_dtor(uint32_t* size) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

struct WaterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Release() throw()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(&size);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class BSShaderProperty_FUN_1427bb9d0 {
public:
    virtual ~BSShaderProperty_FUN_1427bb9d0() throw();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
};

// src: RTTI (class name)
class BSWaterShaderProperty : public BSShaderProperty_FUN_1427bb9d0 {
public:
    virtual ~BSWaterShaderProperty() throw();
    Handle first;
    Handle second;
    uint64_t unk98;
    uint64_t unkA0;
    WaterArray array;
};

BSWaterShaderProperty::~BSWaterShaderProperty() throw()
{
    array.Release();
    BSShaderProperty_RenderPassArray_Clear(&second);
    BSShaderProperty_RenderPassArray_Clear(&first);
}
}   // namespace f4m_142831a80

// @f4 0x142831af0
// BSWaterShaderProperty::QShader   bswatershaderproperty.cpp:130
namespace f4m_142831b00 {
class BSWaterShaderProperty;

unsigned int BSWaterShaderProperty_QShader(const BSWaterShaderProperty*)
{
    return 10u;
}
}   // namespace f4m_142831b00

// @f4 0x142831b00
// BSWaterShaderProperty::GetRenderPasses   bswatershaderproperty.cpp:285
namespace f4m_142831b10 {
// BSWaterShaderProperty, virtual function slot 43 (src: RTTI owner).
// Builds the water render pass list for one geometry and render mode.

class BSLight;

struct BSRenderPass
{
    uint8_t pad00[0x4c];
    uint8_t passGroup;  // 4c

    void SetLights(uint8_t numLights, BSLight** lights);
};

struct BSShaderPropertyLightData
{
    uint32_t pad00;
    uint32_t lightCount;  // 04
    uint32_t frame;       // 08
};

struct ShaderLightOwner
{
    uint8_t pad000[0x140];
    BSShaderPropertyLightData lightData;  // 140

    BSShaderPropertyLightData* GetLightData() { return this ? &lightData : 0; }
};

struct WaterParams
{
    uint8_t pad000[0x162];
    uint8_t reflections;  // 162
};

struct BSShaderAccumulatorW
{
    uint8_t pad000[0x558];
    void* lightContext;  // 558
};

struct BSRenderPassList
{
    BSRenderPass* head;
};

struct BSWaterShaderProperty
{
    uint8_t pad00[0x2c];
    uint32_t lastKey;            // 2c
    uint8_t pad30[0x08];
    BSRenderPassList passes;     // 38
    uint8_t pad40[0x08];
    ShaderLightOwner* lightOwner;  // 48
    uint8_t pad50[0x08];
    WaterParams* params;         // 58
    uint32_t lightFrame;         // 60
    uint8_t pad64[0x0c];
    uint32_t flags;              // 70

    BSRenderPassList* BSWaterShaderProperty_GetRenderPasses(void* geometry, int renderMode, BSShaderAccumulatorW* accumulator);
};

extern uint8_t BSWaterShaderProperty_bEnabled;
extern uint8_t BSShaderAccumulator_bSimpleWaterMode;
extern bool BSWaterShader_bUnderWater;
extern uint8_t DAT_146721bc4;
extern uint8_t DAT_146721bd1;
extern void* DAT_146721d28;
extern void* BSWaterShader_pInstance;

BSRenderPassList* BSWaterShaderProperty_GetSimpleRenderPassArray(BSWaterShaderProperty* self, void* geometry, int renderMode, BSShaderAccumulatorW* accumulator);
uint64_t BSGeometry_GetVertexDesc(void* geometry);
void BSShaderProperty_ClearRenderPasses(BSWaterShaderProperty* self);
BSRenderPass* BSShaderProperty_RenderPassArray_Add(BSRenderPassList* list, void* shader, BSWaterShaderProperty* property, void* geometry,
    uint32_t technique, uint8_t a5, void* a6, void* a7, void* a8, void* a9);
uint32_t BSShaderPropertyLightData_GetNumberofShadowLights(BSShaderPropertyLightData* data, BSWaterShaderProperty* property);
uint32_t BSShaderPropertyLightData_GetNumberofActiveLights(BSShaderPropertyLightData* data);
uint32_t BSShaderPropertyLightData_CreateActiveLightList(BSShaderPropertyLightData* data, BSLight** lights, uint32_t maxLights, void* context, uint8_t a4);

BSRenderPassList* BSWaterShaderProperty::BSWaterShaderProperty_GetRenderPasses(void* geometry, int renderMode, BSShaderAccumulatorW* accumulator)
{
    if (!BSWaterShaderProperty_bEnabled)
        return 0;
    if ((uint32_t)(renderMode - 13) <= 4)
        return 0;
    if (BSShaderAccumulator_bSimpleWaterMode)
        return BSWaterShaderProperty_GetSimpleRenderPassArray(this, geometry, renderMode, accumulator);

    uint32_t f = flags;
    bool b20 = (f & 0x20) > 0;
    bool b40 = (f & 0x40) > 0;
    bool b80 = (f & 0x80) > 0;
    bool b04 = (f & 4) > 0;
    bool b02 = (f & 2) > 0;
    bool b01 = (f & 1) > 0;
    bool b200 = (f & 0x200) > 0;
    bool b100 = (f & 0x100) > 0;
    bool either = b100 | b200;
    bool hasF00 = (BSGeometry_GetVertexDesc(geometry) & 0xf00) != 0;

    if (BSWaterShader_bUnderWater != b20)
    {
        BSShaderProperty_ClearRenderPasses(this);
        b20 = BSWaterShader_bUnderWater;
        if (b20)
            flags |= 0x20;
        else
            flags &= ~0x20u;
    }

    BSShaderPropertyLightData* data = lightOwner->GetLightData();
    uint32_t key = (renderMode << 8) | (data ? data->lightCount : 0);
    if (!((passes.head && lightOwner->GetLightData()->frame < lightFrame && !(lightOwner->GetLightData()->lightCount > 0) && lastKey == key)))
    {
    lastKey = key;
    BSShaderProperty_ClearRenderPasses(this);

    uint32_t technique = 0;
    if (either)
        technique = 1;
    if (b01 || hasF00)
        technique |= 2;
    if (b40)
        technique |= 4;
    if (b80)
        technique |= 8;
    if (DAT_146721bc4)
        technique |= 0x20;
    if (b01)
        technique |= 0x40;
    if (b200)
        technique |= 0x80;
    if (b20)
        technique |= 0x1800;
    else if (b04)
        technique |= 0x10;
    if (DAT_146721bd1 && params && params->reflections)
        technique |= 0x200;
    uint32_t high = 0;
    if (b02)
    {
        technique = 0;
        if (b40)
        {
            technique = 4;
            if (DAT_146721bd1 && params && params->reflections)
                technique = 0x204;
        }
        high = 8;
        if (DAT_146721d28)
            technique |= 0x400;
    }
    BSShaderProperty_RenderPassArray_Add(&passes, BSWaterShader_pInstance, this, geometry, (high << 13) | technique, 0, 0, 0, 0, 0);

    if (DAT_146721bd1 && !b20 && params && params->reflections)
    {
        uint32_t t;
        if (b02)
            t = 0x10200;
        else
            t = b01 ? 0x242 : 0x200;
        BSRenderPass* pass = BSShaderProperty_RenderPassArray_Add(&passes, BSWaterShader_pInstance, this, geometry, t, 0, 0, 0, 0, 0);
        pass->passGroup = (b01 ? 1 : 0) + 14;
    }

    if (!b02)
    {
        uint32_t t;
        if (!b01)
        {
            t = 0x18000;
            if (either)
                t = 0x18001;
            if (b20)
                t |= 0x1000;
            t |= 0x10;
            BSRenderPass* pass = BSShaderProperty_RenderPassArray_Add(&passes, BSWaterShader_pInstance, this, geometry, t, 0, 0, 0, 0, 0);
            pass->passGroup = 13;
            pass = BSShaderProperty_RenderPassArray_Add(&passes, BSWaterShader_pInstance, this, geometry, 0x800, 0, 0, 0, 0, 0);
            pass->passGroup = 29;
            t = 0x12000;
        }
        else
            t = 0x14040;
        BSRenderPass* pass = BSShaderProperty_RenderPassArray_Add(&passes, BSWaterShader_pInstance, this, geometry, t, 0, 0, 0, 0, 0);
        pass->passGroup = (b01 ? 0 : 1) + 27;
    }

    BSShaderPropertyLightData* lights = lightOwner->GetLightData();
    if (BSShaderPropertyLightData_GetNumberofShadowLights(lightOwner->GetLightData(), this) + BSShaderPropertyLightData_GetNumberofActiveLights(lights) != 0 && !b20)
    {
        BSLight* lightList[7];
        uint32_t count = BSShaderPropertyLightData_CreateActiveLightList(lightOwner->GetLightData(), lightList, 7, accumulator->lightContext, 0);
        uint32_t t = 0;
        if (either)
            t = 1;
        t |= 2;
        uint32_t n = count - 1;
        if (n > 7)
            n = 7;
        t |= n << 13;
        if (b01)
            t |= 0x40;
        BSRenderPass* pass = BSShaderProperty_RenderPassArray_Add(&passes, BSWaterShader_pInstance, this, geometry, t, 0, 0, 0, 0, 0);
        pass->SetLights((uint8_t)count, lightList);
    }
    }
    return &passes;
}
}   // namespace f4m_142831b10

// @f4 0x142832020
// BSWaterShaderProperty::GetRenderPasses_ShadowMapOrMask   bswatershaderproperty.cpp:515
namespace f4m_142832030 {
// src: modding community (BSRenderPass: its pass-group byte at +0x4C)
struct BloodSplatterRenderPass {
    uint8_t unk00[0x4c];
    uint8_t passGroup;  // 4C
};

// src: modding community (BSShaderProperty::RenderPassArray, the property's render-pass list)
struct BloodSplatterPassList {
    void* head;  // 00
};

class BSShader;
extern BSShader* BSWaterShader_pInstance;  // the water shader

void BSShaderProperty_RenderPassArray_Clear(BloodSplatterPassList* list);  // RenderPassArray::Clear
BloodSplatterRenderPass* BSShaderProperty_RenderPassArray_Add(BloodSplatterPassList* list, BSShader* shader, void* property, void* geometry,
                                       uint32_t technique, bool unk, void* light0, void* light1, void* light2, void* light3);  // RenderPassArray::EmplacePass

// src: reasoned layout from this function: a render pass, its technique at +0x48
struct WaterRenderPassView {
    uint8_t unk00[0x48];
    uint32_t technique;  // 48
};

extern bool BSWaterShaderProperty_bEnabled;  // water depth passes enabled

// src: RTTI (.?AVBSWaterShaderProperty@@, a BSShaderProperty); fields from this function
struct WaterShaderPropertyView {
    void* vtable;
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
    BloodSplatterPassList depthPasses;  // 90
};

// src: modding community (BSShaderProperty::GetDepthPasses(geometry, renderMode, accumulator), slot 44) and RTTI.
// For render mode 14 (with water depth passes enabled) keeps one pass of technique 0x10800 for the water shader and
// returns the list; other modes have none.
BloodSplatterPassList* GetDepthPasses(WaterShaderPropertyView* property, void* geometry, uint32_t renderMode, void* accumulator)
{
    if (renderMode != 0xe || !BSWaterShaderProperty_bEnabled) {
        return 0;
    }
    WaterRenderPassView* first = static_cast<WaterRenderPassView*>(property->depthPasses.head);
    if (first && first->technique != 0x10800) {
        BSShaderProperty_RenderPassArray_Clear(&property->depthPasses);
    }
    if (!property->depthPasses.head) {
        BSShaderProperty_RenderPassArray_Add(&property->depthPasses, BSWaterShader_pInstance, property, geometry, 0x10800, false, 0, 0, 0, 0);
    }
    return &property->depthPasses;
}
}   // namespace f4m_142832030

// @f4 0x1428320e0
// BSWaterShaderProperty::GetRenderPasses_LocalMap   bswatershaderproperty.cpp:550
namespace f4m_1428320f0 {
extern char BSWaterShaderProperty_bEnabled;
extern void* BSWaterShader_pInstance;

struct Material_1428320f0
{
    char pad00[0x48];
    uint32_t key;               // 0x48
};

struct Geometry_1428320f0
{
    char pad00[0x150];
    uint64_t flags;             // 0x150
};

struct Property_1428320f0
{
    char pad00[0x88];
    Material_1428320f0* material;   // 0x88
};

void BSShaderProperty_RenderPassArray_Clear(Material_1428320f0** slot, Geometry_1428320f0* geometry);
void BSShaderProperty_RenderPassArray_Add(Material_1428320f0** slot, void* a, void* owner, Geometry_1428320f0* geometry, uint32_t key, bool b, void* c, void* d, void* e, void* f);

Material_1428320f0** BSWaterShaderProperty_GetRenderPasses_LocalMap(Property_1428320f0* self, Geometry_1428320f0* geometry)
{
    if (!BSWaterShaderProperty_bEnabled)
        return 0;
    uint32_t key = 0;
    if ((uint8_t)(geometry->flags >> 22) & 0x3c)
        key = 1;
    key |= 0x10002;
    if (self->material && self->material->key != key)
        BSShaderProperty_RenderPassArray_Clear(&self->material, geometry);
    if (!self->material)
        BSShaderProperty_RenderPassArray_Add(&self->material, BSWaterShader_pInstance, self, geometry, key, false, 0, 0, 0, 0);
    return &self->material;
}
}   // namespace f4m_1428320f0

// @f4 0x1428321c0
// BSWaterShaderProperty::GetDebugRenderPasses   bswatershaderproperty.cpp:220
namespace f4m_1428321d0 {
// src: PC_PDB_2019 0x1428321d0

struct NiPoint4 { float x, y, z, w; };
struct NiMatrix3 { NiPoint4 m_pEntry[3]; };
struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
struct NiBound {
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRefCount() {
        long c = _InterlockedDecrement(&m_uiRefCount);
        if (c == 0) DeleteThis();
        return c;
    }
};

struct TextureHeader {
    unsigned int uiBits0;
    unsigned int uiBits1;
};

struct BSGraphicsTexture {
    void* pSRView;
    void* pTexture2D;
    void* pUAView;
    void* pStreamData;
    void* pRequestEventToWait;
    TextureHeader Header;
    unsigned int PendingRequests;
    unsigned int uiRefCount;
    unsigned int uiCreationFrame;
    unsigned char uiMinLOD;
    unsigned char uiDegradeLevel;
};

class NiTexture : public NiRefObject {
public:
    void* m_kName;
    unsigned int uiFlags;
    NiTexture* m_pkPrev;
    NiTexture* m_pkNext;
    void* spStream;
    BSGraphicsTexture* pRendererTexture;
};

template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* p) : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* operator->() const { return m_pObject; }
};

class BSShader;
class BSLight;
class BSShaderProperty;

class NiObjectNET : public NiObject {
public:
    void* m_kName;
    void* m_spControllers;
    void* pExtra;
};

class NiAVObject : public NiObjectNET {
public:
    void* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    void* m_spCollisionObject;
    unsigned __int64 m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class BSGeometry : public NiAVObject {
public:
    NiBound kModelBound;
    void* spProperties[2];
    void* spSkinInstance;
    void* pRendererData;
    unsigned __int64 uiVertexDesc;
};

class BSRenderPass {
public:
    char* pCommandBuffer;
    BSShader* pShader;
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
    void* pInstanceGroupPass;
    void* pDebrisInstanceGroupPass;
    BSLight** ppSceneLights;
    BSRenderPass* pNext;
    BSRenderPass* pPassGroupNext;
    unsigned int uiPassEnum;
    unsigned char eAccumulationHint;
    unsigned char ucExtraParam;
};

class BSShaderMaterial {
public:
    virtual ~BSShaderMaterial();
    unsigned int uiRefCount;
    float kTexCoordOffset[4];
    float kTexCoordScale[4];
    unsigned int uiHashKey;
    unsigned int uiUniqueCode;
};

class BSWaterShaderMaterial : public BSShaderMaterial {
public:
    NiTexture* spStaticReflectionMap;
    NiTexture* spNormalMap01;
};

class BSShaderProperty : public NiObjectNET {
public:
    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    class RenderPassArray {
    public:
        BSRenderPass* pPassList;
        BSRenderPass* Add(BSShader* apShader, BSShaderProperty* apProperty, BSGeometry* apGeom, unsigned int auiPassEnum, unsigned char aucExtra, BSLight* apLight0, BSLight* apLight1, BSLight* apLight2, BSLight* apLight3);
    };
    RenderPassArray kRenderPassList;
    RenderPassArray kDebugRenderPassList;
    void* pFadeNode;
    void* pEffectData;
    BSShaderMaterial* pMaterial;
    unsigned int uiLastAccumTime;
    float fLODFade;
    unsigned int ClearRenderPassesLock;
};

extern BSShader* BSUtilityShader_pInstance;
extern int DAT_146721c1c;

class BSWaterShaderProperty : public BSShaderProperty {
public:
    unsigned int uiWaterFlags;
    BSShaderProperty::RenderPassArray* GetDebugRenderPasses(BSGeometry* apGeom);
};

BSShaderProperty::RenderPassArray* BSWaterShaderProperty::GetDebugRenderPasses(BSGeometry* apGeom) {
    if ((uiWaterFlags & 2) > 0) {
        return 0;
    }
    unsigned int passEnum = 10;
    if ((uiWaterFlags & 0x100) > 0 || (uiWaterFlags & 0x200) > 0 || ((unsigned char)(apGeom->uiVertexDesc >> 22) & 0x3c) != 0) {
        passEnum = 11;
    }
    if (!kDebugRenderPassList.pPassList) {
        kDebugRenderPassList.Add(0, 0, 0, 0, 0, 0, 0, 0, 0);
    }
    BSRenderPass* pass = kDebugRenderPassList.pPassList;
    if (pass->pShader != BSUtilityShader_pInstance) {
        pass->pShader = BSUtilityShader_pInstance;
        pass->pShaderProperty = this;
        pass->uiPassEnum = passEnum | 0x20000;
        pass->pGeometry = apGeom;
        if (DAT_146721c1c == 7) {
            pass->ucExtraParam = 0xff;
            NiTexture* tex = ((BSWaterShaderMaterial*)pMaterial)->spNormalMap01;
            if (tex) {
                NiPointer<NiTexture> ref(tex);
                pass->ucExtraParam = (int)((float)ref->pRendererTexture->uiDegradeLevel * 0.5f * 255.0f);
            }
        } else {
            pass->ucExtraParam = 0x80;
        }
    }
    return &kDebugRenderPassList;
}
}   // namespace f4m_1428321d0

// @f4 0x1428322f0
// BSWaterShaderProperty::ForEachTexture   bswatershaderproperty.cpp:580
namespace f4m_142832300 {
struct TextureResource;

template <class T>
struct Ptr_142832300 {
    T* object;
    operator T*() const { return object; }
    T* get() const { return object; }
};

class TextureVisitor {
public:
    virtual void UnusedSlot0();
    virtual int Visit(TextureResource* texture);
};

struct WaterTextureSet {
    char reserved[0x40];
    Ptr_142832300<TextureResource> textures[3];
    TextureResource* Get(int i) const { return textures[i]; }
};

struct BSWaterShaderProperty {
    char reserved[0x58];
    WaterTextureSet* textureSet;
    WaterTextureSet* GetTextureSet() const { return textureSet; }
};
int BSWaterShaderProperty_ForEachTexture(BSWaterShaderProperty* property, TextureVisitor* visitor)
{
    int result = 1;
    if (property->textureSet)
    {
        result = visitor->Visit(property->textureSet->textures[0]);
        if (result <= 0)
            return result;
        result = visitor->Visit(property->textureSet->textures[1]);
        if (result <= 0)
            return result;
        result = visitor->Visit(property->textureSet->textures[2]);
    }
    return result;
}
}   // namespace f4m_142832300

// @f4 0x142832360
// BSWaterShaderProperty::GetSimpleRenderPassArray   bswatershaderproperty.cpp:611
namespace f4m_142832370 {
// BSWaterShaderProperty helper: builds the single simple water pass when the simple-water
// setting is on (tail callee of the slot 43 render pass builder).

struct BSRenderPass
{
    uint8_t pad00[0x48];
    uint32_t technique;  // 48
};

struct BSRenderPassList
{
    BSRenderPass* head;
};

struct WaterGeometry
{
    uint8_t pad000[0x150];
    uint64_t shaderFlags;  // 150
};

struct BSWaterShaderPropertySimple
{
    uint8_t pad00[0x70];
    uint32_t flags;               // 70
    uint8_t pad74[0x14];
    BSRenderPassList passes;      // 88
};

extern void* BSWaterShader_pInstance;

void BSShaderProperty_RenderPassArray_Clear(BSRenderPassList* list);
BSRenderPass* BSShaderProperty_RenderPassArray_Add(BSRenderPassList* list, void* shader, BSWaterShaderPropertySimple* property, WaterGeometry* geometry,
    uint32_t technique, uint8_t a5, void* a6, void* a7, void* a8, void* a9);

BSRenderPassList* BSWaterShaderProperty_GetSimpleRenderPassArray(BSWaterShaderPropertySimple* self, WaterGeometry* geometry, int renderMode, void* accumulator)
{
    uint32_t technique = 0;
    if ((uint8_t)(geometry->shaderFlags >> 22) & 0x3c)
        technique = 1;
    technique |= 0x10002;
    uint32_t f = self->flags;
    if ((f & 0x40) > 0)
        technique |= 4;
    if ((f & 0x2000) > 0)
        technique |= 0x100;
    BSRenderPassList* list = &self->passes;
    BSRenderPass* head = list->head;
    if (head && head->technique != technique)
        BSShaderProperty_RenderPassArray_Clear(list);
    if (!list->head)
        BSShaderProperty_RenderPassArray_Add(list, BSWaterShader_pInstance, self, geometry, technique, 0, 0, 0, 0, 0);
    return list;
}
}   // namespace f4m_142832370

// @f4 0x142832430
// BSWaterShaderProperty::ClearUnusedMaterialValues   bswatershaderproperty.cpp:636
namespace f4m_142832440 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface142832440_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void BSWaterShaderProperty_ClearUnusedMaterialValues(uint64_t arg1)
{
    const uint8_t value101 = *reinterpret_cast<const uint8_t*>(arg1 + 0x70);
    const uint64_t value141 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    if (!((value101 & 0x40) > 0)) {
        const uint64_t value231 = *reinterpret_cast<const uint64_t*>(value141 + 0x38);
        if (!(value231 == 0)) {
            *reinterpret_cast<uint64_t*>(value141 + 0x38) = 0;
            const uint32_t atomicValue401 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value231)->value));
            if (!(atomicValue401 != 0)) {
                const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value231);
                reinterpret_cast<DispatchInterface142832440_31*>(value231)->Invoke();
            }
        }
    }
    const uint32_t value521 = *reinterpret_cast<const uint32_t*>(arg1 + 0x70);
    if (!((value521 & 0x1000) > 0)) {
        *reinterpret_cast<uint8_t*>(value141 + 0x160) = 0;
    }
}
}   // namespace f4m_142832440

// @f4 0x1428324b0
// BSWaterShaderProperty::DoClearRenderPasses   bswatershaderproperty.cpp:654
namespace f4m_1428324c0 {
struct Object;

struct Member88_Object
{
	char data[0x8];
};

struct Member90_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x88];
	Member88_Object k88;
	Member90_Object k90;
};

void BSShaderProperty_RenderPassArray_Clear(void*);

void BSWaterShaderProperty_DoClearRenderPasses(Object* apThis)
{
	BSShaderProperty_RenderPassArray_Clear(&apThis->k88);
	BSShaderProperty_RenderPassArray_Clear(&apThis->k90);
}
}   // namespace f4m_1428324c0

// @f4 0x1428324e0
// CreateNS_BSWaterShaderProperty::Create   bswatershaderproperty.cpp:28
namespace f4m_1428324f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSWaterShaderProperty_CreateObject();

void CreateNS_BSWaterShaderProperty_Create(void)
{
    BSWaterShaderProperty_CreateObject();
    return;
}
}   // namespace f4m_1428324f0

// @f4 0x1428324f0
// BSWaterShaderProperty::`scalar deleting destructor'
namespace f4m_142832500 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSWaterShaderProperty_dtor(void*, int);

void* BSWaterShaderProperty_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSWaterShaderProperty_dtor(apArg1, apArg2);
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
}   // namespace f4m_142832500

// @f4 0x142832550
// BSWaterShaderProperty::GetMaterialType   bswatershaderproperty.h:149
namespace f4m_142832560 {
class BSWaterShaderProperty;

unsigned int BSWaterShaderProperty_GetMaterialType(const BSWaterShaderProperty*)
{
    return 3u;
}
}   // namespace f4m_142832560

// @f4 0x142832560
// BSWaterShaderUniqueFeatures::GetNumSpecularLightsMask   bswatershadercommon.h:96
namespace f4m_142832570 {
// A level clamped to at most 7, shifted into bits 13-15.
unsigned int BSWaterShaderUniqueFeatures_GetNumSpecularLightsMask(unsigned int a_level)
{
	if (a_level > 7)
		a_level = 7;
	return a_level << 13;
}
}   // namespace f4m_142832570

// @f4 0x142832570
// BSWaterShaderProperty::GetRTTI   bswatershaderproperty.h:39
namespace f4m_142832580 {
struct NiRTTI;
extern const NiRTTI BSWaterShaderProperty_ms_RTTI;

class BSWaterShaderProperty {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSWaterShaderProperty::GetRTTI() const
{
    return &BSWaterShaderProperty_ms_RTTI;
}
}   // namespace f4m_142832580

// @f4 0x142832580
// BSWaterShaderUniqueFeatures::GetUniqueFeatureMask   bswatershadercommon.h:87
namespace f4m_142832590 {
// src: reasoned - transforms the argument
unsigned int BSWaterShaderUniqueFeatures_GetUniqueFeatureMask(unsigned int value)
{
    return value << 13;
}
}   // namespace f4m_142832590

// @f4 0x142832590
// BSWaterShaderMaterial::QNormalTexture01   bswatershadermaterial.h:66
namespace f4m_1428325a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* BSWaterShaderMaterial_QNormalTexture01(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1428325a0

// @f4 0x1428325a0
// BSWaterShaderProperty::QSSREnabled   bswatershaderproperty.h:131
namespace f4m_1428325b0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x162.  src: reasoned name
struct Part {
    char unknown000[0x162];
    bool flag;
};

// An object with an optional part at +0x58.  src: reasoned name
struct Owner {
    char unknown000[0x58];
    Part* part;

    bool BSWaterShaderProperty_QSSREnabled() const;
};

// The part's value, or the default when there is no part.
bool Owner::BSWaterShaderProperty_QSSREnabled() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_1428325b0

// @f4 0x1428325c0
// BSWaterShaderProperty::QWaterShaderMaterial   bswatershaderproperty.h:123
namespace f4m_1428325d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

void* BSWaterShaderProperty_QWaterShaderMaterial(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_1428325d0

// @f4 0x142b4bbd0
// `dynamic initializer for 'BSWaterShaderProperty::WaterColorMult''   bswatershaderproperty.cpp:21
namespace f4m_142b4bbe0 {
extern int NiColorA_WHITE;
extern int DAT_143848ca4;
extern int DAT_143848ca8;
extern int DAT_143848cac;
extern int BSWaterShaderProperty_WaterColorMult;
extern int DAT_146723074;
extern int DAT_146723078;
extern int DAT_14672307c;

int init_WaterColorMult()
{
    BSWaterShaderProperty_WaterColorMult = NiColorA_WHITE;
    DAT_146723074 = DAT_143848ca4;
    DAT_146723078 = DAT_143848ca8;
    DAT_14672307c = DAT_143848cac;
    return DAT_143848cac;
}
}   // namespace f4m_142b4bbe0

// @f4 0x142b4bc10
// `dynamic initializer for 'BSWaterShaderProperty::bForceLowDetailWater''   bswatershaderproperty.cpp:23
namespace f4m_142b4bc20 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting BSWaterShaderProperty_bForceLowDetailWater;   // INISetting "bForceLowDetailWater:Water"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bForceLowDetailWater();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForceLowDetailWater:Water": registers it with the INISettingCollection.
// src: STRING "bForceLowDetailWater:Water" (the key of the setting at BSWaterShaderProperty_bForceLowDetailWater)
void InitINISetting_bForceLowDetailWater_Water()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&BSWaterShaderProperty_bForceLowDetailWater);
    etMemContextS = uiSaved;
    atexit_f(destroy_bForceLowDetailWater);
}
}   // namespace f4m_142b4bc20

// @f4 0x142b4bc70
// `dynamic initializer for 'BSWaterShaderProperty::ms_RTTI''   bswatershaderproperty.cpp:106
namespace f4m_142b4bc80 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSWaterShaderProperty_ms_RTTI;
extern TypeInfo BSShaderProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSWaterShaderProperty type by name.  src: STRING "BSWaterShaderProperty"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSWaterShaderProperty_ms_RTTI, "BSWaterShaderProperty", &BSShaderProperty_ms_RTTI);
}
}   // namespace f4m_142b4bc80

// @f4 0x142c093a0
// `dynamic atexit destructor for 'BSWaterShaderProperty::bForceLowDetailWater''
namespace f4m_142c093b0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* BSWaterShaderProperty_bForceLowDetailWater;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bForceLowDetailWater:Water" (the key of the setting at BSWaterShaderProperty_bForceLowDetailWater)
void DestroyINISetting_bForceLowDetailWater_Water()
{
	BSWaterShaderProperty_bForceLowDetailWater = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&BSWaterShaderProperty_bForceLowDetailWater));
	Setting_dtor(&BSWaterShaderProperty_bForceLowDetailWater);
}
}   // namespace f4m_142c093b0
