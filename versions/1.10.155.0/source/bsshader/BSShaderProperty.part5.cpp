#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"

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
