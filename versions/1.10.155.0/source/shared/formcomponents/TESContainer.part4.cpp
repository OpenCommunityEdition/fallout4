#include "f4_common.h"
#include <stdint.h>
#include "BaseFormComponent.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdlib.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <new>
#include "BSScrapArray.h"
#include "TESForm.h"
#include <atomic>
#include <ctype.h>
#include <string.h>

// @f4 0x14014e300
// ContainerObject::InitItem   tescontainer.cpp:218
namespace f4m_14014e310 {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t ContainerItemExtra_InitItem(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback14014e310_6c)(uint64_t);

extern unsigned char DAT_1436cecb8[];
extern unsigned char DAT_1436cb140[];

void ContainerObject_InitItem(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    outputValue1 = value101;
    const uint64_t callResult291 = TESForm_GetFile(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
    TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult291);
    const uint32_t value471 = outputValue1;
    const uint64_t callResult511 = TESForm_GetFormByNumericID(value471);
    const uint64_t callResult831 = RTDynamicCast(callResult511, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436cecb8), 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult831;
    if (!(callResult831 != 0)) {
        if (!(arg2 == 0)) {
            const uint64_t value1021 = *reinterpret_cast<const uint64_t*>(arg2);
            (*reinterpret_cast<const MemberCallback14014e310_6c*>(value1021 + 0x1c8))(arg2);
        }
    }
    const uint64_t value1141 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1141 == 0)) {
        ContainerItemExtra_InitItem(value1141, arg2);
    }
}
}   // namespace f4m_14014e310

// @f4 0x14014f100
// TESContainer::GetObjectCount   tescontainer.cpp:1311
namespace f4m_14014f110 {
struct ItemForm;

struct ItemCount
{
    int32_t count;
    const ItemForm* form;
};

struct ItemCounts
{
    void* allocator;
    ItemCount** entries;
    uint32_t count;

    int32_t TESContainer_GetObjectCount(const ItemForm* form) const;
};

int32_t ItemCounts::TESContainer_GetObjectCount(const ItemForm* form) const
{
    const uint32_t size = count;
    int32_t total = 0;
    if (size)
    {
        ItemCount* const* entry = entries;
        size_t remaining = size;
        do
        {
            const ItemCount* item = *entry;
            if (item && item->form == form)
            {
                total += item->count;
            }
            ++entry;
        } while (--remaining);
    }
    return total;
}
}   // namespace f4m_14014f110

// @f4 0x14014f140
// TESContainer::Compare   tescontainer.cpp:1166
namespace f4m_14014f150 {
struct TESForm
{
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A
    uint8_t unk1B[0x2cf - 0x1b];
    int8_t sortPriority;  // 2CF
};

struct InventoryEntry
{
    void* unk00;
    TESForm* object;  // 08
};

struct InventorySorter
{
    int8_t TESContainer_Compare(const InventoryEntry* a, const InventoryEntry* b) const;
};

// Orders two inventory entries: armour, then weapons and ammunition, then the rest by form type.
int8_t InventorySorter::TESContainer_Compare(const InventoryEntry* a, const InventoryEntry* b) const
{
    if (!a || !b)
        return 0;
    int8_t result = 1;
    uint8_t firstType = a->object->formType;
    uint8_t secondType = b->object->formType;
    switch (firstType)
    {
    default:
        if (secondType == 0x1d || secondType == 0x2b || secondType == 0x2c || secondType > firstType)
            result = -1;
        else if (secondType == firstType)
            result = 0;
        break;
    case 0x1d:
        if (secondType == 0x2b || secondType == 0x2c)
            result = -1;
        break;
    case 0x2b:
        switch (secondType)
        {
        case 0x2b:
            {
                int firstPriority = a->object->sortPriority;
                int secondPriority = b->object->sortPriority;
                if (secondPriority > firstPriority)
                    result = -1;
                else if (secondPriority == firstPriority)
                    result = 0;
            }
            break;
        case 0x2c:
            result = -1;
            break;
        }
        break;
    }
    return result;
}
}   // namespace f4m_14014f150

// @f4 0x14014f290
// TESContainer::ContainerCanHoldForm   tescontainer.cpp:1266
namespace f4m_14014f2a0 {
class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESFileArray;
struct TESFileContainer { const TESFileArray* files; };
enum ENUM_FORM_ID { kLIGH = 34, kPROJ = 51 };
class TESObjectREFR;
class TESForm : public BaseFormComponent {
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
public:
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }
    const TESObjectREFR* AsReference() const {
        // The const reference query in TESForm's primary virtual table.
        typedef const TESObjectREFR* (*AsReferenceFn)(const TESForm*);
        enum { kAsReferenceSlot = 0x32 };
        return (*reinterpret_cast<const AsReferenceFn* const*>(this))[kAsReferenceSlot](this);
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
class TESObject : public TESForm {};
namespace BGSMod { namespace Template {
class Item;
class Items : public BaseFormComponent { BSTArray<Item*> items; };
} }
class BGSTransform;
class BGSPreviewTransform : public BaseFormComponent { BGSTransform* transform; };
class BGSSoundTagComponent : public BaseFormComponent {};
struct BOUND_DATA {
    int16_t boundMin[3];
    int16_t boundMax[3];
};
class TESBoundObject : public TESObject {
    BOUND_DATA boundData;
    BGSMod::Template::Items templateItems;
    BGSPreviewTransform previewTransform;
    BGSSoundTagComponent soundTag;
};
class TESBoundAnimObject : public TESBoundObject {};

class BSFixedString { const char* data; };
class BGSLocalizedString { BSFixedString string; };
class TESFullName : public BaseFormComponent { BGSLocalizedString fullName; };
namespace BSResource { struct ID; }
class TESModel : public BaseFormComponent {
    BSFixedString model;
    BSResource::ID* textures;
    BSResource::ID* materials;
    uint32_t* addons;
    uint8_t textureCount, alternateTextureCount, addonCount, materialCount;
    uint8_t flags;
};
class BGSMaterialSwap;
class BGSModelMaterialSwap : public TESModel {
    BGSMaterialSwap* materialSwap;
    float colorRemappingIndex;
};
class TESTexture : public BaseFormComponent { BSFixedString textureName; };
class TESIcon : public TESTexture {};
class BGSMessageIcon : public BaseFormComponent { TESIcon icon; };
class TESWeightForm : public BaseFormComponent { float weight; };
class TESValueForm : public BaseFormComponent { int value; };
class BGSPreloadable : public BaseFormComponent {};
struct DestructibleObjectData;
class BGSDestructibleObjectForm : public BaseFormComponent { DestructibleObjectData* data; };
class BGSEquipSlot;
class BGSEquipType : public BaseFormComponent { BGSEquipSlot* equipSlot; };
template <class K, class V> struct BSTTuple { K first; V second; };
namespace BGSTypedFormValuePair { union SharedVal { uint32_t integer; float real; }; }
class BGSPropertySheet : public BaseFormComponent {
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* properties;
};
class BGSOpenCloseForm : public BaseFormComponent {};
class BGSKeyword;
class TBO_InstanceData;
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

struct OBJ_LIGH {
    enum { kCanCarry = 1 << 1 };
    int32_t time;
    uint32_t radius, color, flags;
};
class TESObjectLIGH : public TESBoundAnimObject, public BGSModelMaterialSwap, public TESIcon,
    public BGSMessageIcon, public TESWeightForm, public TESValueForm, public BGSDestructibleObjectForm,
    public BGSEquipType, public BGSPropertySheet, public BGSOpenCloseForm, public BGSKeywordForm {
public:
    OBJ_LIGH data;
};
struct BGSProjectileData {
    enum { kCanBePickedUp = 1 << 6 };
    uint32_t flags;
};
class BGSProjectile : public TESBoundObject, public TESFullName, public TESModel,
    public BGSPreloadable, public BGSDestructibleObjectForm {
public:
    BGSProjectileData Data;
};

class BSHandleRefObject : public NiRefObject {};
template <class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };
template <class Event> class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks, pendingRegisters, pendingUnregisters;
    bool notifying;
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { protected: virtual ~IAnimationGraphManagerHolder(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };
class TESObjectCELL;
struct NiPoint3A { __m128 value; };
struct OBJ_REFR { NiPoint3A angle, location; TESBoundObject* objectReference; };
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
    TESObjectCELL* pParentCell;
public:
    OBJ_REFR data;
};

class TESContainer {
public:
    static bool ContainerCanHoldForm(const TESForm* form);
    static bool ContainerCanHoldType(ENUM_FORM_ID type);
};

// src: PC_PDB_2019 0x14014f2a0
bool TESContainer::ContainerCanHoldForm(const TESForm* form)
{
    bool canHold = false;
    if (form) {
        if (const TESObjectREFR* reference = form->AsReference())
            canHold = ContainerCanHoldForm(reference->data.objectReference);
        else if (form->GetFormType() == kLIGH)
            canHold = (static_cast<const TESObjectLIGH*>(form)->data.flags & OBJ_LIGH::kCanCarry) != 0;
        else if (form->GetFormType() == kPROJ)
            canHold = (static_cast<const BGSProjectile*>(form)->Data.flags & BGSProjectileData::kCanBePickedUp) != 0;
        else
            canHold = ContainerCanHoldType(form->GetFormType());
    }
    return canHold;
}
}   // namespace f4m_14014f2a0

// @f4 0x14014f800
// ContainerObject::`scalar deleting destructor'
namespace f4m_14014f810 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* ContainerItemExtra_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

Object* ContainerObject_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value5 = apArg1->m10;
    if (apArg1->m10 != 0)
    {
        void* value = apArg1->m10;
        ContainerItemExtra_dtor(apArg1->m10, apArg2);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value, 0);
        value5 = value;
    }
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
}   // namespace f4m_14014f810

// @f4 0x1429abbe0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429abbf0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429abbf0

// @f4 0x1429abc10
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429abc20 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429abc20

// @f4 0x1429abc50
// `anonymous namespace'::`dynamic initializer for 'ClipboardContainer''   tescontainer.cpp:53
namespace f4m_1429abc60 {
void destroy_ClipboardContainer();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_1436d6740 is statically initialised with the TESContainer vtable)
// Registers the exit-time destructor of that TESContainer object.
int RegisterExitDestructor_TESContainer()
{
    return atexit_f(destroy_ClipboardContainer);
}
}   // namespace f4m_1429abc60

// @f4 0x142b57aa0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b57ab0 {
class BSHandleRefObject142b57ab0 {
public:
    virtual ~BSHandleRefObject142b57ab0();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot142b57ab0 {
    BSHandleRefObject142b57ab0* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot142b57ab0 DAT_1438cd038[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable_142b57ab0()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot142b57ab0* slot = DAT_1438cd038 + objectHandleSlotCount;
    do {
        BSHandleRefObject142b57ab0* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace f4m_142b57ab0

// @f4 0x142b57b30
// `anonymous namespace'::`dynamic atexit destructor for 'ClipboardContainer''
namespace f4m_142b57b40 {
extern void* DAT_1436d6740;
extern void* DAT_142c58fc8[];
extern void* DAT_142c4bf38[];
void TESContainer_FreeObjectList(void* apThis);

void destroy_ClipboardContainer()
{
	DAT_1436d6740 = DAT_142c58fc8;
	TESContainer_FreeObjectList(&DAT_1436d6740);
	DAT_1436d6740 = DAT_142c4bf38;
}
}   // namespace f4m_142b57b40
