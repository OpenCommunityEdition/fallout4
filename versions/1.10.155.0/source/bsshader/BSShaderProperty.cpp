#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x1427bb710
// BSShaderProperty::CreateClone   bsshaderproperty.cpp:462
namespace f4m_1427bb720 {
class BSShaderProperty;

int BSShaderProperty_CreateClone(const BSShaderProperty*)
{
    return 0;
}
}   // namespace f4m_1427bb720

// @f4 0x1427bb720
// BSShaderProperty::CopyMembers   bsshaderproperty.cpp:472
namespace f4m_1427bb730 {
extern "C" void NiShadeProperty_CopyMembers(void* self, void* other);
extern "C" void BSShaderProperty_SetMaterial(void* self, void* src, bool flag);

struct Cls_1427bb730 {
    uint8_t unk00[0x18];
    uint64_t unk18;
    uint8_t unk20[8];
    uint32_t unk28;
    uint8_t unk2c[4];
    uint64_t unk30;
    uint8_t unk38[0x20];
    void* unk58;
};

struct Cls_1427bb730_dst {
    uint8_t unk00[0x28];
    uint32_t unk28;
    uint32_t unk2c;
    uint64_t unk30;
    uint8_t unk38[0x20];
    void* unk58;
};

extern "C" void BSShaderProperty_CopyMembers(Cls_1427bb730* self, Cls_1427bb730_dst* dst)
{
    NiShadeProperty_CopyMembers(self, dst);
    dst->unk30 = self->unk30;
    void* rdx = self->unk58;
    if (rdx != nullptr) {
        if (self->unk18 == 0 && *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rdx) + 0x30) == 0) {
            BSShaderProperty_SetMaterial(dst, rdx, false);
        } else {
            BSShaderProperty_SetMaterial(dst, rdx, true);
        }
    } else {
        dst->unk58 = nullptr;
    }
    uint32_t eax = self->unk28;
    dst->unk2c = 0x7fffffff;
    dst->unk28 = eax;
}
}   // namespace f4m_1427bb730

// @f4 0x1427bb7a0
// BSShaderProperty::LoadBinary   bsshaderproperty.cpp:49
namespace f4m_1427bb7b0 {
struct Object_1427bb7b0;

void BSShaderProperty_LoadBinary(Object_1427bb7b0* object, void* argument, void* member);

struct Object_1427bb7b0
{
    void BSShaderProperty_LoadBinary_2(void* argument);

    uint8_t unk00[0x58];
    void* member; // 0x58
};

// Forwards with the member.
void Object_1427bb7b0::BSShaderProperty_LoadBinary_2(void* argument)
{
    BSShaderProperty_LoadBinary(this, argument, member);
}
}   // namespace f4m_1427bb7b0

// @f4 0x1427bb7b0
// BSShaderProperty::LinkObject   bsshaderproperty.cpp:118
namespace f4m_1427bb7c0 {
void NiShadeProperty_LinkObject();

void BSShaderProperty_LinkObject(void)
{
    NiShadeProperty_LinkObject();
    return;
}
}   // namespace f4m_1427bb7c0

// @f4 0x1427bb7c0
// BSShaderProperty::RegisterStreamables   bsshaderproperty.cpp:123
namespace f4m_1427bb7d0 {
void NiShadeProperty_RegisterStreamables();

void BSShaderProperty_RegisterStreamables(void)
{
    NiShadeProperty_RegisterStreamables();
    return;
}
}   // namespace f4m_1427bb7d0

// @f4 0x1427bb7d0
// BSShaderProperty::SaveBinary   bsshaderproperty.cpp:128
namespace f4m_1427bb7e0 {
// Writes a shader property: the shade property's data, its flags, then its material's first texture coordinate
// offset and scale.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject;

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual size_t DoRead(void* buffer, size_t bytes);           // src: CommonLibF4 NiBinaryStream.h, slot 05
    virtual size_t DoWrite(const void* buffer, size_t bytes);    // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Reads the bytes and advances the stream's position by what was read.
    void Read(void* buffer, size_t bytes) { absoluteCurrentPos += DoRead(buffer, bytes); }

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x390];
    NiBinaryStream* istr;        // src: CommonLibF4 NiStream.h
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// Layout after CommonLibF4 NiPoint2.h.
class NiPoint2
{
public:
    void NiPoint2_SaveBinary(NiStream& stream);   // writes the point

    float x;
    float y;
};

// src: RTTI (BSShaderMaterial); the texture coordinate offsets and scales as F4SE NiMaterials.h names them.
class BSShaderMaterial
{
public:
    virtual ~BSShaderMaterial();

    unsigned char unknown008[0x4];
    NiPoint2 textCoordOffset[2];
    NiPoint2 textCoordScale[2];
};

// src: RTTI (NiShadeProperty)
class NiShadeProperty
{
public:
    virtual ~NiShadeProperty();
    void NiShadeProperty_SaveBinary(NiStream& stream);   // NiShadeProperty::SaveBinary, the base class's own

    unsigned char unknown008[0x28];
};

// src: RTTI (BSShaderProperty); flags and shaderMaterial as F4SE NiProperties.h names them.
class BSShaderProperty : public NiShadeProperty
{
public:
    void BSShaderProperty_SaveBinary(NiStream& stream);

    uint64_t flags;
    unsigned char unknown038[0x20];
    BSShaderMaterial* shaderMaterial;
};

void BSShaderProperty::BSShaderProperty_SaveBinary(NiStream& stream)
{
    NiShadeProperty::NiShadeProperty_SaveBinary(stream);
    stream.ostr->Write(&flags, sizeof(flags));
    shaderMaterial->textCoordOffset[0].NiPoint2_SaveBinary(stream);
    shaderMaterial->textCoordScale[0].NiPoint2_SaveBinary(stream);
}
}   // namespace f4m_1427bb7e0

// @f4 0x1427bb840
// BSShaderProperty::IsEqual   bsshaderproperty.cpp:137
namespace f4m_1427bb850 {
class BSShaderProperty;

bool BSShaderProperty_IsEqual(const BSShaderProperty*)
{
    return false;
}
}   // namespace f4m_1427bb850

// @f4 0x1427bb850
// BSShaderProperty::LoadBinary   bsshaderproperty.cpp:54
namespace f4m_1427bb860 {
class NiStream;

// Binary input stream; slot 5 reads raw bytes and returns how many were read.
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual size_t ReadBytes(void* buffer, size_t bytes);

    size_t position;  // +0x08

    void BinaryRead(void* buffer, size_t bytes) { position += ReadBytes(buffer, bytes); }
};

// Object stream: file version at +8, input stream at +0x398.
class NiStream {
public:
    void* unk00;
    uint32_t version;  // +0x08

    NiBinaryStream* GetInput() const { return *reinterpret_cast<NiBinaryStream* const*>(reinterpret_cast<const uint8_t*>(this) + 0x398); }
};

struct NiPoint2 {
    float x;
    float y;
    void NiPoint2_LoadBinary(NiStream& stream);  // LoadBinary
};

// Data block loaded with the shader: two points, each followed by a copy.
struct ShaderTextureData {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    NiPoint2 first;        // +0x0C
    NiPoint2 firstCopy;   // +0x14
    NiPoint2 second;         // +0x1C
    NiPoint2 secondCopy;    // +0x24
};

class ShaderProperty {
public:
    void NiShadeProperty_LoadBinary(NiStream& stream, ShaderTextureData* data);
    void BSShaderProperty_LoadBinary(NiStream& stream, ShaderTextureData* data);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint32_t unk28;
    uint32_t unk2C;  // +0x2C
    uint64_t flags;  // +0x30
};

// Loads the shader flags (clearing two retired bits from old files) and the two points of the data block.
void ShaderProperty::BSShaderProperty_LoadBinary(NiStream& stream, ShaderTextureData* data) {
    NiShadeProperty_LoadBinary(stream, data);
    stream.GetInput()->BinaryRead(&flags, sizeof(flags));
    if (stream.version < 0x6d) {
        if (flags & (1ull << 25))
            unk2C = 0x7fffffff;
        flags &= ~(1ull << 25);
        if (flags & (1ull << 47))
            unk2C = 0x7fffffff;
        flags &= ~(1ull << 47);
    }
    data->first.NiPoint2_LoadBinary(stream);
    data->second.NiPoint2_LoadBinary(stream);
    data->firstCopy = data->first;
    data->secondCopy = data->second;
}
}   // namespace f4m_1427bb860

// @f4 0x1427bb930
// BSShaderProperty::PostLinkObject   bsshaderproperty.cpp:143
namespace f4m_1427bb940 {
void NiObjectNET_PostLinkObject();

void BSShaderProperty_PostLinkObject(void)
{
    NiObjectNET_PostLinkObject();
    return;
}
}   // namespace f4m_1427bb940

// @f4 0x1427bb9c0
// BSShaderProperty::~BSShaderProperty   bsshaderproperty.cpp:169
namespace f4m_1427bb9d0 {
extern "C" void BSShaderProperty_ClearRenderPasses(void* self);
extern "C" void BSMaterialManager_UnregisterMaterial(void* a, void* b);
extern "C" void BSEffectShaderData_scalar_deleting_destructor(void* self, int flag);
extern "C" void BSShaderProperty_RenderPassArray_Clear(void* self);
extern "C" void NiObjectNET_dtor(void* self);
extern "C" void* DAT_1459d96a0;
extern "C" void* DAT_143083808;

struct RefCounted_1427bb9d0 {
    volatile long refCount;
};

struct Cls_1427bb9d0 {
    void* vtable;
    uint8_t unk08[0x30];
    uint8_t unk38[8];
    uint8_t unk40[0x10];
    RefCounted_1427bb9d0* unk50;
    void* unk58;
};

extern "C" void BSShaderProperty_dtor(Cls_1427bb9d0* self)
{
    self->vtable = &DAT_143083808;
    BSShaderProperty_ClearRenderPasses(self);
    void* p58 = self->unk58;
    self->unk58 = nullptr;
    if (p58 != nullptr) {
        BSMaterialManager_UnregisterMaterial(DAT_1459d96a0, p58);
    }
    RefCounted_1427bb9d0* p50 = self->unk50;
    if (p50 != nullptr) {
        if (_InterlockedDecrement(&p50->refCount) == 0) {
            RefCounted_1427bb9d0* q = self->unk50;
            if (q != nullptr) {
                BSEffectShaderData_scalar_deleting_destructor(q, 1);
            }
        }
    }
    BSShaderProperty_RenderPassArray_Clear(&self->unk40);
    BSShaderProperty_RenderPassArray_Clear(&self->unk38);
    NiObjectNET_dtor(self);
}
}   // namespace f4m_1427bb9d0

// @f4 0x1427bba40
// BSShaderProperty::SetupGeometry   bsshaderproperty.cpp:837
namespace f4m_1427bba50 {
class BSShaderProperty;

bool BSShaderProperty_SetupGeometry(const BSShaderProperty*)
{
    return true;
}
}   // namespace f4m_1427bba50

// @f4 0x1427bba50
// BSShaderProperty::RenderPassArray::Clear   bsshaderproperty.cpp:922
namespace f4m_1427bba60 {
struct Node_1427bba60;
void BSRenderPass_dtor(Node_1427bba60* node);
void BSRenderPass_op_delete(Node_1427bba60* node, size_t size);

struct Node_1427bba60
{
    char pad[0x38];
    Node_1427bba60* next;   // 0x38
    char pad2[0x58 - 0x40];
};

struct List_1427bba60
{
    Node_1427bba60* head;
    void BSShaderProperty_RenderPassArray_Clear();
};

void List_1427bba60::BSShaderProperty_RenderPassArray_Clear()
{
    Node_1427bba60* node = head;
    while (node)
    {
        Node_1427bba60* next = node->next;
        BSRenderPass_dtor(node);
        BSRenderPass_op_delete(node, sizeof(Node_1427bba60));
        node = next;
    }
    head = 0;
}
}   // namespace f4m_1427bba60

// @f4 0x1427bbac0
// BSShaderProperty::RenderPassArray::ClearAfter   bsshaderproperty.cpp:937
namespace f4m_1427bbad0 {
struct BSRenderPass;

extern "C" void BSRenderPass_dtor(BSRenderPass* pass);
extern "C" void BSRenderPass_SetNext(BSRenderPass* pass, BSRenderPass* next);
extern "C" void BSRenderPass_op_delete(BSRenderPass* pass, size_t size);
extern "C" void BSShaderProperty_RenderPassArray_Clear(void* owner);

// One node of the render-pass chain.  src: reasoned name
struct BSRenderPass
{
    uint8_t m_auGap00[0x38];
    BSRenderPass* m_pNext;  // 0x38
};

// src: reasoned name — releases the passes that follow the given one, or the
// whole chain when no pass is given.
void BSShaderProperty_RenderPassArray_ClearAfter(void* owner, BSRenderPass* pass)
{
    if (pass != NULL)
    {
        BSRenderPass* next = pass->m_pNext;
        BSRenderPass_SetNext(pass, NULL);

        while (next != NULL)
        {
            BSRenderPass* following = next->m_pNext;
            BSRenderPass_dtor(next);
            BSRenderPass_op_delete(next, 0x58);
            next = following;
        }
    }
    else
    {
        BSShaderProperty_RenderPassArray_Clear(owner);
    }
}
}   // namespace f4m_1427bbad0

// @f4 0x1427bbb30
// BSShaderProperty::RenderPassArray::AddHead   bsshaderproperty.cpp:638
namespace f4m_1427bbb40 {
struct List_1427bbb40 {
    void* head;
};
void BSRenderPass_SetNext(void* node, void* head);

// Links the node in front of the head and makes it the head.
void BSShaderProperty_RenderPassArray_AddHead(List_1427bbb40* list, void* node)
{
    BSRenderPass_SetNext(node, list->head);
    list->head = node;
}
}   // namespace f4m_1427bbb40

// @f4 0x1427bbc70
// BSShaderProperty::RenderPassArray::Replace   bsshaderproperty.cpp:695
namespace f4m_1427bbc80 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class BSRenderPass;
class BSShader;
class BSGeometry;
class BSLight;

class BSShaderProperty
{
public:
    class RenderPassArray
    {
    public:
        BSRenderPass* Add(BSShader* shader, BSShaderProperty* property, BSGeometry* geometry, unsigned int flags, unsigned char alpha, BSLight* light1, BSLight* light2, BSLight* light3, BSLight* light4);
    };
};

struct RenderPassData
{
    uint8_t unknown000[8];
    BSShader* shader;
    BSShaderProperty* property;
    BSGeometry* geometry;
    uint8_t unknown020[0x28];
    unsigned int flags;
    unsigned int unknown04c;
};

BSRenderPass* BSShaderProperty_RenderPassArray_Replace(BSShaderProperty::RenderPassArray* array, BSRenderPass* pass, BSShader* shader, BSShaderProperty* property, BSGeometry* geometry, unsigned int flags)
{
    BSRenderPass* result;
    if (pass == NULL)
        result = array->Add(shader, property, geometry, flags, 0, NULL, NULL, NULL, NULL);
    else
    {
        RenderPassData* data = (RenderPassData*)pass;
        data->shader = shader;
        data->property = property;
        data->geometry = geometry;
        data->flags = flags;
        data->unknown04c = 0x30000;
        result = pass;
    }
    return result;
}
}   // namespace f4m_1427bbc80

// @f4 0x1427bbcf0
// BSShaderProperty::RenderPassArray::MoveHeadToOtherArray   bsshaderproperty.cpp:723
namespace f4m_1427bbd00 {
struct Node_1427bbd00 {
    char pad00[0x38];
    Node_1427bbd00* next;  // 38
};
void BSRenderPass_SetNext(void* node, void* head);

// Takes the first free node, links it in front of the list in the slot (BSRenderPass_SetNext) and makes it the slot's head.
Node_1427bbd00* BSShaderProperty_RenderPassArray_MoveHeadToOtherArray(Node_1427bbd00** head, void** slot)
{
    Node_1427bbd00* node = *head;
    *head = node->next;
    BSRenderPass_SetNext(node, *slot);
    *slot = node;
    return node;
}
}   // namespace f4m_1427bbd00

// @f4 0x1427bbd60
// BSShaderProperty::GetRenderPasses_ShadowMapOrMask   bsshaderproperty.cpp:422
namespace f4m_1427bbd70 {
class BSShaderProperty;

int BSShaderProperty_GetRenderPasses_ShadowMapOrMask(const BSShaderProperty*)
{
    return 0;
}
}   // namespace f4m_1427bbd70

// @f4 0x1427bbd70
// BSShaderProperty::GetRenderPasses_LocalMap   bsshaderproperty.cpp:427
namespace f4m_1427bbd80 {
class BSShaderProperty;

int BSShaderProperty_GetRenderPasses_LocalMap(const BSShaderProperty*)
{
    return 0;
}
}   // namespace f4m_1427bbd80

// @f4 0x1427bc2b0
// BSShaderProperty::GetSilhouetteRenderPass   bsshaderproperty.cpp:388
namespace f4m_1427bc2c0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = saved; }

	int32_t saved;
};

extern uint64_t BSUtilityShader_pInstance;  // current frame stamp

struct CachedRecord
{
	uint64_t unk00;   // 00
	uint64_t stamp;   // 08
	void*    owner;   // 10
	void*    arg;     // 18
	uint8_t  unk20[0x28];
	uint32_t flags;   // 48
};

struct CachedRecordPtr
{
	void BSShaderProperty_RenderPassArray_Add(void* a1, void* a2, void* a3, uint32_t a4, bool a5, void* a6, void* a7, void* a8, void* a9);  // create

	CachedRecord* record;
};

// src: reasoned - the cached record, created on demand and refreshed once per frame stamp while flags are set.
class RecordSource
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1A();
	virtual void Unk1B();
	virtual void Unk1C();
	virtual void Unk1D();
	virtual void Unk1E();
	virtual void Unk1F();
	virtual void Unk20();
	virtual void Unk21();
	virtual void Unk22();
	virtual void Unk23();
	virtual void Unk24();
	virtual void Unk25();
	virtual void Unk26();
	virtual void Unk27();
	virtual void Unk28();
	virtual void Unk29();
	virtual void Unk2A();
	virtual void Unk2B();
	virtual void Unk2C();
	virtual void Unk2D();
	virtual void Unk2E();
	virtual void Unk2F();
	virtual void Unk30();
	virtual void Unk31();
	virtual void Unk32();
	virtual void Unk33();
	virtual void Unk34();
	virtual void Unk35();
	virtual void Unk36();
	virtual void Unk37();
	virtual void Unk38();
	virtual void Unk39();
	virtual void Unk3A();
	virtual void Unk3B();
	virtual void Unk3C();
	virtual uint32_t GetRecordFlags();  // 1E8

	CachedRecordPtr* BSShaderProperty_GetSilhouetteRenderPass(void* a_arg);

	uint8_t         unk08[0x38];
	CachedRecordPtr cached;  // 40
};

CachedRecordPtr* RecordSource::BSShaderProperty_GetSilhouetteRenderPass(void* a_arg)
{
	AllocContext context(28);
	uint32_t flags = GetRecordFlags();
	if (flags) {
		if (!cached.record)
			cached.BSShaderProperty_RenderPassArray_Add(0, 0, 0, 0, false, 0, 0, 0, 0);
		CachedRecord* record = cached.record;
		if (record->stamp != BSUtilityShader_pInstance) {
			record->stamp = BSUtilityShader_pInstance;
			record->owner = this;
			record->flags = flags | 0x80000;
			record->arg = a_arg;
		}
	}
	context.Restore();
	return &cached;
}
}   // namespace f4m_1427bc2c0

// @f4 0x1427bc390
// BSShaderProperty::CanMerge   bsshaderproperty.cpp:843
namespace f4m_1427bc3a0 {
struct Object_1427bc3a0 {
    char pad00[0x10];
    uint64_t b;  // 10
    char pad18[0x18];
    uint64_t a;  // 30
    char pad38[0x20];
    void* c;     // 58
};
bool BSShaderMaterial_IsCopy(void* a, void* b);

// True when both objects agree on +0x30 and +0x10 and BSShaderMaterial_IsCopy accepts their +0x58 members.
bool BSShaderProperty_CanMerge(const Object_1427bc3a0* first, const Object_1427bc3a0* second)
{
    if (first->a == second->a && first->b == second->b && BSShaderMaterial_IsCopy(first->c, second->c)) {
        return true;
    }
    return false;
}
}   // namespace f4m_1427bc3a0

// @f4 0x1427bc3d0
// BSShaderProperty::SetFlag   bsshaderproperty.cpp:899
namespace f4m_1427bc3e0 {
// A shader property: the render pass state at 0x2c, its 64 flags at 0x30.  src: modding community (F4SE BSShaderProperty)
class BSShaderProperty {
public:
    void SetFlag(uint32_t flag, bool enable);

    char unk00[0x2c];
    int32_t lastRenderPassState;
    uint64_t flags;
};

// Sets or clears one flag; a change makes the render passes be rebuilt.  src: modding community (F4SE 0.6.23)
void BSShaderProperty::SetFlag(uint32_t flag, bool enable)
{
    uint64_t bit = 1ULL << flag;
    if (enable) {
        if (!(flags & bit)) {
            lastRenderPassState = 0x7FFFFFFF;
        }
        flags |= bit;
    } else {
        if (flags & bit) {
            lastRenderPassState = 0x7FFFFFFF;
        }
        flags &= ~bit;
    }
}
}   // namespace f4m_1427bc3e0

// @f4 0x1427bc460
// BSShaderProperty::GetRootName   bsshaderproperty.cpp:1153
namespace f4m_1427bc470 {
extern int DAT_1467218a8;
extern unsigned char sNullRootName_f[];
void BSFixedString_ctor(void*);
void atexit_f(void (*)());
void GetRootName_2_destroy_sNullRootName();

void* BSShaderProperty_GetRootName()
{
    if ((DAT_1467218a8 & 1) == 0)
    {
        DAT_1467218a8 = DAT_1467218a8 | 1;
        BSFixedString_ctor(sNullRootName_f);
        atexit_f(GetRootName_2_destroy_sNullRootName);
    }
    return sNullRootName_f;
}
}   // namespace f4m_1427bc470

// @f4 0x1427bc4b0
// BSShaderProperty::ClearRenderPasses   bsshaderproperty.cpp:450
namespace f4m_1427bc4c0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSNonReentrantSpinLock {
    volatile long uiLock;

    void Lock() {
        uint32_t spinCount = 0;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
            if (spinCount < 10000) {
                ++spinCount;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }
};

class BSShaderProperty {
public:
    struct RenderPassArray {
        void* pHead;
        void Clear();
    };

    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void OnClearRenderPasses();

    void ClearRenderPasses();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    float fAlpha;
    int32_t iLastRenderPassState;
    uint64_t ulFlags;
    RenderPassArray kRenderPassList;
    RenderPassArray kDebugRenderPassList;
    void* pFadeNode;
    void* pEffectData;
    void* pMaterial;
    uint32_t uiLastAccumTime;
    float fLODFade;
    BSNonReentrantSpinLock ClearRenderPassesLock;
};

// src: PC_PDB_2019 0x1427bc4c0
void BSShaderProperty::ClearRenderPasses() {
    BSNonReentrantSpinLock* pLock = &ClearRenderPassesLock;
    pLock->Lock();
    OnClearRenderPasses();
    kRenderPassList.Clear();
    iLastRenderPassState = 0x7FFFFFFF;
    if (pLock) {
        pLock->Unlock();
    }
}
}   // namespace f4m_1427bc4c0

// @f4 0x1427bc550
// BSShaderProperty::SetMaterial   bsshaderproperty.cpp:855
namespace f4m_1427bc560 {
class BSShaderProperty;
class BSShaderMaterial;
class BSMaterialManager;

// src: PDB 1.10.155 (BSShaderProperty virtual table; slots counted from offset 0)
struct BSShaderPropertyVtbl
{
	void* slots[52];
	BSFixedString* (*GetRootName)(BSShaderProperty*); // 0x1a0
};

// src: PDB 1.10.155 (BSShaderProperty : NiShadeProperty); only the members this function touches.
class BSShaderProperty
{
public:
	BSShaderPropertyVtbl* vtable;   // 0x0
	char pad_0008[0x10];            // 0x8: NiObjectNET reference count and name
	void* m_spControllers;          // 0x18: m_spControllers.m_pObject
	char pad_0020[0x10];            // 0x20
	unsigned __int64 ulFlags;       // 0x30
	char pad_0038[0x20];            // 0x38: render pass arrays, fade node, effect data
	BSShaderMaterial* pMaterial;    // 0x58
};

// src: PDB 1.10.155 (BSShaderMaterial virtual table)
struct BSShaderMaterialVtbl
{
	void* slots[7];
	void (*ReceiveValuesFromRootMaterial)(BSShaderMaterial*, BSShaderProperty*); // 0x38
};

// src: PDB 1.10.155
class BSShaderMaterial
{
public:
	BSShaderMaterialVtbl* vtable; // 0x0
};

// src: PDB 1.10.155 (material bookkeeping singleton instance)
extern BSMaterialManager* DAT_1459d96a0;

extern unsigned int BSFixedString_QLength(BSFixedString* apName);
extern BSShaderMaterial* BSMaterialManager_RegisterMaterial(BSMaterialManager* apManager, BSShaderMaterial* apMaterial, bool abUnique, bool abFlagged);
extern void BSMaterialManager_UnregisterMaterial(BSMaterialManager* apManager, BSShaderMaterial* apMaterial);

// BSShaderProperty::SetMaterial  // src: PDB 1.10.155
void BSShaderProperty_SetMaterial(BSShaderProperty* apThis, BSShaderMaterial* apMaterial, bool abUnique)
{
	BSShaderMaterial* pOldMaterial = apThis->pMaterial;
	BSShaderMaterial* pNewMaterial;

	if (apMaterial != nullptr)
	{
		BSFixedString* pRootName = apThis->vtable->GetRootName(apThis);
		if (BSFixedString_QLength(pRootName) != 0)
			apMaterial->vtable->ReceiveValuesFromRootMaterial(apMaterial, apThis);

		pNewMaterial = BSMaterialManager_RegisterMaterial(DAT_1459d96a0, apMaterial,
			abUnique || apThis->m_spControllers != nullptr,
			(apThis->ulFlags & 0x4000000000ULL) > 0);
	}
	else
	{
		pNewMaterial = nullptr;
	}

	apThis->pMaterial = pNewMaterial;

	if (pOldMaterial != nullptr)
		BSMaterialManager_UnregisterMaterial(DAT_1459d96a0, pOldMaterial);
}
}   // namespace f4m_1427bc560

// @f4 0x1427bc610
// BSShaderProperty::SetPreRegisteredMaterial   bsshaderproperty.cpp:883
namespace f4m_1427bc620 {
extern "C" void BSMaterialManager_UnregisterMaterial(void* self, void* ptr);
extern "C" void* DAT_1459d96a0;

struct RefCounted_1427bc620 {
    uint64_t unk00;
    volatile long refCount;
};

struct Target_1427bc620 {
    uint64_t unk00[11];
    void* unk58;
};

extern "C" void BSShaderProperty_SetPreRegisteredMaterial(Target_1427bc620* self, RefCounted_1427bc620* ptr)
{
    void* old = self->unk58;
    _InterlockedIncrement(&ptr->refCount);
    if (old != nullptr) {
        BSMaterialManager_UnregisterMaterial(DAT_1459d96a0, old);
    }
    self->unk58 = ptr;
}
}   // namespace f4m_1427bc620

// @f4 0x1427bc660
// BSShaderProperty::ToggleMotionBlurRecurse   bsshaderproperty.cpp:487
namespace f4m_1427bc670 {
typedef __int64 (*Callback)(void);
typedef __int64 (*Callback2)(__int64);
void BSShaderProperty_ToggleMotionBlurRecurse(__int64);

void BSShaderProperty_ToggleMotionBlurRecurse(__int64 obj)
{
    __int64 ptr;
    __int64 ptr2;
    unsigned int value;
    __int64 cursor;
    __int64 count;
    __int64 value2;
    if (obj != 0) {
        if (((Callback)*(__int64*)((char*)*(__int64*)obj + 0x40))() == 0) {
            ptr = ((Callback2)*(__int64*)((char*)*(__int64*)obj + 0x20))(obj);
            ptr2 = ptr;
            if (ptr != 0) {
                value = *(unsigned short*)((char*)ptr + 0x132);
                if (value != 0) {
                    cursor = 0;
                    count = value;
                    do {
                        value2 = *(__int64*)((char*)cursor + *(__int64*)((char*)ptr2 + 0x128));
                        if (value2 != 0) {
                            BSShaderProperty_ToggleMotionBlurRecurse(value2);
                        }
                        cursor += 8;
                        --count;
                    } while (count != 0);
                }
            }
        }
    }
}
}   // namespace f4m_1427bc670

// @f4 0x1427bc6f0
// BSShaderProperty::SetMotionBlurRecurse   bsshaderproperty.cpp:530
namespace f4m_1427bc700 {
class NiNode;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void* IsGeometry();
};

class NiNode
{
public:
    char pad[0x128];
    NiAVObject** m_kChildren;       // 0x128
    uint16_t m_usArrayCount;        // 0x130 (size)
    uint16_t m_usSize;              // 0x132
};

class BSShaderProperty
{
public:
    static void SetMotionBlurRecurse(NiAVObject* apObject, bool abMotionBlur);
};

// src: PC_PDB_2019 0x1427bc700
void BSShaderProperty::SetMotionBlurRecurse(NiAVObject* apObject, bool abMotionBlur)
{
    if (apObject)
    {
        if (!apObject->IsGeometry())
        {
            NiNode* node = apObject->IsNode();
            if (node)
            {
                unsigned int n = node->m_usSize;
                for (unsigned int i = 0; i < n; ++i)
                {
                    NiAVObject* child = node->m_kChildren[i];
                    if (child)
                        SetMotionBlurRecurse(child, abMotionBlur);
                }
            }
        }
    }
}
}   // namespace f4m_1427bc700

// @f4 0x1427bc780
// BSShaderProperty::SetFlagRecurse   bsshaderproperty.cpp:575
namespace f4m_1427bc790 {
struct NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiAlphaProperty;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiAVObject;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
    virtual NiSwitchNode* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
    virtual BSMultiBoundNode* AsMultiBoundNode();
    virtual BSGeometry* AsGeometry();
};

template <class T> class NiPointer {
public:
    T* get() const { return m_pObject; }

private:
    T* m_pObject;
};

class NiObjectNET : public NiObject {
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

struct NiPoint4 { float x, y, z, w; };
struct NiMatrix3 { NiPoint4 rows[3]; };
struct NiTransform { NiMatrix3 rotation; NiPoint3 translation; float scale; };
struct NiBound { NiPoint3 center; float radius; };

class NiAVObject : public NiObjectNET {
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

template <class T> class NiTNewInterface;

template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray();
    unsigned int GetSize() const { return m_usSize; }
    const T& operator[](unsigned int index) const { return m_pBase[index]; }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {};

class NiNode : public NiAVObject {
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int index) const { return m_kChildren[index].get(); }

private:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
};

class NiShadeProperty : public NiObjectNET {};

class BSShaderProperty : public NiShadeProperty {
public:
    enum EShaderPropertyFlag { kFlagCount = 64 };

    static bool SetFlagRecurse(NiAVObject* object, EShaderPropertyFlag flag, bool enable,
                               bool lightingShaderOnly, EShaderPropertyFlag dontSetFlag);
    void SetFlag(unsigned int flag, bool enable);

private:
    uint64_t GetFlags() const { return ulFlags; }

    float fAlpha;
    int iLastRenderPassState;
    uint64_t ulFlags;
};

class BSGeometry : public NiAVObject {
public:
    BSShaderProperty* GetShaderProperty() const { return shaderProperty.get(); }

private:
    NiBound modelBound;
    NiPointer<NiAlphaProperty> alphaProperty;
    NiPointer<BSShaderProperty> shaderProperty;
};

extern "C" const NiRTTI BSLightingShaderProperty_ms_RTTI;  // BSLightingShaderProperty::ms_RTTI

// src: PC_PDB_2019 0x1427bc790
bool BSShaderProperty::SetFlagRecurse(NiAVObject* object, EShaderPropertyFlag flag, bool enable,
                                      bool lightingShaderOnly, EShaderPropertyFlag dontSetFlag)
{
    bool found = false;
    if (object) {
        if (object->AsGeometry()) {
            if (BSShaderProperty* property = static_cast<BSGeometry*>(object)->GetShaderProperty()) {
                if (!lightingShaderOnly || property->GetRTTI() == &BSLightingShaderProperty_ms_RTTI) {
                    if (dontSetFlag == kFlagCount || (property->GetFlags() & (1ULL << dontSetFlag)) <= 0)
                        property->SetFlag(flag, enable);
                    found = true;
                }
            }
        } else if (NiNode* node = object->AsNode()) {
            const unsigned int childCount = node->GetArrayCount();
            for (unsigned int index = 0; index < childCount; ++index) {
                if (NiAVObject* child = node->GetAt(index))
                    found |= SetFlagRecurse(child, flag, enable, lightingShaderOnly, dontSetFlag);
            }
        }
    }
    return found;
}
}   // namespace f4m_1427bc790

// @f4 0x1427bc930
// BSShaderProperty::ProcessFadingLODFeature   bsshaderproperty.cpp:775
namespace f4m_1427bc940 {
// src: PC_PDB_2019 (class name and member)
class BSShaderProperty {
protected:
    static bool ProcessFadingLODFeature(float afCurrentLod, float afPreviousLOD, float afFadeStart, float afFadeEnd, float& afFadeAmount,
                                        int& aiLastRenderPassState);
};

template <class T>
inline T Max(T a, T b)
{
    return a > b ? a : b;
}

template <class T>
inline T Min(T a, T b)
{
    return a >= b ? b : a;
}

// src: PC_PDB_2019 0x1427bc940
bool BSShaderProperty::ProcessFadingLODFeature(float afCurrentLod, float afPreviousLOD, float afFadeStart, float afFadeEnd, float& afFadeAmount,
                                               int& aiLastRenderPassState)
{
    bool bVisible = true;
    if (afCurrentLod > afFadeEnd) {
        if (!(afPreviousLOD > afFadeEnd)) {
            aiLastRenderPassState = 0x7fffffff;
        }
        bVisible = false;
    } else if (afCurrentLod > afFadeStart) {
        afFadeAmount = Min(Max((afCurrentLod - afFadeEnd) / (afFadeStart - afFadeEnd), 0.0f), 1.0f);
        if (afPreviousLOD > afFadeEnd) {
            aiLastRenderPassState = 0x7fffffff;
        }
    } else {
        afFadeAmount = 1.0f;
    }
    return bVisible;
}
}   // namespace f4m_1427bc940

// @f4 0x1427bc9b0
// BSShaderProperty::ProcessLODFeature   bsshaderproperty.cpp:810
namespace f4m_1427bc9c0 {
class BSShaderProperty {
public:
    static bool ProcessLODFeature(float afCurrentLod, float afPreviousLOD, float afEnd, int& aiLastRenderPassState);
};

// src: PC_PDB_2019 0x1427bc9c0
bool BSShaderProperty::ProcessLODFeature(float afCurrentLod, float afPreviousLOD, float afEnd, int& aiLastRenderPassState)
{
    bool result;
    if (afEnd >= afPreviousLOD && !(afEnd > afCurrentLod)) {
        aiLastRenderPassState = 0x7fffffff;
        result = false;
    } else if (afCurrentLod > afEnd) {
        result = false;
    } else {
        result = true;
        if (afEnd >= afCurrentLod && !(afEnd > afPreviousLOD))
            aiLastRenderPassState = 0x7fffffff;
    }
    return result;
}
}   // namespace f4m_1427bc9c0

// @f4 0x1427bc9f0
// BSShaderProperty::DoClearRenderPasses   bsshaderproperty.cpp:446
namespace f4m_1427bca00 {
class BSShaderProperty;

void BSShaderProperty_DoClearRenderPasses(BSShaderProperty*)
{
}
}   // namespace f4m_1427bca00

// @f4 0x1427bca00
// <lambda_dd3b4e01aec8ef07139bfac4fa57068d>::<lambda_dd3b4e01aec8ef07139bfac4fa57068d>   bsqueuedresourcecollection.h:216
namespace f4m_1427bca10 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_dd3b4e01_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1427bca10

// @f4 0x1427bca10
// <lambda_dd3b4e01aec8ef07139bfac4fa57068d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1427bca20 {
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
bool lambda_dd3b4e01_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1427bca20

// @f4 0x1427bcaa0
// <lambda_c204591f975f0afcf3f37cecb4720e0f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1427bcab0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c204591f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1427bcab0

// @f4 0x1427bcac0
// <lambda_c204591f975f0afcf3f37cecb4720e0f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1427bcad0 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_c204591f(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_1427bcad0

// @f4 0x1427bcb10
// BSRenderPass::`scalar deleting destructor'
namespace f4m_1427bcb20 {
void BSRenderPass_dtor(void*, int);
void BSRenderPass_op_delete(void*, int);

void* BSRenderPass_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSRenderPass_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        BSRenderPass_op_delete(apArg1, 0x58);
    }
    return apArg1;
}
}   // namespace f4m_1427bcb20

// @f4 0x1427bcb50
// BSShaderProperty::`scalar deleting destructor'
namespace f4m_1427bcb60 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Shader property of a geometry (RTTI); its destructor body is BSShaderProperty_dtor.
class BSShaderProperty
{
public:
    BSShaderProperty* BSShaderProperty_scalar_deleting_destructor(uint32_t flags);
};

void BSShaderProperty_dtor(BSShaderProperty* property);

// Deleting destructor: runs the destructor, then frees the object when asked to.
BSShaderProperty* BSShaderProperty::BSShaderProperty_scalar_deleting_destructor(uint32_t flags)
{
    BSShaderProperty_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1427bcb60

// @f4 0x1427bcbb0
// BSShaderProperty::AcceptsEffectData   bsshaderproperty.h:544
namespace f4m_1427bcbc0 {
class BSShaderProperty;

bool BSShaderProperty_AcceptsEffectData(const BSShaderProperty*)
{
    return false;
}
}   // namespace f4m_1427bcbc0

// @f4 0x1427bcbc0
// BSShaderProperty::ClarifyShader   bsshaderproperty.h:535
namespace f4m_1427bcbd0 {
class BSShaderProperty;

int BSShaderProperty_ClarifyShader(const BSShaderProperty*)
{
    return 0;
}
}   // namespace f4m_1427bcbd0

// @f4 0x1427bcbd0
// BSShaderProperty::ClearUnusedMaterialValues   bsshaderproperty.h:491
namespace f4m_1427bcbe0 {
class BSShaderProperty;

void BSShaderProperty_ClearUnusedMaterialValues(BSShaderProperty*)
{
}
}   // namespace f4m_1427bcbe0

// @f4 0x1427bcbe0
// BSShaderProperty::CreateVatsMaskRenderPass   bsshaderproperty.h:237
namespace f4m_1427bcbf0 {
class BSShaderProperty;

int BSShaderProperty_CreateVatsMaskRenderPass(const BSShaderProperty*)
{
    return 0;
}
}   // namespace f4m_1427bcbf0

// @f4 0x1427bcbf0
// BSShaderProperty::DetermineUtilityShaderDecl   bsshaderproperty.h:576
namespace f4m_1427bcc00 {
class BSShaderProperty;

int BSShaderProperty_DetermineUtilityShaderDecl(const BSShaderProperty*)
{
    return 0;
}
}   // namespace f4m_1427bcc00

// @f4 0x1427bcc00
// BSShaderProperty::ForEachTexture   bsshaderproperty.h:419
namespace f4m_1427bcc10 {
class BSShaderProperty;

unsigned int BSShaderProperty_ForEachTexture(const BSShaderProperty*)
{
    return 1u;
}
}   // namespace f4m_1427bcc10

// @f4 0x1427bcc10
// BSShaderProperty::GetBaseTexture   bsshaderproperty.h:536
namespace f4m_1427bcc20 {
class BSShaderProperty;

int BSShaderProperty_GetBaseTexture(const BSShaderProperty*)
{
    return 0;
}
}   // namespace f4m_1427bcc20

// @f4 0x1427bcc20
// BSShaderProperty::GetMaterialType   bsshaderproperty.h:603
namespace f4m_1427bcc30 {
class BSShaderProperty;

int BSShaderProperty_GetMaterialType(const BSShaderProperty*)
{
    return 0;
}
}   // namespace f4m_1427bcc30

// @f4 0x1427bcc30
// BSShaderProperty::GetNumberofPasses   bsshaderproperty.h:241
namespace f4m_1427bcc40 {
class BSShaderProperty;

unsigned int BSShaderProperty_GetNumberofPasses(const BSShaderProperty*)
{
    return 1u;
}
}   // namespace f4m_1427bcc40

// @f4 0x1427bcc40
// BSShaderProperty::GetRTTI   bsshaderproperty.h:75
namespace f4m_1427bcc50 {
struct NiRTTI;
extern const NiRTTI BSShaderProperty_ms_RTTI;

class BSShaderProperty {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSShaderProperty::GetRTTI() const
{
    return &BSShaderProperty_ms_RTTI;
}
}   // namespace f4m_1427bcc50

// @f4 0x1427bcc50
// BSShaderProperty::GetRenderDepthPass   bsshaderproperty.h:243
namespace f4m_1427bcc60 {
class BSShaderProperty;

int BSShaderProperty_GetRenderDepthPass(const BSShaderProperty*)
{
    return 0;
}
}   // namespace f4m_1427bcc60

// @f4 0x1427bcc60
// BSShaderProperty::GetWaterFogPassList   bsshaderproperty.h:542
namespace f4m_1427bcc70 {
class BSShaderProperty;

int BSShaderProperty_GetWaterFogPassList(const BSShaderProperty*)
{
    return 0;
}
}   // namespace f4m_1427bcc70

// @f4 0x1427bcc70
// BSShaderProperty::RenderPassArray::IsEmpty   bsshaderproperty.h:197
namespace f4m_1427bcc80 {
struct Object_1427bcc80
{
    bool BSShaderProperty_RenderPassArray_IsEmpty() const;

    void* value; // 0x00
};

// Compares the field with zero.
bool Object_1427bcc80::BSShaderProperty_RenderPassArray_IsEmpty() const
{
    return value == NULL;
}
}   // namespace f4m_1427bcc80

// @f4 0x1427bcc80
// BSShaderProperty::MakePassState   bsshaderproperty.h:674
namespace f4m_1427bcc90 {
// src: REASONED combines the inputs with a left shift of eight bits.
uint32_t CombineDwordsWithByteShift(uint32_t low, uint32_t high) {
    return (high << 8) | low;
}
}   // namespace f4m_1427bcc90

// @f4 0x1427bcc90
// BSShaderProperty::PrecacheTextures   bsshaderproperty.h:553
namespace f4m_1427bcca0 {
class BSShaderProperty;

void BSShaderProperty_PrecacheTextures(BSShaderProperty*)
{
}
}   // namespace f4m_1427bcca0

// @f4 0x1427bcca0
// BSLight::QAffectLand   bslight.h:373
namespace f4m_1427bccb0 {
uint32_t BSLight_QAffectLand(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x175);
}
}   // namespace f4m_1427bccb0

// @f4 0x1427bccb0
// BSFadeNode::QLightData   bsfadenode.h:315
namespace f4m_1427bccc0 {
struct Obj { char m_pad[1]; };
Obj* BSFadeNode_QLightData(Obj* self) { return (Obj*)((char*)self + 0x140); }
}   // namespace f4m_1427bccc0

// @f4 0x1427bccc0
// BSShaderProperty::QLightData   bsshaderproperty.h:458
namespace f4m_1427bccd0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x140.  src: reasoned name
struct Part {
    char unknown000[0x140];
    Member member;
};

// An object with an optional part at +0x48.  src: reasoned name
struct Owner {
    char unknown000[0x48];
    Part* part;

    Member* BSShaderProperty_QLightData() const;
};

// The part's member, or the default when there is no part.
Member* Owner::BSShaderProperty_QLightData() const
{
    return part ? &part->member : 0;
}
}   // namespace f4m_1427bccd0

// @f4 0x1427bcce0
// BSShaderPropertyLightData::QLightListChanged   bsshaderpropertylightdata.h:45
namespace f4m_1427bccf0 {
// Reader of a 32-bit field at offset 8 of the object in rcx.
class Object
{
public:
    int32_t unk00;
    int32_t unk04;
    int32_t value;
};

int32_t BSShaderPropertyLightData_QLightListChanged(Object *self)
{
    return self->value;
}
}   // namespace f4m_1427bccf0

// @f4 0x1427bccf0
// BSShaderProperty::QMaterialAlpha   bsshaderproperty.h:408
namespace f4m_1427bcd00 {
extern float DAT_142c48d60;

float BSShaderProperty_QMaterialAlpha()
{
    return DAT_142c48d60;
}
}   // namespace f4m_1427bcd00

// @f4 0x1427bcd00
// BSLightingShaderMaterialBase::QRimLightingTexture   bslightingshadermaterial.h:143
namespace f4m_1427bcd10 {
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

void* BSLightingShaderMaterialBase_QRimLightingTexture(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_1427bcd10

// @f4 0x1427bcd10
// BSShaderProperty::QShader   bsshaderproperty.h:469
namespace f4m_1427bcd20 {
class BSShaderProperty;

int BSShaderProperty_QShader(const BSShaderProperty*)
{
    return 0;
}
}   // namespace f4m_1427bcd20

// @f4 0x1427bcd20
// BSLightingShaderMaterialBase::QSoftLightingTexture   bslightingshadermaterial.h:145
namespace f4m_1427bcd30 {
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

void* BSLightingShaderMaterialBase_QSoftLightingTexture(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_1427bcd30

// @f4 0x1427bcd30
// BSShaderProperty::SetMaterialAlpha   bsshaderproperty.h:407
namespace f4m_1427bcd40 {
class BSShaderProperty;

void BSShaderProperty_SetMaterialAlpha(BSShaderProperty*)
{
}
}   // namespace f4m_1427bcd40

// @f4 0x142b49b60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142b49b70 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142b49b70

// @f4 0x142b49b70
// `dynamic initializer for 'BSShaderProperty::ms_RTTI''   bsshaderproperty.cpp:147
namespace f4m_142b49b80 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSShaderProperty_ms_RTTI;
extern TypeInfo NiShadeProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSShaderProperty type by name.  src: STRING "BSShaderProperty"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSShaderProperty_ms_RTTI, "BSShaderProperty", &NiShadeProperty_ms_RTTI);
}
}   // namespace f4m_142b49b80

// @f4 0x142c07fa0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142c07fb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142c07fb0

// @f4 0x142c07fb0
// `BSShaderProperty::GetRootName'::`2'::`dynamic atexit destructor for 'sNullRootName''
namespace f4m_142c07fc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNullRootName_f;
void BSFixedString_dtor(void *object);

void GetRootName_2_destroy_sNullRootName() { BSFixedString_dtor(&sNullRootName_f); }
}   // namespace f4m_142c07fc0
