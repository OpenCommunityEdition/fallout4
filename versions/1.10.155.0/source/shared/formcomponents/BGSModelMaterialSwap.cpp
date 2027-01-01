#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "TESForm.h"
#include <ctype.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140052c50
// BGSModelMaterialSwap::BGSModelMaterialSwap   bgsmodelmaterialswap.cpp:84
namespace f4m_140052c50 {
extern "C" {
    void TESModel_ctor(void* self);
    void TESModel_InitializeDataComponent(void* self);
    extern void* DAT_142c4c2c8;
}

struct S { void* vtbl; char pad[0x28]; uint64_t ptr; uint32_t bits; };

S* BGSModelMaterialSwap_ctor(S* self)
{
    TESModel_ctor(self);
    self->vtbl = &DAT_142c4c2c8;
    TESModel_InitializeDataComponent(self);
    self->ptr = 0;
    self->bits = 0x7f7fffff;
    return self;
}
}   // namespace f4m_140052c50

// @f4 0x140052c90
// BGSModelMaterialSwap::~BGSModelMaterialSwap   bgsmodelmaterialswap.cpp:103
namespace f4m_140052c90 {
uint64_t TESModel_ClearDataComponent();
uint64_t TESModel_dtor(uint64_t);
class DispatchInterface140052c90_51 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142c4c2c8[];
extern __declspec(thread) uint8_t TESDataHandler_bSaveLoad;

uint64_t BGSModelMaterialSwap_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c4c2c8);
    TESModel_ClearDataComponent();
    const uint8_t value481 = TESDataHandler_bSaveLoad;
    if (!(value481 != 0)) {
        const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        if (!(value541 == 0)) {
            const uint32_t value631 = *reinterpret_cast<const uint32_t*>(value541 + 0x10);
            if (!((static_cast<uint8_t>((value631 >> 14)) & 1) == 0)) {
                const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value541);
                reinterpret_cast<DispatchInterface140052c90_51*>(value541)->Invoke(1);
            }
        }
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = 0;
    return TESModel_dtor(arg1);
}
}   // namespace f4m_140052c90

// @f4 0x140052d00
// BGSModelMaterialSwap::InitializeDataComponent   bgsmodelmaterialswap.cpp:90
namespace f4m_140052d00 {
extern "C" {
    void TESModel_InitializeDataComponent(void* self);
}

struct S { char pad[0x30]; uint64_t ptr; uint32_t bits; };

void BGSModelMaterialSwap_InitializeDataComponent(S* self)
{
    TESModel_InitializeDataComponent(self);
    self->ptr = 0;
    self->bits = 0x7f7fffff;
}
}   // namespace f4m_140052d00

// @f4 0x140052d30
// BGSModelMaterialSwap::ClearDataComponent   bgsmodelmaterialswap.cpp:109
namespace f4m_140052d30 {
uint64_t TESModel_ClearDataComponent();
class DispatchInterface140052d30_47 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern __declspec(thread) uint8_t TESDataHandler_bSaveLoad;

void BGSModelMaterialSwap_ClearDataComponent(uint64_t arg1)
{
    TESModel_ClearDataComponent();
    const uint8_t value381 = TESDataHandler_bSaveLoad;
    if (!(value381 != 0)) {
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        if (!(value441 == 0)) {
            const uint32_t value531 = *reinterpret_cast<const uint32_t*>(value441 + 0x10);
            if (!((static_cast<uint8_t>((value531 >> 14)) & 1) == 0)) {
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value441);
                reinterpret_cast<DispatchInterface140052d30_47*>(value441)->Invoke(1);
            }
        }
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = 0;
}
}   // namespace f4m_140052d30

// @f4 0x140052d90
// BGSModelMaterialSwap::LoadModelMaterialSwapChunk   bgsmodelmaterialswap.cpp:137
namespace f4m_140052d90 {
// src: PC_PDB_2019 0x140052d90

class TESFile
{
public:
    bool GetChunkData(void* pData, unsigned int size); // 0x1401317f0
};

class BGSMaterialSwap;

// Base of a model component; the derived class adds the material swap below it.
class TESModel
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class BGSModelMaterialSwap : public TESModel
{
public:
    BGSMaterialSwap* pSwapForm; // 0x30
    float fColorRemappingIndex; // 0x38

    static void LoadModelMaterialSwapChunk(BGSModelMaterialSwap* apModel, TESFile* apFile);
};

// The file reader's per-thread current chunk marker.
extern __declspec(thread) unsigned int etMemContextS;

void BGSModelMaterialSwap::LoadModelMaterialSwapChunk(BGSModelMaterialSwap* apModel, TESFile* apFile)
{
    unsigned int savedChunk[1];
    savedChunk[0] = etMemContextS;
    etMemContextS = 0x62;

    if (apFile && apModel)
    {
        unsigned int uiid = 0;
        apFile->GetChunkData(&uiid, 4);
        apModel->pSwapForm = (BGSMaterialSwap*)uiid;
    }

    etMemContextS = savedChunk[0];
}
}   // namespace f4m_140052d90

// @f4 0x140053010
// BGSModelMaterialSwap::HasMaterialSwap   bgsmodelmaterialswap.cpp:585
namespace f4m_140053010 {
extern void* TESBipedModelForm_GetWorldTESModel(void*);
extern char DAT_1436cb140;
extern char DAT_1436ce300;

bool BGSModelMaterialSwap_HasMaterialSwap(void* self)
{
    bool found = false;
    void* p = TESBipedModelForm_GetWorldTESModel(self);
    if (!p)
        p = __RTDynamicCast(self, 0, &DAT_1436cb140, &DAT_1436ce300, 0);
    if (p && *(void**)((char*)p + 0x30) != nullptr)
        found = true;
    return found;
}
}   // namespace f4m_140053010

// @f4 0x140053080
// BGSModelMaterialSwap::SwapMaterials   bgsmodelmaterialswap.cpp:529
namespace f4m_140053080 {
extern float DAT_142c48d68;

class BGSMaterialSwap;
class BGSModelMaterialSwap;

namespace BSTextureDB
{
    class QueuedHandles;
}

class NiNode;

class NiAVObject
{
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual NiNode* IsNode();

    uint64_t unk008, unk010, unk018, unk020;
    uint64_t unk028, unk030, unk038, unk040;
    uint64_t unk048, unk050, unk058, unk060;
    uint64_t unk068, unk070, unk078, unk080;
    uint64_t unk088, unk090, unk098, unk0a0;
    uint64_t unk0a8, unk0b0, unk0b8, unk0c0;
    uint64_t unk0c8, unk0d0, unk0d8, unk0e0;
    uint64_t unk0e8, unk0f0, unk0f8, unk100;
    uint64_t m_uFlags;

    bool GetAppCulledOrFlag() const
    {
        return ((m_uFlags >> 23) & 1) != 0;
    }
};

struct MaterialSwapArray;

class TBO_InstanceData
{
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual const MaterialSwapArray* GetMaterialSwaps() const;
    virtual void vf58();
    virtual void vf60();
    virtual void vf68();
    virtual void vf70();
    virtual void vf78();
    virtual float GetColorRemappingIndex() const;
};

struct MaterialSwapManager
{
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void RestoreDefaultMaterials(NiAVObject* ap3D);
};

extern MaterialSwapManager* IRendererResourceManager_pInstance;

struct SwapMaterialsFunctor
{
    NiAVObject* ap3D;
    float fBaseColorRemap;
    float fOverrideColorRemap;
    BSTextureDB::QueuedHandles* apRequestOnlyTask;
};

void BSTArray_ForEach(const MaterialSwapArray* apSwaps, const SwapMaterialsFunctor& arFunctor);

class BGSModelMaterialSwap
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;

    static void Apply(NiAVObject* ap3D, const BGSMaterialSwap* apSwap, float afBaseColorRemap, float afOverrideColorRemap, BSTextureDB::QueuedHandles* apRequestOnlyTask);
    static void SwapMaterials(NiAVObject* ap3D, const BGSModelMaterialSwap* apBaseSwap, const BGSMaterialSwap* apOverrideSwap, const TBO_InstanceData* apInstData, BSTextureDB::QueuedHandles* apRequestOnlyTask);
};

// src: PC_PDB_2019 0x140053080
void BGSModelMaterialSwap::SwapMaterials(
    NiAVObject* ap3D,
    const BGSModelMaterialSwap* apBaseSwap,
    const BGSMaterialSwap* apOverrideSwap,
    const TBO_InstanceData* apInstData,
    BSTextureDB::QueuedHandles* apRequestOnlyTask)
{
    if (!ap3D)
        return;

    float fOverrideColorRemap = DAT_142c48d68;
    float fBaseColorRemap = apBaseSwap ? apBaseSwap->fColorRemappingIndex : fOverrideColorRemap;

    if (apInstData)
        fOverrideColorRemap = apInstData->GetColorRemappingIndex();

    const BGSMaterialSwap* pSwap = apOverrideSwap;
    if (!pSwap && apBaseSwap)
        pSwap = apBaseSwap->pSwapForm;

    if (!pSwap && !ap3D->GetAppCulledOrFlag() && ap3D->IsNode() && !apRequestOnlyTask)
        IRendererResourceManager_pInstance->RestoreDefaultMaterials(ap3D);

    BGSModelMaterialSwap::Apply(ap3D, pSwap, fBaseColorRemap, fOverrideColorRemap, apRequestOnlyTask);

    if (apInstData)
    {
        const MaterialSwapArray* pSwaps = apInstData->GetMaterialSwaps();
        if (pSwaps)
        {
            SwapMaterialsFunctor functor;
            functor.fBaseColorRemap = fBaseColorRemap;
            functor.fOverrideColorRemap = fOverrideColorRemap;
            functor.ap3D = ap3D;
            functor.apRequestOnlyTask = apRequestOnlyTask;
            BSTArray_ForEach(pSwaps, functor);
        }
    }
}
}   // namespace f4m_140053080

// @f4 0x140053240
// BGSModelMaterialSwap::CountMaterials   bgsmodelmaterialswap.cpp:564
namespace f4m_140053240 {
struct CountVisitContext { uint32_t* count; };
extern void BSVisit_TraverseScenegraphGeometries(void* source, CountVisitContext* context);

// src: reasoned name; accumulates the count produced by the source visitor.
uint32_t CountVisitedObjects(void* source)
{
    uint32_t count = 0;
    CountVisitContext context = { &count };
    BSVisit_TraverseScenegraphGeometries(source, &context);
    return count;
}
}   // namespace f4m_140053240

// @f4 0x140053740
// <lambda_56e6984bf5175d5c600af5dfa9212fd1>::operator()   bgsmodelmaterialswap.cpp:551
namespace f4m_140053740 {
struct FloatOperationContext {
    void* target;
    float firstValue;
    float secondValue;
    void* state;
};
extern void BGSModelMaterialSwap_Apply(void* target, const void* object, float firstValue, float secondValue, void* state);

// src: reasoned name; applies the stored floating-point values to a present object.
int ApplyObjectFloatValues(FloatOperationContext* context, const void* object)
{
    if (object)
        BGSModelMaterialSwap_Apply(context->target, object, context->firstValue, context->secondValue, context->state);
    return 1;
}
}   // namespace f4m_140053740

// @f4 0x140053790
// <lambda_1124bcae12c14478265424f115fa184c>::operator()   bgsmodelmaterialswap.cpp:566
namespace f4m_140053790 {
// lambda_1124bcae_op_call: counts objects whose runtime type derives from one of two classes
// and that pass a check on their member at +0x10.

class NiRTTI
{
public:
	const char* name;
	const NiRTTI* baseRTTI;
};

extern NiRTTI BSLightingShaderProperty_ms_RTTI;
extern NiRTTI BSEffectShaderProperty_ms_RTTI;

class NiObject
{
public:
	virtual ~NiObject();
	virtual void DeleteThis();
	virtual const NiRTTI* GetRTTI() const;

	bool IsKindOf(const NiRTTI* a_rtti) const
	{
		for (const NiRTTI* rtti = GetRTTI(); rtti; rtti = rtti->baseRTTI) {
			if (rtti == a_rtti)
				return true;
		}
		return false;
	}

	uint8_t pad08[8];
	uint8_t state[8];
};

int32_t BSFixedString_QLength(void* state);

struct CountTarget
{
	uint8_t pad00[0x138];
	NiObject* object;
};

struct KindCounter
{
	uint32_t* count;

	int32_t lambda_1124bcae_op_call(CountTarget* a_target);
};

int32_t KindCounter::lambda_1124bcae_op_call(CountTarget* a_target)
{
	NiObject* object = a_target->object;
	if (object && (object->IsKindOf(&BSLightingShaderProperty_ms_RTTI) || object->IsKindOf(&BSEffectShaderProperty_ms_RTTI))) {
		if (BSFixedString_QLength(object->state))
			++*count;
	}
	return 0;
}
}   // namespace f4m_140053790

// @f4 0x140053840
// <lambda_684d543f186018315baf226de31342ae>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140053840 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_684d543f_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140053840

// @f4 0x1400538c0
// <lambda_d3f6a713af65e96854ba47754cb99923>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1400538c0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_d3f6a713_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400538c0

// @f4 0x140053950
// <lambda_464b474c2cf4e58981e2f84efa449576>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140053950 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_464b474c_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140053950

// @f4 0x140053970
// <lambda_464b474c2cf4e58981e2f84efa449576>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140053970 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_464b474c(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140053970

// @f4 0x1400539c0
// <lambda_d1d776fa581ec3ea2e3723d1da0bed30>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1400539c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d1d776fa_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1400539c0

// @f4 0x140053a10
// <lambda_d1d776fa581ec3ea2e3723d1da0bed30>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140053a10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d1d776fa(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140053a10

// @f4 0x140053a70
// BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>::ForEach<<lambda_56e6984bf5175d5c600af5dfa9212fd1> >   bstarray.h:700
namespace f4m_140053a70 {
struct BGSMaterialSwap;

struct SwapArray_140053a70 : BSTArrayHeapAllocator, BSTArrayBase {
};

struct SwapFunctor_140053a70 {
    void* target;
    float scaleA;
    float scaleB;
    void* extra;
};

struct SwapVisitContext_140053a70 {
    float* scaleB;
    BGSMaterialSwap** swap;
    void** extra;
    void** target;
    float* scaleA;
};

void BSVisit_TraverseScenegraphGeometries_2(void* target, SwapVisitContext_140053a70* context);

// addr: 0x140053a70
// src: PC_PDB_2019 0x140053a70
// src: public symbol name, PC_PDB_2019 0x140053a70
uint32_t BSTArray_ForEach(SwapArray_140053a70* array, const SwapFunctor_140053a70& functor)
{
    BGSMaterialSwap** it = 0;
    if (array->size)
        it = static_cast<BGSMaterialSwap**>(array->data);
    BGSMaterialSwap** end = 0;
    if (array->size)
        end = static_cast<BGSMaterialSwap**>(array->data) + array->size;
    for (; it != end; ++it) {
        BGSMaterialSwap* item = *it;
        if (item) {
            void* extra = functor.extra;
            float scaleB = functor.scaleB;
            float scaleA = functor.scaleA;
            BGSMaterialSwap* swap = item;
            void* target = functor.target;
            if (target) {
                SwapVisitContext_140053a70 context;
                context.scaleB = &scaleB;
                context.swap = &swap;
                context.extra = &extra;
                context.target = &target;
                context.scaleA = &scaleA;
                BSVisit_TraverseScenegraphGeometries_2(target, &context);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140053a70

// @f4 0x140053b70
// TESForm::InitItemTT<BGSMaterialSwap,TESForm::DefaultFormIDResolver<BGSMaterialSwap> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSMaterialSwap_DEFINED")
namespace f4m_140053b70 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSMaterialSwap_DEFINED
#define F4_FORM_REFERENCE_BGSMaterialSwap_DEFINED
class BGSMaterialSwap : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<BGSMaterialSwap>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSMaterialSwap*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140053b70
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSMaterialSwap_DEFINED")

// @f4 0x140053bf0
// BSVisit::TraverseScenegraphGeometries<<lambda_1124bcae12c14478265424f115fa184c> >   bsnodevisitation.h:165
namespace f4m_140053bf0 {
struct Node_140053bf0;
struct Leaf_140053bf0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_140053bf0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_140053bf0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_140053bf0* AsLeaf();
};

struct Node_140053bf0 {
    uint8_t unk00[0x128];
    Object_140053bf0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_1124bcae_op_call(void* visitor, Leaf_140053bf0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries(Object_140053bf0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_140053bf0* leaf = object->AsLeaf()) {
            result = lambda_1124bcae_op_call(visitor, leaf);
        } else if (Node_140053bf0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140053bf0* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140053bf0

// @f4 0x140053cb0
// BSVisit::TraverseScenegraphGeometries<<lambda_c3b424f439fe39a17dbd1b48dabfcd62> >   bsnodevisitation.h:165
namespace f4m_140053cb0 {
struct Node_140053cb0;
struct Leaf_140053cb0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_140053cb0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_140053cb0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_140053cb0* AsLeaf();
};

struct Node_140053cb0 {
    uint8_t unk00[0x128];
    Object_140053cb0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_c3b424f4_op_call(void* visitor, Leaf_140053cb0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_2(Object_140053cb0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_140053cb0* leaf = object->AsLeaf()) {
            result = lambda_c3b424f4_op_call(visitor, leaf);
        } else if (Node_140053cb0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_140053cb0* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_2(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_140053cb0

// @f4 0x140053dc0
// BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSMaterialDB::DBTrai   bsresourceentrydb.h:351
namespace f4m_140053dc0 {
class BSShaderData;

namespace BSMaterialDB {
struct DBTraits;
}

namespace BSResource {

struct EntryBase {
    uint64_t unk00;
};

template <class TData, class TArgs>
class Entry : public EntryBase {
};

template <class TEntry>
class EntryQueue {
public:
    void Push(TEntry* apEntry);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

template <class TTraits>
class EntryDB;

template <class TTraits, class TDB>
class EntryDBTraits {
public:
    struct CArgs;
};

class EntryDBBaseUtil {
public:
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

struct Block256 {
    uint64_t w00, w08, w10, w18, w20, w28, w30, w38;
    uint64_t w40, w48, w50, w58, w60, w68, w70, w78;
    uint64_t w80, w88, w90, w98, wA0, wA8, wB0, wB8;
    uint64_t wC0, wC8, wD0, wD8, wE0, wE8, wF0, wF8;
};

struct Block4K {
    Block256 b[16];
};

struct Block64K {
    Block4K b[16];
};

template <class TTraits>
class EntryDB {
public:
    typedef Entry<BSShaderData*, typename EntryDBTraits<TTraits, EntryDB<TTraits> >::CArgs> EntryType;

    EntryQueue<EntryType>& GetReleaseQueue(const uint32_t& arIndex) {
        return releaseQueues[arIndex & 31];
    }

    Block64K bucketPages[16];
    Block256 headerPages[7];
    EntryQueue<EntryType> releaseQueues[32];
    uint32_t currentQueue;
};

template <class TEntry, class TDB>
class RHandleType {
public:
    ~RHandleType();

    TEntry* pEntry;
};

} // namespace BSResource

typedef BSResource::EntryDB<BSMaterialDB::DBTraits> MaterialEntryDB;
extern MaterialEntryDB* DAT_1458cf070;

typedef BSResource::Entry<
    BSShaderData*,
    BSResource::EntryDBTraits<BSMaterialDB::DBTraits, MaterialEntryDB>::CArgs>
    MaterialEntry;

// src: PC_PDB_2019 0x140053dc0
BSResource::RHandleType<MaterialEntry, MaterialEntryDB>::~RHandleType() {
    MaterialEntry* pEntryLocal = pEntry;
    if (pEntryLocal) {
        MaterialEntryDB* pDB = DAT_1458cf070;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntryLocal)) {
            uint32_t idx = pDB->currentQueue + 31u;
            const uint32_t* pIdx = &idx;
            pDB->releaseQueues[*pIdx & 31u].Push(pEntryLocal);
        }
    }
}
}   // namespace f4m_140053dc0

// @f4 0x140053ea0
// TESForm::DefaultFormIDResolver<BGSMaterialSwap>::operator()   tesform.h:1147
namespace f4m_140053ea0 {
class BGSMaterialSwap : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and BGSMaterialSwap; looks up a form and checks the requested type.
BGSMaterialSwap* LookupMaterialSwap(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<BGSMaterialSwap*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_140053ea0

// @f4 0x140053ed0
// BGSModelMaterialSwap::`scalar deleting destructor'
namespace f4m_140053ed0 {
class BGSModelMaterialSwap {
public:
    void* BGSModelMaterialSwap_scalar_deleting_destructor(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSModelMaterialSwap_dtor(void* object);

void* BGSModelMaterialSwap::BGSModelMaterialSwap_scalar_deleting_destructor(unsigned int flags)
{
    BGSModelMaterialSwap_dtor(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140053ed0

// @f4 0x140053f30
// BSstristr   bsstring.h:173
namespace f4m_140053f30 {
// src: PC_PDB_2019 0x140053f30

const char* BSstristr(const char* apString1, const char* apString2)
{
    int iLength = (int)strlen(apString1);
    int iSubLength = (int)strlen(apString2);
    for (int i = 0; i < iLength - iSubLength + 1; ++i)
    {
        int j = 0;
        while (j < iSubLength && tolower(apString1[i + j]) == tolower(apString2[j]))
            ++j;
        if (j == iSubLength)
            return &apString1[i];
    }
    return nullptr;
}
}   // namespace f4m_140053f30

// @f4 0x140054060
// BGSModelMaterialSwap::GetAsModelMaterialSwap   bgsmodelmaterialswap.h:68
namespace f4m_140054060 {
class BGSModelMaterialSwap;

BGSModelMaterialSwap* BGSModelMaterialSwap_GetAsModelMaterialSwap(BGSModelMaterialSwap* self)
{
    return self;
}
}   // namespace f4m_140054060

// @f4 0x140054070
// NiRTTI::GetBaseRTTI   nirtti.h:33
namespace f4m_140054070 {
struct Object_140054070
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t NiRTTI_GetBaseRTTI(const Object_140054070* object)
{
    return object->value;
}
}   // namespace f4m_140054070

// @f4 0x140054080
// BSShaderProperty::GetFlag   bsshaderproperty.h:660
namespace f4m_140054080 {
struct RuntimeBitMaskOwner;

// src: reasoned name; tests the selected bit of the runtime mask.
bool HasSelectedRuntimeMaskBit(const RuntimeBitMaskOwner* object, uint32_t index)
{
    const uint64_t* mask = reinterpret_cast<const uint64_t*>(
        reinterpret_cast<const uint8_t*>(object) + 0x30);
    return (*mask & (uint64_t(1) << index)) > 0;
}
}   // namespace f4m_140054080

// @f4 0x1400540a0
// TESModel::GetModel   tesmodel.h:90
namespace f4m_1400540a0 {
const char* BSFixedString_QString(const BSFixedString* string);

class BGSModelMaterialSwap
{
public:
    const char* TESModel_GetModel() const;

private:
    const void* vtable;
    BSFixedString model;
};

const char* BGSModelMaterialSwap::TESModel_GetModel() const
{
    return BSFixedString_QString(&model);
}
}   // namespace f4m_1400540a0

// @f4 0x1400540b0
// TESDataHandler::GetSaveLoad   tesdatahandler.h:623
namespace f4m_1400540b0 {
extern __declspec(thread) uint8_t TESDataHandler_bSaveLoad;

// src: reasoned name; reads the thread-local instance flag.
uint8_t GetThreadLocalInstanceFlag()
{
    return TESDataHandler_bSaveLoad;
}
}   // namespace f4m_1400540b0

// @f4 0x1400540d0
// TESForm::GetTemporary   tesform.h:521
namespace f4m_1400540d0 {
struct Record_1400540d0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char TESForm_GetTemporary(const Record_1400540d0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 14);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1400540d0

// @f4 0x1400540e0
// BSShaderProperty::GetWritableMaterial   bsshaderproperty.h:502
namespace f4m_1400540e0 {
struct Object_1400540e0
{
    uint8_t unk00[0x58];
    uint64_t value; // 0x58
};

// Returns the 64-bit field at offset 0x58.
uint64_t BSShaderProperty_GetWritableMaterial(const Object_1400540e0* object)
{
    return object->value;
}
}   // namespace f4m_1400540e0

// @f4 0x1400540f0
// NiObject::IsKindOf   niobject.h:152
namespace f4m_1400540f0 {
struct Node {
    void* f0;
    Node* next;
};

class Iface {
public:
    virtual void a() {}
    virtual void b() {}
    virtual Node* getParent() { return 0; }
};

bool NiObject_IsKindOf(Iface* self, Iface* target)
{
    Node* p = self->getParent();
    while (p) {
        if ((Iface*)p == target)
            return true;
        p = p->next;
    }
    return false;
}
}   // namespace f4m_1400540f0

// @f4 0x140054130
// NiObject::IsKindOf   niobject.h:152
namespace f4m_140054130 {
struct Node {
    void* f0;
    Node* next;
};

class Iface {
public:
    virtual void a() {}
    virtual void b() {}
    virtual Node* getParent() { return 0; }
};

bool NiObject_IsKindOf_2(Iface* target, Iface* self)
{
    if (!self)
        return false;
    Node* p = self->getParent();
    while (p) {
        if ((Iface*)p == target)
            return true;
        p = p->next;
    }
    return false;
}
}   // namespace f4m_140054130

// @f4 0x140054170
// BSShaderProperty::MakeUnique   bsshaderproperty.h:479
namespace f4m_140054170 {
class BSLightingShaderProperty;

// A shader material: a count at 0x30 that must be 0 for the material to apply.  src: modding community (F4SE BSShaderMaterial)
class BSShaderMaterial {
public:
    char unk00[0x30];
    uint32_t unk30;
};

void BSShaderProperty_SetMaterial(BSLightingShaderProperty* property, BSShaderMaterial* material, bool unk);

// A lighting shader property: its material at 0x58.  src: modding community (F4SE BSLightingShaderProperty)
class BSLightingShaderProperty {
public:
    bool ApplyMaterial();

    char unk00[0x58];
    BSShaderMaterial* shaderMaterial;
};

// Sets the property's own material on it again when the material is free to apply.  src: modding community (F4SE 0.6.23)
bool BSLightingShaderProperty::ApplyMaterial()
{
    BSShaderMaterial* material = shaderMaterial;
    bool apply = material->unk30 == 0;
    if (apply) {
        BSShaderProperty_SetMaterial(this, material, true);
    }
    return apply;
}
}   // namespace f4m_140054170

// @f4 0x1400541c0
// BSResource::EntryQueue<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs> >::Push   bsresourceentryqueue.h:47
namespace f4m_1400541c0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode_1400541c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode_1400541c0* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue_1400541c0 {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode_1400541c0* head;         // +0x08
    LinkNode_1400541c0** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push(LinkQueue_1400541c0* queue, LinkNode_1400541c0* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace f4m_1400541c0

// @f4 0x140054320
// BSGeometry::QShaderProperty   bsgeometry.h:117
namespace f4m_140054320 {
uintptr_t BSGeometry_QShaderProperty(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const uintptr_t*>(data + 0x138);
}
}   // namespace f4m_140054320

// @f4 0x140054330
// BSLightingShaderProperty::QWritableLightingShaderMaterial   bslightingshaderproperty.h:241
namespace f4m_140054330 {
struct Object_140054330
{
    uint8_t unk00[0x58];
    uint64_t value; // 0x58
};

// Returns the 64-bit field at offset 0x58.
uint64_t BSLightingShaderProperty_QWritableLightingShaderMaterial(const Object_140054330* object)
{
    return object->value;
}
}   // namespace f4m_140054330

// @f4 0x140054340
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> > >::QueueRelease   bsresourceentrydb.h:526
namespace f4m_140054340 {
struct PendingNode;

// One per-frame pending list (24 bytes).
struct PendingQueue
{
    uint32_t lock;
    uint32_t unk04;
    PendingNode* head;
    PendingNode** tailLink;
};

// Ring of 32 per-frame queues followed by the current frame index.
struct PendingRing
{
    PendingQueue queues[32];
    uint32_t frame;
};

void BSResource_EntryQueue_Push(PendingQueue* queue, PendingNode* node);

struct PendingOwner
{
    PendingRing& GetRing() { return *reinterpret_cast<PendingRing*>(reinterpret_cast<uint8_t*>(this) + 0x100600); }

    void BSResource_EntryDBBase_QueueRelease(PendingNode* node);
};

// Queues the node on the previous frame's list.
void PendingOwner::BSResource_EntryDBBase_QueueRelease(PendingNode* node)
{
    PendingRing& ring = GetRing();
    uint32_t previous = ring.frame + 31;
    const uint32_t* index = &previous;
    BSResource_EntryQueue_Push(&ring.queues[*index & 31], node);
}
}   // namespace f4m_140054340

// @f4 0x140054360
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> > >::Release   bsresourceentrydb.h:534
namespace f4m_140054360 {
class BSShaderData;

namespace BSResource {

struct EntryBase {
    uint8_t unk00[0x10];
};

template <class T, class Args>
class Entry : public EntryBase {
};

template <class T>
class EntryDB;

template <class DBT, class DB>
struct EntryDBTraits {
    struct CArgs {
        uint32_t uiFlags;
    };
    typedef Entry<typename DBT::ValueType, CArgs> EntryType;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);

    uint8_t unk00[0x10];
};

template <class T>
class EntryQueue {
public:
    void Push(T* apEntry);

    T* pHead;
    T* pTail;
    uint64_t uiCount;
};

template <class T, unsigned int N>
class EntryBucketQueue {
public:
    // Queues the entry in the bucket of the previous frame.
    void PushPrevious(T* apEntry)
    {
        uint32_t previous = uiCurrent + (N - 1);
        const uint32_t* index = &previous;
        Queues[*index & (N - 1)].Push(apEntry);
    }

    EntryQueue<T> Queues[N];
    uint32_t uiCurrent;
};

}

namespace BSMaterialDB {
struct DBTraits {
    typedef BSShaderData* ValueType;
};
}

namespace BSResource {

template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil {
    typedef typename Traits::EntryType EntryType;

    void Release(EntryType* apEntry);

    uint8_t unk10[0x100600 - 0x10];
    EntryBucketQueue<EntryType, 32> ReleaseQueue;      // 0x100600
};

// src: PC_PDB_2019 0x140054360
template <>
void EntryDBBase<EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> > >::Release(EntryType* apEntry)
{
    if (EntryDBBaseUtil::ReleaseEntryAction(apEntry))
        ReleaseQueue.PushPrevious(apEntry);
}

}
}   // namespace f4m_140054360

// @f4 0x1400543b0
// BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::EntryDB<BSMaterialDB::DBTrai   bsresourceentrydb.h:315
namespace f4m_1400543b0 {
// src: PDB 1.10.155
struct BSMaterialEntry;

// One bucket of the release queue.
struct BSMaterialReleaseQueue
{
    struct Bucket
    {
        BSSpinLock Lock;          // 0x00
        unsigned int uiPad08;     // 0x08
        unsigned int uiPad0C;     // 0x0C
        BSMaterialEntry* pWrite;  // 0x10
    };

    Bucket Buckets[32];             // 0x000
    volatile unsigned int uiStep;   // 0x300
};

// src: PDB 1.10.155
struct BSMaterialDB
{
    unsigned char m_Pad0000[0x100700];
    BSMaterialReleaseQueue ReleaseQueue;  // 0x100700
};

extern BSMaterialDB* DAT_1458cf070;   // material entry database singleton
extern char BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSMaterialEntry* apEntry);                                   // release action
extern void BSResource_EntryQueue_Push(BSMaterialReleaseQueue::Bucket* apBucket, BSMaterialEntry* apEntry);

// Releases a reference to a material entry: the entry is returned to the release action and, when that hands it
// back, it is queued on the release bucket selected by the rotating step counter.
// BSResource::RHandleType<BSResource::Entry<...> >::Release  // src: PDB 1.10.155
void BSResource_RHandleType_Release(BSMaterialEntry* apEntry)
{
    if (apEntry != nullptr)
    {
        BSMaterialDB* pDB = DAT_1458cf070;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        {
            unsigned int uiIndex = pDB->ReleaseQueue.uiStep + 31;
            uiIndex &= 0x1F;
            BSResource_EntryQueue_Push(&pDB->ReleaseQueue.Buckets[uiIndex], apEntry);
        }
    }
}
}   // namespace f4m_1400543b0

// @f4 0x1429a28e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429a28f0 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429a28f0

// @f4 0x1429a28f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429a2900 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429a2900

// @f4 0x1429a2900
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429a2910 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429a2910

// @f4 0x142b52860
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b52870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b52870

// @f4 0x142b52870
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b52880 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b52880
