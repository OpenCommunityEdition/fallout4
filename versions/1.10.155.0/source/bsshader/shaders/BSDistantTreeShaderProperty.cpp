#include "f4_common.h"
#include <intrin.h>
#include <d3d11.h>
#include <DirectXMath.h>
#include "NiPoint3A.h"

// @f4 0x1428890a0
// BSDistantTreeShaderProperty::~BSDistantTreeShaderProperty   bsdistanttreeshaderproperty.cpp:40
namespace f4m_1428890b0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// src: RTTI (??_7BSDistantTreeShaderProperty@@6B@ at DAT_143099868, the vtable this teardown installs).
extern const void* DAT_143099868;

// A BSDistantTreeShaderProperty: the shader-property base part (torn down by BSShaderProperty_dtor) up to +0x78, then a
// reference-counted pointer of its own.
struct BSDistantTreeShaderProperty
{
	const void* m_vtable;  // 00
	uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;  // 08-3F
	uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70;  // 40-77
	NiPointer<NiRefObject> m_object78;  // 78

	void* BSDistantTreeShaderProperty_dtor();
	void* BSShaderProperty_dtor();
};

// The destructor written out: installs the class's vtable, sets the pointer at +0x78 to null (releasing what it
// held), the member's own release (now of null), then the base part's teardown.
void* BSDistantTreeShaderProperty::BSDistantTreeShaderProperty_dtor()
{
	m_vtable = &DAT_143099868;
	NiRefObject* old = m_object78.m_object;
	if (old) {
		m_object78.m_object = 0;
		old->DecRefCount();
	}
	m_object78.Release();
	return BSShaderProperty_dtor();
}
}   // namespace f4m_1428890b0

// @f4 0x142889110
// BSDistantTreeShaderProperty::QShader   bsdistanttreeshaderproperty.cpp:50
namespace f4m_142889120 {
class BSDistantTreeShaderProperty;

unsigned int BSDistantTreeShaderProperty_QShader(const BSDistantTreeShaderProperty*)
{
    return 2u;
}
}   // namespace f4m_142889120

// @f4 0x142889120
// BSDistantTreeShaderProperty::SetupGeometry   bsdistanttreeshaderproperty.cpp:107
namespace f4m_142889130 {
class BSDistantTreeShaderProperty;

bool BSDistantTreeShaderProperty_SetupGeometry(const BSDistantTreeShaderProperty*)
{
    return true;
}
}   // namespace f4m_142889130

// @f4 0x142889130
// BSDistantTreeShaderProperty::GetRenderPasses   bsdistanttreeshaderproperty.cpp:114
namespace f4m_142889140 {
struct BSRenderPass {
    uint8_t unk00[0x4c];
    uint8_t unk4C;
};

struct RenderPassList {
    BSRenderPass* head;

    BSRenderPass* BSShaderProperty_RenderPassArray_Add(void* technique, void* property, void* geometry, uint32_t passEnum, bool flag,
                                void* lightA, void* lightB, void* lightC, void* lightD);
};

extern void* BSDistantTreeShader_pInstance;

struct BSDistantTreeShaderProperty {
    const void* const* vtable;
    uint8_t unk08[0x30];
    RenderPassList renderPasses;  // 38

    RenderPassList* BSShaderProperty_GetSilhouetteRenderPass(void* geometry);
    RenderPassList* BSDistantTreeShaderProperty_GetRenderPasses(void* geometry, uint32_t renderMode);
};

// Builds the render pass list for the given render mode.
RenderPassList* BSDistantTreeShaderProperty::BSDistantTreeShaderProperty_GetRenderPasses(void* geometry, uint32_t renderMode)
{
    if (renderMode - 13 <= 4)
        return 0;
    if (renderMode - 22 <= 1)
        return BSShaderProperty_GetSilhouetteRenderPass(geometry);
    if (renderPasses.head == 0)
        renderPasses.BSShaderProperty_RenderPassArray_Add(BSDistantTreeShader_pInstance, this, geometry, 0, false, 0, 0, 0, 0)->unk4C = 8;
    return &renderPasses;
}
}   // namespace f4m_142889140

// @f4 0x1428891b0
// BSDistantTreeShaderProperty::GetRenderDepthPass   bsdistanttreeshaderproperty.cpp:139
namespace f4m_1428891c0 {
extern void* BSDistantTreeShader_pInstance;

extern void* BSRenderPass_op_new(int size);
extern void* BSRenderPass_ctor(void* object, void* data, void* owner, void* param, int a5, bool a6, void* a7);

class BSDistantTreeShaderProperty {
public:
    void* BSDistantTreeShaderProperty_GetRenderDepthPass(void* param);

    void* unk00; void* unk08; void* unk10; void* unk18;
    void* unk20; void* unk28; void* unk30; void* unk38;
    void* unk40; void* unk48; void* unk50; void* unk58;
    void* unk60; void* unk68; void* unk70; void* unk78;
    void* property;
};

void* BSDistantTreeShaderProperty::BSDistantTreeShaderProperty_GetRenderDepthPass(void* param)
{
    if (property == nullptr)
    {
        void* object = BSRenderPass_op_new(0x58);
        property = object ? BSRenderPass_ctor(object, BSDistantTreeShader_pInstance, this, param, 1, false, nullptr) : object;
    }
    return property;
}
}   // namespace f4m_1428891c0

// @f4 0x142889240
// BSDistantTreeShaderProperty::ForEachTexture   bsdistanttreeshaderproperty.cpp:154
namespace f4m_142889250 {
struct TextureResource;

class TextureVisitor {
public:
    virtual void UnusedSlot0();
    virtual int Visit(TextureResource* texture);
};

struct BSDistantTreeShaderProperty {
    char reserved[0x78];
    TextureResource* textures[1];
};

void BSDistantTreeShaderProperty_ForEachTexture(BSDistantTreeShaderProperty* property, TextureVisitor* visitor) {
    for (int index = 0; index < 1; ++index) {
        if (visitor->Visit(property->textures[index]) <= 0) {
            break;
        }
    }
}
}   // namespace f4m_142889250

// @f4 0x142889290
// BSDistantTreeShaderProperty::`scalar deleting destructor'
namespace f4m_1428892a0 {
extern const void* const DAT_143099868[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* object, int mode);
void BSShaderProperty_dtor(void* object);

struct RefCountedHandle_1428892a0
{
    virtual void unk00();
    virtual void unk08();

    long refCount;                                      
};

struct PropertyObject_1428892a0
{
    const void* const* vtable;                          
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
    RefCountedHandle_1428892a0* handle;                 
};

void* BSDistantTreeShaderProperty_scalar_deleting_destructor(PropertyObject_1428892a0* object, uint32_t flags)
{
    object->vtable = DAT_143099868;

    RefCountedHandle_1428892a0* first = object->handle;
    if (first)
    {
        object->handle = 0;
        long count0 = _InterlockedDecrement(&first->refCount);
        if (count0 == 0)
            first->unk08();
    }

    RefCountedHandle_1428892a0* second = object->handle;
    if (second && _InterlockedDecrement(&second->refCount) == 0)
        second->unk08();

    BSShaderProperty_dtor(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1428892a0

// @f4 0x142889330
// BSDistantTreeShaderProperty::GetBaseTexture   bsdistanttreeshaderproperty.h:49
namespace f4m_142889340 {
class BSDistantTreeShaderProperty;

void *BSDistantTreeShaderProperty_GetBaseTexture(const BSDistantTreeShaderProperty *property)
{
    return *reinterpret_cast<void *const *>(reinterpret_cast<const char *>(property) + 0x78);
}
}   // namespace f4m_142889340

// @f4 0x142889340
// BSDistantTreeShaderProperty::GetRTTI   bsdistanttreeshaderproperty.h:29
namespace f4m_142889350 {
class NiRTTI;
class BSDistantTreeShaderProperty;
extern const NiRTTI BSDistantTreeShaderProperty_ms_RTTI;

// src: RTTI identifies the receiver of BSDistantTreeShaderProperty_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSDistantTreeShaderProperty_GetRTTI(const BSDistantTreeShaderProperty*)
{
    return &BSDistantTreeShaderProperty_ms_RTTI;
}
}   // namespace f4m_142889350

// @f4 0x142889350
// BSDistantTreeShaderProperty::GetTexture   bsdistanttreeshaderproperty.h:52
namespace f4m_142889360 {
struct Object_142889360
{
    void* BSDistantTreeShaderProperty_GetTexture(uint32_t index) const;

    uint8_t unk00[0x78];
    void* items[1]; // 0x78
};

// Returns the item at the index.
void* Object_142889360::BSDistantTreeShaderProperty_GetTexture(uint32_t index) const
{
    return items[index];
}
}   // namespace f4m_142889360

// @f4 0x142889360
// BSShaderManager::IsSilhouetteRenderMode   bsshadermanager.h:644
namespace f4m_142889370 {
// True for the values 22 and 23.
bool BSShaderManager_IsSilhouetteRenderMode(uint32_t value)
{
    return value - 22 <= 1;
}
}   // namespace f4m_142889370

// @f4 0x142b4e320
// `dynamic initializer for 'BSDistantTreeShaderProperty::ms_RTTI''   bsdistanttreeshaderproperty.cpp:22
namespace f4m_142b4e330 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSDistantTreeShaderProperty_ms_RTTI;
extern TypeInfo BSShaderProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSDistantTreeShaderProperty type by name.  src: STRING "BSDistantTreeShaderProperty"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSDistantTreeShaderProperty_ms_RTTI, "BSDistantTreeShaderProperty", &BSShaderProperty_ms_RTTI);
}
}   // namespace f4m_142b4e330
