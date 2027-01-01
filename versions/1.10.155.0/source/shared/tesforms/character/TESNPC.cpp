#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <float.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <type_traits>
#include <stddef.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include <emmintrin.h>
#include <intrin.h>
#include "BSScrapArray.h"
#include "NiExtraData.h"
#include "BSSpinLock.h"
#include <atomic>
#include <cstdint>
#include "Setting.h"
#include <stdlib.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1405ae4b0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405ae4c0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405ae4c0

// @f4 0x1405ae500
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405ae510 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405ae510

// @f4 0x1405ae570
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1405ae580 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1405ae580

// @f4 0x1405ae5d0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1405ae5e0 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_1405ae5e0

// @f4 0x1405ae610
// NPCUtils::GetFemaleKeyword   tesnpc.cpp:180
namespace f4m_1405ae620 {
extern char* DAT_1459dad28;

char* NPCUtils_GetFemaleKeyword()
{
	char* pObject = DAT_1459dad28;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}
}   // namespace f4m_1405ae620

// @f4 0x1405ae630
// HeadPart::HideShowHair   tesnpc.cpp:220
namespace f4m_1405ae640 {
extern "C" uint32_t BSGeometrySegmentData_GetNumSegments(void* self);
extern "C" uint32_t BSGeometrySegmentData_GetSubSegmentIndex(void* self, uint32_t a, uint32_t b);
extern "C" void BSGeometrySegmentData_DisableSegment(void* self, uint32_t a, uint32_t b, uint32_t c);
extern "C" void BSGeometrySegmentData_EnableSegment(void* self, uint32_t a, uint32_t b, uint32_t c);

extern "C" void HeadPart_HideShowHair(void* self, uint32_t index, uint8_t flag)
{
    if (self == nullptr) {
        return;
    }
    void** vtbl = *reinterpret_cast<void***>(self);
    void* r = reinterpret_cast<void*(*)(void*)>(vtbl[8])(self);
    if (r == nullptr) {
        return;
    }
    void** vtbl2 = *reinterpret_cast<void***>(self);
    void* obj = reinterpret_cast<void*(*)(void*)>(vtbl2[8])(self);
    void** objVtbl = *reinterpret_cast<void***>(obj);
    void* list = reinterpret_cast<void*(*)(void*)>(objVtbl[0x3b])(obj);
    bool found = false;
    if (list != nullptr) {
        uint32_t limit = index + 0x1e;
        uint32_t i = 0;
        if (BSGeometrySegmentData_GetNumSegments(list) != 0) {
            do {
                uint32_t v = BSGeometrySegmentData_GetSubSegmentIndex(list, i, limit);
                if (v != 0xFFU) {
                    found = true;
                    if (flag != 0) {
                        BSGeometrySegmentData_DisableSegment(list, i, v, 0);
                    } else {
                        BSGeometrySegmentData_EnableSegment(list, i, v, 0);
                    }
                }
                ++i;
            } while (i < BSGeometrySegmentData_GetNumSegments(list));
        }
    }
    if (!found) {
        void** vtbl3 = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl3[0x2d])(self, flag);
    }
}
}   // namespace f4m_1405ae640

// @f4 0x1405ae720
// HeadPart::HideHeadPartFunctor::operator()   tesnpc.cpp:251
namespace f4m_1405ae730 {
struct SceneObject;
struct MaterialNode;

struct FixedString
{
    const void* entry;
};

struct MaterialChildren
{
    MaterialNode** entries;
    uint32_t capacity;
};

struct MaterialChildArray
{
    MaterialChildren storage;
    uint32_t count;

    MaterialNode** GetIterator(uint32_t index) const
    {
        MaterialNode** entry = 0;
        if (count != 0)
            entry = storage.entries + index;
        return entry;
    }
};

struct MaterialNode
{
    const MaterialChildArray& Children() const
    {
        const size_t childrenOffset = 0x78;
        return *reinterpret_cast<const MaterialChildArray*>(
            reinterpret_cast<const uint8_t*>(this) + childrenOffset);
    }

    const FixedString& TargetName() const
    {
        const size_t targetNameOffset = 0x170;
        return *reinterpret_cast<const FixedString*>(
            reinterpret_cast<const uint8_t*>(this) + targetNameOffset);
    }
};

SceneObject* BSUtilities_GetObjectByName(SceneObject* root, const FixedString& name, bool allowFallback, bool searchRoot);
void HeadPart_HideShowHair(SceneObject* target, uint32_t materialIndex, bool enable);

struct MaterialVisitor
{
    SceneObject* root;
    uint32_t materialIndex;
    bool enable;

    int HeadPart_HideHeadPartFunctor_op_call(MaterialNode* node);
};

int MaterialVisitor::HeadPart_HideHeadPartFunctor_op_call(MaterialNode* node)
{
    if (node)
    {
        SceneObject* target = BSUtilities_GetObjectByName(root, node->TargetName(), true, true);
        HeadPart_HideShowHair(target, materialIndex, enable);

        MaterialVisitor visitor = { root, materialIndex, enable };
        MaterialNode** child = node->Children().GetIterator(0);
        MaterialNode** end = node->Children().GetIterator(node->Children().count);
        while (child != end)
        {
            if (visitor.HeadPart_HideHeadPartFunctor_op_call(*child) != 1)
                break;
            ++child;
        }
    }
    return 1;
}
}   // namespace f4m_1405ae730

// @f4 0x1405aea10
// TESNPC::~TESNPC   tesnpc.cpp:583
namespace f4m_1405aea20 {
struct TESNPC;
extern BSSimpleList<TESNPC*> TESNPC_CharGenPresetFaceList;
void BSSimpleList_RemoveAll(BSSimpleList<TESNPC*>*,bool,bool);
struct MemoryManager{void MemoryManager_UpdateInitState(unsigned*);void MemoryManager_Deallocate(void*,bool);};extern MemoryManager DAT_1438cc980;extern unsigned DAT_1438cce00;
inline void FreeNode(BSSimpleList<TESNPC*>* node){BSSimpleList_RemoveAll(node,false,false);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.MemoryManager_Deallocate(node,false);}
struct EventSource{void BSTEventSource_UnregisterSink(void*);};struct MenuManager{unsigned long long unk00,unk08,unk10;EventSource source;};extern MenuManager* DAT_1458d0898;
void BSFixedStringCS_dtor(void*);void BGSAttachParentArray_dtor(void*);void BGSOverridePackCollection_dtor(void*);
extern void* DAT_142cb9de8[];
extern void* DAT_142cba148[];
extern void* DAT_142cba1a8[];
extern void* DAT_142cba1e8[];
extern void* DAT_142cba228[];
extern void* DAT_142cba268[];
extern void* DAT_142cba2b8[];
extern void* DAT_142cba318[];
extern void* DAT_142cba358[];
extern void* DAT_142cba398[];
extern void* DAT_142cba3e0[];
extern void* DAT_142cba408[];
extern void* DAT_142cba448[];
extern void* DAT_142cba488[];
extern void* DAT_142cba4c8[];
extern void* DAT_142cba518[];
extern void* DAT_142cba558[];
extern void* DAT_142cba598[];
extern void* DAT_142cba5d8[];
extern void* DAT_142cb9d28[];
extern void* DAT_142c4bf38[];
// src: PC_PDB_2019 0x1405aea20
struct TESNPC{
void** field0;
unsigned long long field8;
unsigned long long field10;
unsigned long long field18;
unsigned long long field20;
unsigned long long field28;
unsigned long long field30;
unsigned long long field38;
unsigned long long field40;
unsigned long long field48;
unsigned long long field50;
unsigned long long field58;
unsigned long long field60;
void** field68;
unsigned flags70,unk74;
unsigned long long field78;
unsigned long long field80;
unsigned long long field88;
unsigned long long field90;
unsigned long long field98;
unsigned long long fielda0;
unsigned long long fielda8;
unsigned long long fieldb0;
unsigned long long fieldb8;
unsigned long long fieldc0;
unsigned long long fieldc8;
void** fieldd0;
unsigned long long fieldd8;
unsigned long long fielde0;
void** fielde8;
unsigned long long fieldf0;
void** fieldf8;
unsigned long long field100;
unsigned long long field108;
unsigned long long field110;
unsigned long long field118;
void** field120;
unsigned long long field128;
void** field130;
void** field138;
unsigned long long field140;
void** field148;
unsigned long long field150;
void** field158;
void** field160;
unsigned long long field168;
unsigned long long field170;
void** field178;
unsigned long long field180;
void** field188;
unsigned long long field190;
unsigned long long field198;
void** field1a0;
unsigned long long field1a8;
void** field1b0;
unsigned long long field1b8;
void** field1c0;
unsigned long long field1c8;
unsigned long long field1d0;
unsigned long long field1d8;
unsigned long long field1e0;
unsigned long long field1e8;
unsigned long long field1f0;
void** field1f8;
unsigned long long field200;
void** field208;
unsigned long long field210;
void** field218;
unsigned long long field220;
unsigned long long field228;
unsigned long long field230;
unsigned long long field238;
unsigned long long field240;
unsigned long long field248;
unsigned long long field250;
unsigned long long field258;
unsigned long long field260;
unsigned long long field268;
unsigned long long field270;
unsigned long long field278;
unsigned long long field280;
unsigned long long field288;
unsigned long long field290;
unsigned long long field298;
bool IsListed()const{return (flags70>>2)&1;}void TESNPC_ClearData();void TESActorBase_dtor();void TESNPC_dtor();};
void TESNPC::TESNPC_dtor(){
field0=DAT_142cb9de8;
field68=DAT_142cba148;
fieldd0=DAT_142cba1a8;
fielde8=DAT_142cba1e8;
fieldf8=DAT_142cba228;
field120=DAT_142cba268;
field130=DAT_142cba2b8;
field138=DAT_142cba318;
field148=DAT_142cba358;
field158=DAT_142cba398;
field160=DAT_142cba3e0;
field178=DAT_142cba408;
field188=DAT_142cba448;
field1a0=DAT_142cba488;
field1b0=DAT_142cba4c8;
field1c0=DAT_142cba518;
field1f8=DAT_142cba558;
field208=DAT_142cba598;
field218=DAT_142cba5d8;
TESNPC_ClearData();
if(IsListed()){BSSimpleList<TESNPC*>* next=TESNPC_CharGenPresetFaceList.m_pkNext;if(next||TESNPC_CharGenPresetFaceList.m_item){BSSimpleList<TESNPC*>* current=&TESNPC_CharGenPresetFaceList;BSSimpleList<TESNPC*>* previous=current;while(current){if(current->m_item==this)break;previous=current;current=current->m_pkNext;}if(current){if(current==&TESNPC_CharGenPresetFaceList){if(next){TESNPC_CharGenPresetFaceList.m_pkNext=next->m_pkNext;TESNPC_CharGenPresetFaceList.m_item=next->m_item;next->m_pkNext=0;BSSimpleList_RemoveAll(next,false,false);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.MemoryManager_Deallocate(next,false);}else TESNPC_CharGenPresetFaceList.m_item=0;}else{previous->m_pkNext=current->m_pkNext;current->m_pkNext=0;BSSimpleList_RemoveAll(current,false,false);if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.MemoryManager_Deallocate(current,false);}}}}
if(DAT_1458d0898)DAT_1458d0898->source.BSTEventSource_UnregisterSink(&field218);
BSFixedStringCS_dtor(&field298);BGSAttachParentArray_dtor(&field220);field218=DAT_142cb9d28;field208=DAT_142c4bf38;field1f8=DAT_142c4bf38;BGSOverridePackCollection_dtor(&field1c0);field1b0=DAT_142c4bf38;TESActorBase_dtor();
}
}   // namespace f4m_1405aea20

// @f4 0x1405b0e90
// TESNPC::Copy   tesnpc.cpp:2724
namespace f4m_1405b0ea0 {
// A form component that copies itself from another form's.
class FormComponent30
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void CopyData(const void* data, void* owner);
};

// The component a form returns for a four-character type code.
class TypedFormComponent
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void CopyFrom(const TypedFormComponent* other);
};

class FormComponent220
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void CopyFrom(const FormComponent220* other, void* owner);
};

struct HeapManager_1405b0ea0
{
    void* unk00;
};

// An array of entries this form owns while bit 8 of its flags is set.
struct OwnedEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase items;                  // 0x10
};

struct ExtraStatRecord;

// The actor-base form whose components and settings are copied.
class ActorBaseForm
{
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn0a();
    virtual void vfn0b();
    virtual void vfn0c();
    virtual void vfn0d();
    virtual void vfn0e();
    virtual void vfn0f();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn1a();
    virtual void vfn1b();
    virtual void vfn1c();
    virtual void vfn1d();
    virtual void vfn1e();
    virtual void vfn1f();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn2a();
    virtual void vfn2b();
    virtual void vfn2c();
    virtual void vfn2d();
    virtual void vfn2e();
    virtual void vfn2f();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn3a();
    virtual void vfn3b();
    virtual void vfn3c();
    virtual void vfn3d();
    virtual void vfn3e();
    virtual void vfn3f();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual const void* GetComponentData68() const;
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn4a();
    virtual void vfn4b();
    virtual void vfn4c();
    virtual void vfn4d();
    virtual void vfn4e();
    virtual void vfn4f();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void vfn57();
    virtual void vfn58();
    virtual void vfn59();
    virtual void vfn5a();
    virtual void vfn5b();
    virtual void vfn5c();
    virtual void vfn5d();
    virtual void vfn5e();
    virtual void vfn5f();
    virtual void vfn60();
    virtual void vfn61();
    virtual void vfn62();
    virtual void vfn63();
    virtual void vfn64();
    virtual void vfn65();
    virtual void vfn66();
    virtual void vfn67();
    virtual void* GetLinkedData();
    virtual void SetLinkedData(void* data);

    uint8_t unk008[0x1a - 0x08];
    uint8_t typeCode;                    // 0x1a
    uint8_t unk01b[0x30 - 0x1b];
    FormComponent30 component30;         // 0x30
    uint8_t unk038[0x68 - 0x38];
    uint64_t component68;                // 0x68
    uint32_t flags;                      // 0x70
    uint8_t unk074[0xe8 - 0x74];
    uint8_t componentE8[0x10];           // 0xe8
    uint8_t componentF8[0x28];           // 0xf8
    uint8_t component120[0x18];          // 0x120
    uint8_t component138[0x10];          // 0x138
    uint8_t component148[0x10];          // 0x148
    uint8_t component158[0x20];          // 0x158
    uint8_t component178[0x10];          // 0x178
    uint8_t component188[0x18];          // 0x188
    uint8_t component1A0[0x10];          // 0x1a0
    uint8_t component1B0[0x10];          // 0x1b0
    uint8_t component1C0[0x38];          // 0x1c0
    uint8_t component1F8[0x10];          // 0x1f8
    uint8_t component208[0x18];          // 0x208
    FormComponent220 component220;       // 0x220
    uint8_t unk228[0x238 - 0x228];
    void* unk238;                        // 0x238
    void* unk240;                        // 0x240
    uint8_t unk248[0x250 - 0x248];
    void* unk250;                        // 0x250
    uint8_t unk258[0x278 - 0x258];
    uint32_t unk278;                     // 0x278
    uint32_t unk27c;                     // 0x27c
    uint32_t unk280;                     // 0x280
    uint32_t unk284;                     // 0x284
    uint32_t unk288;                     // 0x288
    uint8_t unk28c[0x290 - 0x28c];
    void* entries;                       // 0x290, an OwnedEntryArray* while bit 8 of flags is set
    uint8_t name298[0x08];               // 0x298
    void* unk2a0;                        // 0x2a0
    void* unk2a8;                        // 0x2a8
    void* unk2b0;                        // 0x2b0
    void* unk2b8;                        // 0x2b8
    void* unk2c0;                        // 0x2c0
    void* unk2c8;                        // 0x2c8
    uint8_t unk2d0[0x2d8 - 0x2d0];
    ExtraStatRecord* statRecord;         // 0x2d8
    uint8_t unk2e0[0x2e9 - 0x2e0];
    bool unk2e9;                         // 0x2e9

    bool OwnsEntries() const
    {
        return (flags >> 8) & 1;
    }

    OwnedEntryArray* OwnedEntries() const
    {
        return OwnsEntries() ? static_cast<OwnedEntryArray*>(entries) : NULL;
    }

    void* SharedEntries() const
    {
        return OwnsEntries() ? NULL : entries;
    }
};

extern HeapManager_1405b0ea0 DAT_1438cc980;
extern int DAT_1438cce00;

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void MemoryManager_UpdateInitState(HeapManager_1405b0ea0* manager, int* state);
void MemoryManager_Deallocate(HeapManager_1405b0ea0* manager, void* object, bool aligned);
void* MemoryManager_Allocate(HeapManager_1405b0ea0* manager, size_t size, uint32_t alignment, bool aligned);

void TESAIForm_CopyComponent(void* component, const void* source);
void TESSpellList_CopyComponent(void* component, const void* source);
void TESRaceForm_CopyComponent(void* component, const void* source);
void TESActorBaseData_CopyComponent(void* component, const void* source);
void TESFullName_CopyComponent(void* component, const void* source);
TypedFormComponent* TESForm_GetFormComponent(ActorBaseForm* form, uint32_t type);
void BGSDestructibleObjectForm_CopyComponent(void* component, const void* source);
void BGSKeywordForm_CopyComponent(void* component, const void* source);
void BGSAttackDataForm_CopyComponent(void* component, const void* source);
void BGSOverridePackCollection_CopyComponent(void* component, const void* source);
void BGSPerkRankArray_CopyComponent(void* component, const void* source);
void BGSPropertySheet_CopyComponent(void* component, const void* source, ActorBaseForm* owner);
void BGSNativeTerminalForm_CopyComponent(void* component, const void* source);
void BGSSkinForm_CopyComponent(void* component, const void* source);
void BGSForcedLocRefType_CopyComponent(void* component, const void* source, ActorBaseForm* owner);
void BSFixedStringCS_op_assign(void* name, const void* source);
void TESNPC_CopyHeadData(ActorBaseForm* form, ActorBaseForm* source, bool copyAll);
void* TESNPC_GetOrCreateCreatureSounds(ActorBaseForm* form);
void CreatureSounds_Copy(void* entries, OwnedEntryArray* source);
void TESNPC_SetSoundCreature(ActorBaseForm* form, void* entries);
ExtraStatRecord* BSTArray_ctor(void* memory, uint32_t count);
void BSTArray_AddN(ExtraStatRecord* record, const float* value, uint32_t count);
void BSTArray_CopyTo(const ExtraStatRecord* source, ExtraStatRecord* record);
void BSTArray_scalar_deleting_destructor(ExtraStatRecord* record, uint32_t flags);
float TESNPC_GetFacialBoneMorphIntensity(ActorBaseForm* form);
void TESNPC_SetFacialBoneMorphIntensity(ActorBaseForm* form, float value);

// Copies another actor-base form's components and settings into this one.
void TESNPC_Copy(ActorBaseForm* form, ActorBaseForm* source)
{
    if (source->typeCode != 0x2d)
        return;

    if (OwnedEntryArray* owned = form->OwnedEntries())
    {
        if (owned->data != NULL)
        {
            owned->Deallocate();
            owned->items.size = 0;
        }
        BSTArrayBase_dtor(&owned->items);
        BSTArrayHeapAllocator_dtor(owned);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, owned, false);
    }
    form->entries = NULL;

    TESAIForm_CopyComponent(form->componentF8, source->componentF8);
    TESSpellList_CopyComponent(form->componentE8, source->componentE8);
    TESRaceForm_CopyComponent(form->component1B0, source->component1B0);
    TESActorBaseData_CopyComponent(&form->component68, &source->component68);
    TESFullName_CopyComponent(form->component120, source->component120);
    TypedFormComponent* target = TESForm_GetFormComponent(form, 'TNCC');
    const TypedFormComponent* from = TESForm_GetFormComponent(source, 'TNCC');
    target->CopyFrom(from);
    BGSDestructibleObjectForm_CopyComponent(form->component138, source->component138);
    BGSKeywordForm_CopyComponent(form->component158, source->component158);
    BGSAttackDataForm_CopyComponent(form->component178, source->component178);
    BGSOverridePackCollection_CopyComponent(form->component1C0, source->component1C0);
    BGSPerkRankArray_CopyComponent(form->component188, source->component188);
    BGSPropertySheet_CopyComponent(form->component1A0, source->component1A0, form);
    BGSNativeTerminalForm_CopyComponent(form->component208, source->component208);
    BGSSkinForm_CopyComponent(form->component148, source->component148);
    form->component30.CopyData(source->GetComponentData68(), form);
    form->component220.CopyFrom(&source->component220, form);
    BGSForcedLocRefType_CopyComponent(form->component1F8, source->component1F8, form);
    form->unk238 = source->unk238;
    BSFixedStringCS_op_assign(form->name298, source->name298);
    form->unk240 = source->unk240;
    form->unk2b0 = source->unk2b0;
    form->unk2b8 = source->unk2b8;
    form->unk2c0 = source->unk2c0;
    form->SetLinkedData(source->GetLinkedData());
    form->unk2c8 = source->unk2c8;
    TESNPC_CopyHeadData(form, source, true);
    form->unk2a8 = source->unk2a8;
    form->unk284 = source->unk284;
    form->unk288 = source->unk288;
    form->unk278 = source->unk278;
    form->unk27c = source->unk27c;
    form->unk280 = source->unk280;

    if (source->OwnedEntries() != NULL)
    {
        void* entries = TESNPC_GetOrCreateCreatureSounds(form);
        CreatureSounds_Copy(entries, source->OwnedEntries());
    }
    else
        TESNPC_SetSoundCreature(form, source->SharedEntries());

    form->unk2e9 = source->unk2e9;
    form->unk250 = source->unk250;
    form->unk2a0 = source->unk2a0;

    if (source->statRecord != NULL)
    {
        if (form->statRecord == NULL)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false);
            ExtraStatRecord* record = memory != NULL ? BSTArray_ctor(memory, 5) : NULL;
            form->statRecord = record;
            const float zero = 0.0f;
            BSTArray_AddN(record, &zero, 5);
        }
        BSTArray_CopyTo(source->statRecord, form->statRecord);
    }
    else if (form->statRecord != NULL)
    {
        BSTArray_scalar_deleting_destructor(form->statRecord, 1);
        form->statRecord = NULL;
    }

    TESNPC_SetFacialBoneMorphIntensity(form, TESNPC_GetFacialBoneMorphIntensity(source));
}
}   // namespace f4m_1405b0ea0

// @f4 0x1405b1800
// TESNPC::ScaleFaceBones   tesnpc.cpp:6742
namespace f4m_1405b1810 {
struct Object;
struct Target;

// Captures by reference.  src: reasoned name
struct Pack {
    Object* object;
    bool* flag;
};

void BSVisit_TraverseScenegraphNodes(Target* target, Pack* pack);

// Runs the worker on the target with the object and flag.
void TESNPC_ScaleFaceBones(Object* object, Target* target, bool flag)
{
    Pack pack = { object, &flag };
    BSVisit_TraverseScenegraphNodes(target, &pack);
}
}   // namespace f4m_1405b1810

// @f4 0x1405b1840
// TESNPC::ScaleFaceBones   tesnpc.cpp:6756
namespace f4m_1405b1850 {
class NiAVObject : public NiObject
{
public:
    BSFixedString m_kName;
};

const char* BSstristr(const char* apStr, const char* apSubStr);

template <class T, class TAllocator = BSTArrayHeapAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator() : m_pCurr(0) {}
        explicit const_iterator(const T* apCurr) : m_pCurr(apCurr) {}
        const T& operator*() const { return *m_pCurr; }
        const_iterator& operator++() { ++m_pCurr; return *this; }
        bool operator!=(const const_iterator& arOther) const { return m_pCurr != arOther.m_pCurr; }
        const T* m_pCurr;
    };

    const_iterator begin() const
    {
        return const_iterator(this->size == 0 ? 0 : static_cast<const T*>(this->data));
    }

    const_iterator end() const
    {
        return const_iterator(this->size == 0 ? 0 : static_cast<const T*>(this->data) + this->size);
    }
};

namespace BSSkin
{
    class Instance : public NiObject
    {
    public:
        BSTArray<const NiAVObject*, BSTArrayHeapAllocator> BoneA;
    };
}

class TESNPC
{
public:
    void ScaleFaceBones(BSSkin::Instance* apSkin) const;

private:
    void MorphFaceBone(NiAVObject* apBone, bool abScale) const;
};

extern "C" const char DAT_142cbb030[];

// src: PC_PDB_2019 0x1405b1850
void TESNPC::ScaleFaceBones(BSSkin::Instance* apSkin) const
{
    for (const NiAVObject* pBone : apSkin->BoneA)
    {
        if (pBone)
        {
            const char* pName = pBone->m_kName.QString();
            if (pName && BSstristr(pName, DAT_142cbb030) == pName)
                MorphFaceBone(const_cast<NiAVObject*>(pBone), true);
        }
    }
}
}   // namespace f4m_1405b1850

// @f4 0x1405b2980
// TESNPC::InstanceData::PostAttach3D   tesnpc.cpp:7449
namespace f4m_1405b2990 {
struct Object_1405b2990
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void* unk20();
};

struct Form_1405b2990
{
    uint8_t unk00[0x1a];
    uint8_t type;                 
    uint8_t unk1b[0x418 - 0x1b];
    void* unk418;                 
};

void TBO_InstanceData_PostAttach3D(void* a, void* b, void* c);
void NiNode_ForEachChild(void* target, void** handle);

void TESNPC_InstanceData_PostAttach3D(void* a, Object_1405b2990* obj, Form_1405b2990* form)
{
    TBO_InstanceData_PostAttach3D(a, obj, form);

    if (obj == 0)
        return;

    void* result = obj->unk20();
    if (result == 0)
        return;

    void* value = 0;
    if (form != 0)
    {
        Form_1405b2990* selected = (form->type == 0x41) ? form : 0;
        if (selected != 0)
            value = selected->unk418;
    }

    void* local = value;
    if (local == 0)
        return;

    void* handle = &local;
    NiNode_ForEachChild(result, &handle);
}
}   // namespace f4m_1405b2990

// @f4 0x1405b2a00
// TESNPC::InstanceData::GetKeywordData   tesnpc.cpp:7523
namespace f4m_1405b2a10 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* TESNPC_InstanceData_GetKeywordData(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_1405b2a10

// @f4 0x1405b2a10
// TESNPC::InstanceData::CreateKeywordData   tesnpc.cpp:7529
namespace f4m_1405b2a20 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void* BGSKeywordForm_ctor(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_140331240_Struct {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

extern "C" void TESNPC_InstanceData_CreateKeywordData(FUN_140331240_Struct* self)
{
    void** vtbl = reinterpret_cast<void**>(self->vtable);
    typedef void (*VFunc)(void*);
    VFunc func = reinterpret_cast<VFunc>(vtbl[2]);
    func(self);

    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
    if (mem != nullptr) {
        self->unk28 = BGSKeywordForm_ctor(mem);
    } else {
        self->unk28 = nullptr;
    }
}
}   // namespace f4m_1405b2a20

// @f4 0x1405b2a80
// TESNPC::InstanceData::DeleteKeywordData   tesnpc.cpp:7536
namespace f4m_1405b2a90 {
class NPCInstanceExtra {
public:
  virtual ~NPCInstanceExtra();
};
// src: RTTI for TESNPC::InstanceData, reasoned owned extra-data cleanup.
void ClearNPCInstanceExtra(void *instance) {
  NPCInstanceExtra **extra = reinterpret_cast<NPCInstanceExtra **>(
      static_cast<uint8_t *>(instance) + 0x28);
  if (*extra)
    delete *extra;
  *extra = 0;
}
}   // namespace f4m_1405b2a90

// @f4 0x1405b2ab0
// TESNPC::InstanceData::GetEnchantmentArray   tesnpc.cpp:7544
namespace f4m_1405b2ac0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* TESNPC_InstanceData_GetEnchantmentArray(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_1405b2ac0

// @f4 0x1405b2ac0
// TESNPC::InstanceData::CreateEnchantmentArray   tesnpc.cpp:7550
namespace f4m_1405b2ad0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_1405b2ad0 {
    uint8_t unk00[0x18];
    void* field18;
};

extern "C" void TESNPC_InstanceData_CreateEnchantmentArray(Cls_1405b2ad0* self)
{
    void** vtable = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(Cls_1405b2ad0*)>(vtable[8])(self);
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false);
    if (mem != nullptr) {
        BSTArrayHeapAllocator_ctor(mem);
        BSTArrayBase_ctor(static_cast<uint8_t*>(mem) + 0x10);
        self->field18 = mem;
    } else {
        self->field18 = nullptr;
    }
}
}   // namespace f4m_1405b2ad0

// @f4 0x1405b2b50
// TESNPC::InstanceData::DeleteEnchantmentArray   tesnpc.cpp:7557
namespace f4m_1405b2b60 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class Array_1405b2b60 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~Array_1405b2b60() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder_1405b2b60
{
public:
    void TESNPC_InstanceData_DeleteEnchantmentArray();

    char pad[0x18];
    Array_1405b2b60* items;     // 0x18
};

void Holder_1405b2b60::TESNPC_InstanceData_DeleteEnchantmentArray()
{
    Array_1405b2b60* array = items;
    if (array)
    {
        array->~Array_1405b2b60();
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, array, false);
    }
    items = 0;
}
}   // namespace f4m_1405b2b60

// @f4 0x1405b2bf0
// TESNPC::InstanceData::GetMaterialSwapArray   tesnpc.cpp:7565
namespace f4m_1405b2c00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* TESNPC_InstanceData_GetMaterialSwapArray(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1405b2c00

// @f4 0x1405b2c00
// TESNPC::InstanceData::CreateMaterialSwapArray   tesnpc.cpp:7571
namespace f4m_1405b2c10 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool a);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_1405b2c10 {
    uint8_t unk00[0x20];
    void* unk20;
};

extern "C" void TESNPC_InstanceData_CreateMaterialSwapArray(Cls_1405b2c10* self)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*)>(vtbl[0xb])(self);
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, false);
    if (mem != nullptr) {
        BSTArrayHeapAllocator_ctor(mem);
        BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(mem) + 0x10);
        self->unk20 = mem;
        return;
    }
    self->unk20 = nullptr;
}
}   // namespace f4m_1405b2c10

// @f4 0x1405b2c90
// TESNPC::InstanceData::DeleteMaterialSwapArray   tesnpc.cpp:7578
namespace f4m_1405b2ca0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
};

struct Holder {
    uint8_t pad0[0x20];
    BSTPointerArray* array;
};

void TESNPC_InstanceData_DeleteMaterialSwapArray(Holder* holder)
{
    BSTPointerArray* arr = holder->array;
    if (arr != nullptr)
    {
        if (arr->data != nullptr)
        {
            arr->Deallocate();
            arr->size = 0;
        }
        BSTArrayBase_dtor((uint8_t*)arr + 0x10);
        BSTArrayHeapAllocator_dtor(arr);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, arr, 0);
        holder->array = nullptr;
    }
    else
    {
        holder->array = nullptr;
    }
}
}   // namespace f4m_1405b2ca0

// @f4 0x1405b2d30
// TESNPC::InstanceData::GetColorRemappingIndex   tesnpc.cpp:7586
namespace f4m_1405b2d40 {
// src: reasoned name - one instance's data block whose scale field this accessor returns.
class InstanceDataBlock
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    float unk30;
};

float TESNPC_InstanceData_GetColorRemappingIndex(InstanceDataBlock* instance)
{
    return instance->unk30;
}
}   // namespace f4m_1405b2d40

// @f4 0x1405b2d40
// TESNPC::CreateInstanceData   tesnpcbridge.cxx:137
namespace f4m_1405b2d50 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() throw() : uiRefCount(0) {}
    uint32_t uiRefCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    TBO_InstanceData() throw() {}
    virtual ~TBO_InstanceData();
};

class TESNPC
{
public:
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
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual TBO_InstanceData* CreateInstanceData(const TBO_InstanceData* apCopyFrom) const;

    char pad8[0x74 - 8];
    uint16_t wField74;

    class InstanceData : public TBO_InstanceData
    {
    public:
        InstanceData(const TESNPC* npc) throw() : p0(0), p1(0), p2(0), p3(0), fMax(FLT_MAX), wValue(npc->wField74) {}
        virtual ~InstanceData();
        const InstanceData& operator=(const InstanceData& other);

        static void* operator new(size_t size) throw()
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
        }

        void* p0;
        void* p1;
        void* p2;
        void* p3;
        float fMax;
        uint16_t wValue;
    };
};

// src: PC_PDB_2019 0x1405b2d50
TBO_InstanceData* TESNPC::CreateInstanceData(const TBO_InstanceData* apCopyFrom) const
{
    InstanceData* data = new InstanceData(this);
    if (apCopyFrom)
        *data = *(const InstanceData*)apCopyFrom;
    return data;
}
}   // namespace f4m_1405b2d50

// @f4 0x1405b2df0
// TESNPC::HasKeyword   tesnpc.cpp:7288
namespace f4m_1405b2e00 {
// addr: 0x1405b2e00
// src: reasoned name -- TESNPC::HasKeyword, PC_PDB_2019 0x1405b2e00

extern "C" bool BGSKeywordForm_HasKeyword(const void* self, const void* kw, const void* data);
extern "C" int TESActorBase_GetSex(void* npc);
extern "C" void* DAT_1459dad28;

struct TemplateData_1405b2e00 { char pad[0x1d8]; unsigned int flags; };
struct KeywordForm_1405b2e00 { char pad[0x58]; TemplateData_1405b2e00* tmpl; };

bool TESNPC_HasKeyword(KeywordForm_1405b2e00* self, const void* kw, const void* data)
{
    bool result = BGSKeywordForm_HasKeyword(self, kw, data);
    if (!result) {
        char* b = (char*)self;
        bool usesTemplate = (bool)((*(unsigned int*)(b - 0x150) >> 3) & 1);
        if (!(usesTemplate && self->tmpl && (bool)((self->tmpl->flags >> 9) & 1))) {
            if (DAT_1459dad28 && DAT_1459dad28 == kw) {
                bool female = (bool)((*(unsigned int*)(b - 0xf0) >> 19) & 1);
                result = (TESActorBase_GetSex(b - 0x160) == 1) == !female;
            }
        }
    }
    return result;
}
}   // namespace f4m_1405b2e00

// @f4 0x1405b2e80
// TESNPC::GetSoundForTag   tesnpc.cpp:7310
namespace f4m_1405b2e90 {
// Looks up an entry in the member container at +0x60 and returns it, or null.
// src: reasoned name
extern "C" void* BGSSoundTagComponent_LookupTag(void* container);

// Dispatches the argument to the object's handler.  src: reasoned name
extern "C" void TESRace_GetSoundForTag(void* object, void* argument);

// The host: an entry table at +0x60 and the handler object at +0x1b8.
// src: reasoned name
struct Host {
    uint8_t m_pad00[0x60];    // 0x000
    uint8_t m_table[0x158];   // 0x060
    void* m_object;           // 0x1b8
};

// Runs the handler stored on the host unless the table already has an entry.
// src: reasoned name
void Host_Dispatch(Host* self, void* argument)
{
    if (BGSSoundTagComponent_LookupTag(self->m_table) != 0)
        return;

    void* object = self->m_object;
    if (!object)
        return;

    TESRace_GetSoundForTag(object, argument);
}
}   // namespace f4m_1405b2e90

// @f4 0x1405b2ed0
// TESNPC::GetModel   tesnpc.cpp:726
namespace f4m_1405b2ee0 {
enum SEX {
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

struct FaceData;
extern const char DAT_142c4bb83[];
const char* TESRace_GetModel(FaceData* data, SEX sex, bool full);

class TESNPC {
public:
    SEX GetSex();
    const char* TESNPC_GetModel(bool full);

    uint8_t unk000[0x1b8];
    FaceData* faceData;
};

// The name from the NPC's face data for its sex, or an empty string.
const char* TESNPC::TESNPC_GetModel(bool full) {
    FaceData* data = faceData;
    if (data) {
        return TESRace_GetModel(data, GetSex(), full);
    }
    return DAT_142c4bb83;
}
}   // namespace f4m_1405b2ee0

// @f4 0x1405b2f20
// TESNPC::GetBehaviorGraphName   tesnpc.cpp:751
namespace f4m_1405b2f30 {
enum SEX { SEX_MALE, SEX_FEMALE };

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString&& other) throw();

    const char* pData;
};

class TESModel
{
public:
    virtual ~TESModel();
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual const char* GetModel();         // slot 7

    char pad08[0x28];
};

class TESRace
{
public:
    char pad00[0x2e8];
    TESModel behaviorGraph[2];      // 0x2e8, stride 0x30
};

class TESNPC
{
public:
    SEX GetSex();
    void GetBehaviorGraphName(BSFixedString& aOutFileName) const;

    char pad00[0x1b8];
    TESRace* pRace;                 // 0x1b8
};

// src: PC_PDB_2019 0x1405b2f30
void TESNPC::GetBehaviorGraphName(BSFixedString& aOutFileName) const
{
    TESRace* race = pRace;
    if (race)
    {
        SEX sex = ((TESNPC*)this)->GetSex();
        aOutFileName = BSFixedString(race->behaviorGraph[sex].GetModel());
    }
}
}   // namespace f4m_1405b2f30

// @f4 0x1405b2f90
// TESNPC::GetRootBehaviorGraphName   tesnpc.cpp:761
namespace f4m_1405b2fa0 {
extern "C" uint32_t TESActorBase_GetSex(void* self);
extern "C" bool TESNPC_GetRootBehaviorGraphName(void* self, uint32_t a, void* b, uint32_t c);

struct Cls_1405b2fa0 {
    uint8_t unk00[0x1b8];
    void* ptr1b8;
};

extern "C" bool TESNPC_GetRootBehaviorGraphName_2(Cls_1405b2fa0* self, void* arg)
{
    void* p = self->ptr1b8;
    if (p != nullptr) {
        uint32_t v = TESActorBase_GetSex(self);
        if (TESNPC_GetRootBehaviorGraphName(p, v, arg, 0)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1405b2fa0

// @f4 0x1405b3190
// TESNPC::GetChargenModelName   tesnpc.cpp:809
namespace f4m_1405b31a0 {
// TESNPC_GetChargenModelName: builds a face-bones model path from a model path by dropping its 4-character
// extension and appending "_female" (when asked) and "_faceBones.nif".

void TESNPC_GetChargenModelName(char* a_out, unsigned int a_size, const char* a_model, bool a_female)
{
    if (a_model) {
        size_t len = strlen(a_model);
        if (len > 4) {
            size_t baseLen = len - 4;
            if (a_size > baseLen) {
                strncpy_s(a_out, baseLen + 1, a_model, baseLen);
                a_out[len - 4] = 0;
                if (a_female) {
                    strcat_s(a_out, a_size, "_female");
                }
                strcat_s(a_out, a_size, "_faceBones.nif");
            }
        }
    }
}
}   // namespace f4m_1405b31a0

// @f4 0x1405b3230
// TESNPC::GetXPValue   tesnpc.cpp:6852
namespace f4m_1405b3240 {
class TESRace {
public:
    unsigned short GetBaseXPValue() const
    {
        // RACE_DATA starts at 0x180; its XP value is at 0x84.
        return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x204);
    }
};

class TESNPC {
public:
    class InstanceData {
    public:
        unsigned short GetXPValueOffset() const
        {
            return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x34);
        }
    };

    short GetXPValue(const InstanceData* instance) const;

private:
    const TESRace* GetFormRace() const
    {
        // TESRaceForm starts at 0x1b0; its race pointer is at 0x08.
        return *reinterpret_cast<TESRace* const*>(reinterpret_cast<const char*>(this) + 0x1b8);
    }

    unsigned short GetXPValueOffset() const
    {
        // TESActorBaseData starts at 0x68; actorData.xpValueOffset is at 0x0c.
        return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x74);
    }
};

// src: PC_PDB_2019 0x1405b3240
short TESNPC::GetXPValue(const InstanceData* instance) const
{
    const TESRace* race = GetFormRace();
    unsigned short raceXP = race ? race->GetBaseXPValue() : 0;
    return static_cast<short>(raceXP + (instance ? instance->GetXPValueOffset() : GetXPValueOffset()));
}
}   // namespace f4m_1405b3240

// @f4 0x1405b36d0
// TESNPC::CopyMorphAndHeadDataFromNPC   tesnpc.cpp:3611
namespace f4m_1405b36e0 {
// addr: 0x1405b36e0
// src: PC_PDB_2019 0x1405b36e0
// src: public symbol name TESNPC::CopyMorphAndHeadDataFromNPC(apSource), copies the morph weight and body morph region values, then the head data

struct NiPoint3_1405b36e0
{
    float x;   // +0x00
    float y;   // +0x04
    float z;   // +0x08
};

// A heap array of floats: the block pointer first, the element count at 0x10.
class FloatArray_1405b36e0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    __forceinline const float& operator[](uint32_t aiIndex) const { return ((const float*)data)[aiIndex]; }
};

class BGSCharacterMorph_1405b36e0
{
public:
    enum BODY_MORPH_REGION_1405b36e0
    {
        BMR_TORSO = 0,
        BMR_COUNT = 5
    };
};



class TESNPC_1405b36e0
{
public:
    void TESNPC_CopyMorphAndHeadDataFromNPC(const TESNPC_1405b36e0* apSource);
    __forceinline float GetBodyMorphRegionValue(BGSCharacterMorph_1405b36e0::BODY_MORPH_REGION_1405b36e0 aeRegion) const
    {
        float fValue = 0.0f;
        if (pMorphRegionSliderValuesA && aeRegion != BGSCharacterMorph_1405b36e0::BMR_COUNT)
            fValue = (*pMorphRegionSliderValuesA)[aeRegion];
        return fValue;
    }
    void TESNPC_SetBodyMorphRegionValue(BGSCharacterMorph_1405b36e0::BODY_MORPH_REGION_1405b36e0 aeRegion, float afValue);
    void TESNPC_CopyHeadData(const TESNPC_1405b36e0* apSource, bool abCopyHeadParts);

    uint64_t m_unk000, m_unk008, m_unk010, m_unk018;
    uint64_t m_unk020, m_unk028, m_unk030, m_unk038;
    uint64_t m_unk040, m_unk048, m_unk050, m_unk058;
    uint64_t m_unk060, m_unk068, m_unk070, m_unk078;
    uint64_t m_unk080, m_unk088, m_unk090, m_unk098;
    uint64_t m_unk0A0, m_unk0A8, m_unk0B0, m_unk0B8;
    uint64_t m_unk0C0, m_unk0C8, m_unk0D0, m_unk0D8;
    uint64_t m_unk0E0, m_unk0E8, m_unk0F0, m_unk0F8;
    uint64_t m_unk100, m_unk108, m_unk110, m_unk118;
    uint64_t m_unk120, m_unk128, m_unk130, m_unk138;
    uint64_t m_unk140, m_unk148, m_unk150, m_unk158;
    uint64_t m_unk160, m_unk168, m_unk170, m_unk178;
    uint64_t m_unk180, m_unk188, m_unk190, m_unk198;
    uint64_t m_unk1A0, m_unk1A8, m_unk1B0, m_unk1B8;
    uint64_t m_unk1C0, m_unk1C8, m_unk1D0, m_unk1D8;
    uint64_t m_unk1E0, m_unk1E8, m_unk1F0, m_unk1F8;
    uint64_t m_unk200, m_unk208, m_unk210, m_unk218;

    uint64_t AttachParents[3];          // +0x220
    uint64_t data;                      // +0x238
    void* pCl;                          // +0x240
    void* pHeadRelatedData;             // +0x248
    void* pGiftFilter;                  // +0x250
    void* pCombatStyle;                 // +0x258
    uint32_t iFileOffset;               // +0x260
    uint32_t unk264;                    // +0x264
    void* pOriginalRace;                // +0x268
    TESNPC_1405b36e0* pFaceNPC;                   // +0x270
    NiPoint3_1405b36e0 MorphWeight;               // +0x278
    float fHeight;                      // +0x284
    float fHeightMax;                   // +0x288
    void* pSoundCreature;               // +0x290
    uint64_t ShortName;                 // +0x298
    void* pFarSkin;                     // +0x2A0
    void* pPowerArmorFurn;              // +0x2A8
    void* pDefOutfit;                   // +0x2B0
    void* pSleepOutfit;                 // +0x2B8
    void* pDefaultPackList;             // +0x2C0
    void* pCrimeFaction;                // +0x2C8
    void* pHeadPartsA;                  // +0x2D0
    FloatArray_1405b36e0* pMorphRegionSliderValuesA;  // +0x2D8
};

void TESNPC_1405b36e0::TESNPC_CopyMorphAndHeadDataFromNPC(const TESNPC_1405b36e0* apSource)
{
    MorphWeight = apSource->MorphWeight;

    for (uint32_t i = 0; i < BGSCharacterMorph_1405b36e0::BMR_COUNT; ++i)
    {
        BGSCharacterMorph_1405b36e0::BODY_MORPH_REGION_1405b36e0 eRegion = (BGSCharacterMorph_1405b36e0::BODY_MORPH_REGION_1405b36e0)i;
        TESNPC_SetBodyMorphRegionValue(eRegion, apSource->GetBodyMorphRegionValue(eRegion));
    }

    TESNPC_CopyHeadData(apSource, false);
}
}   // namespace f4m_1405b36e0

// @f4 0x1405b3760
// TESNPC::GetRootFaceNPC   tesnpc.cpp:3589
namespace f4m_1405b3770 {
struct LinkedNode_1405b3770 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    LinkedNode_1405b3770* next; 
};

LinkedNode_1405b3770* TESNPC_GetRootFaceNPC(LinkedNode_1405b3770* node)
{
    while (node->next != 0)
        node = node->next;
    return node;
}
}   // namespace f4m_1405b3770

// @f4 0x1405b3790
// TESNPC::GetRootFaceNPC   tesnpc.cpp:3600
namespace f4m_1405b37a0 {
struct LinkedNode_1405b37a0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    LinkedNode_1405b37a0* next; 
};

LinkedNode_1405b37a0* TESNPC_GetRootFaceNPC_2(LinkedNode_1405b37a0* node)
{
    while (node->next != 0)
        node = node->next;
    return node;
}
}   // namespace f4m_1405b37a0

// @f4 0x1405b37c0
// TESNPC::ComputeSpectatorOverrideInteruptPackage   tesnpc.cpp:5766
namespace f4m_1405b37d0 {
extern "C" void* ExtraDataList_GetExtraAliasInstanceArray(const void* extraDataList);
extern "C" void* ExtraAliasInstanceArray_FindSpectatorOverrideInteruptPackage(void* extraData, void* ref);
extern "C" void* TESNPC_ComputePackage(void* self, void* ref, void* extra);

extern "C" void* TESNPC_ComputeSpectatorOverrideInteruptPackage(void* self, void* ref)
{
    void* extra = ExtraDataList_GetExtraAliasInstanceArray(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ref) + 0x100));
    if (extra != nullptr) {
        void* result = ExtraAliasInstanceArray_FindSpectatorOverrideInteruptPackage(extra, ref);
        if (result != nullptr) {
            return result;
        }
    }
    return TESNPC_ComputePackage(self, ref, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x1c8));
}
}   // namespace f4m_1405b37d0

// @f4 0x1405b3820
// TESNPC::ComputeCorpseOverrideInteruptPackage   tesnpc.cpp:5779
namespace f4m_1405b3830 {
uint64_t ExtraDataList_GetExtraAliasInstanceArray(uint64_t);
uint64_t ExtraAliasInstanceArray_FindCorpseOverrideInteruptPackage(uint64_t, uint64_t);
void TESNPC_ComputePackage(uint64_t, uint64_t, uint64_t);

void TESNPC_ComputeCorpseOverrideInteruptPackage(int64_t argument1,int64_t argument2)

{
  int64_t value1;
  
  value1 = ExtraDataList_GetExtraAliasInstanceArray((uint64_t)(*(uint64_t *)(argument2 + 0x100)));
  if ((value1 != 0) && (value1 = ExtraAliasInstanceArray_FindCorpseOverrideInteruptPackage((uint64_t)(value1),(uint64_t)(argument2)), value1 != 0)) {
    return;
  }
  TESNPC_ComputePackage((uint64_t)(argument1),(uint64_t)(argument2),(uint64_t)(*(uint64_t *)(argument1 + 0x1d0)));
  return;
}
}   // namespace f4m_1405b3830

// @f4 0x1405b3880
// TESNPC::ComputeGuardWarnOverrideInteruptPackage   tesnpc.cpp:5792
namespace f4m_1405b3890 {
extern "C" void* ExtraDataList_GetExtraAliasInstanceArray(const void* extraDataList);
extern "C" void* ExtraAliasInstanceArray_FindGuardWarnOverrideInteruptPackage(void* extraData, void* ref);
extern "C" void TESNPC_ComputePackage(void* self, void* ref, void* arg);

struct Cls_1405b3890 {
    uint8_t unk00[0x1d8];
    void* unk1d8;
};

extern "C" void TESNPC_ComputeGuardWarnOverrideInteruptPackage(Cls_1405b3890* self, void* ref)
{
    void* extra = ExtraDataList_GetExtraAliasInstanceArray(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ref) + 0x100));
    if (extra != nullptr) {
        if (ExtraAliasInstanceArray_FindGuardWarnOverrideInteruptPackage(extra, ref) != nullptr) {
            return;
        }
    }
    TESNPC_ComputePackage(self, ref, self->unk1d8);
}
}   // namespace f4m_1405b3890

// @f4 0x1405b38e0
// TESNPC::ComputeEnterCombatOverrideInteruptPackage   tesnpc.cpp:5805
namespace f4m_1405b38f0 {
extern "C" void* ExtraDataList_GetExtraAliasInstanceArray(const void* extraDataList);
extern "C" void* ExtraAliasInstanceArray_FindEnterCombatOverrideInteruptPackage(void* extraData, void* obj);
extern "C" void TESNPC_ComputePackage(void* self, void* obj, void* arg);

struct Cls_1405b38f0 {
    uint8_t unk00[0x1e0];
    void* unk1e0;
};

struct Cls_1405b38f0_arg {
    uint8_t unk00[0x100];
    void* unk100;
};

extern "C" void TESNPC_ComputeEnterCombatOverrideInteruptPackage(Cls_1405b38f0* self, Cls_1405b38f0_arg* obj)
{
    void* extra = ExtraDataList_GetExtraAliasInstanceArray(obj->unk100);
    if (extra != nullptr) {
        if (ExtraAliasInstanceArray_FindEnterCombatOverrideInteruptPackage(extra, obj) != nullptr) {
            return;
        }
    }
    TESNPC_ComputePackage(self, obj, self->unk1e0);
}
}   // namespace f4m_1405b38f0

// @f4 0x1405b3940
// TESNPC::ComputeFollowerCommandPackage   tesnpc.cpp:5818
namespace f4m_1405b3950 {
struct Object_1405b3950;

void TESNPC_ComputePackage(Object_1405b3950* object, void* argument, void* member);

struct Object_1405b3950
{
    void TESNPC_ComputeFollowerCommandPackage(void* argument);

    uint8_t unk00[0x1E8];
    void* member; // 0x1E8
};

// Forwards with the member.
void Object_1405b3950::TESNPC_ComputeFollowerCommandPackage(void* argument)
{
    TESNPC_ComputePackage(this, argument, member);
}
}   // namespace f4m_1405b3950

// @f4 0x1405b3960
// TESNPC::ComputePlayerOnElevatorOverridePackage   tesnpc.cpp:5826
namespace f4m_1405b3970 {
struct Object_1405b3970;

void TESNPC_ComputePackage(Object_1405b3970* object, void* argument, void* member);

struct Object_1405b3970
{
    void TESNPC_ComputePlayerOnElevatorOverridePackage(void* argument);

    uint8_t unk00[0x1F0];
    void* member; // 0x1F0
};

// Forwards with the member.
void Object_1405b3970::TESNPC_ComputePlayerOnElevatorOverridePackage(void* argument)
{
    TESNPC_ComputePackage(this, argument, member);
}
}   // namespace f4m_1405b3970

// @f4 0x1405b3a20
// TESNPC::RemoveRelationship   tesnpc.cpp:5548
namespace f4m_1405b3a30 {
struct Target;

struct TargetList {
    Target** data;
    uint64_t capacity;
    uint32_t size;
};

struct Owner {
    uint8_t unk00[0x2f0];
    TargetList* list;
};

void BSTArray_Remove(TargetList* list, uint32_t index, uint32_t count);
void BSTArray_scalar_deleting_destructor_2(TargetList* list, int flags);

void TESNPC_RemoveRelationship(Owner* owner, Target* target)
{
    TargetList* list = owner->list;
    if (list) {
        uint32_t found = 0xFFFFFFFF;
        uint32_t size = list->size;
        for (uint32_t i = 0; i < size && found == 0xFFFFFFFF; ++i) {
            if (list->data[i] == target)
                found = i;
        }
        if (found != 0xFFFFFFFF) {
            BSTArray_Remove(list, found, 1);
            if (owner->list->size == 0) {
                if (owner->list)
                    BSTArray_scalar_deleting_destructor_2(owner->list, 1);
                owner->list = 0;
            }
        }
    }
}
}   // namespace f4m_1405b3a30

// @f4 0x1405b3ab0
// TESNPC::HasAssociationType   tesnpc.cpp:5597
namespace f4m_1405b3ac0 {
class BGSAssociationType;
class TESNPC;

class BGSRelationship {
public:
    // TESForm, not yet present in the shared headers.
    unsigned char formData[0x20];
    TESNPC* pNPC1;
    TESNPC* pNPC2;
    BGSAssociationType* pAssocType;
    unsigned int uiPackedData;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue, SkipChildren };
}

struct FindAssociationType {
    BGSAssociationType* pSearchType;
    bool bFound;

    explicit FindAssociationType(BGSAssociationType* apType)
        : pSearchType(apType), bFound(false) {}

    BSContainer::ForEachResult operator()(const BGSRelationship* apRel) {
        if (apRel && apRel->pAssocType == pSearchType) {
            bFound = true;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

template <class T>
class BSTArrayConstIterator {
protected:
    T* pCurrent;
public:
    explicit BSTArrayConstIterator(T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayConstIterator& rhs) const { return pCurrent != rhs.pCurrent; }
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    explicit BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    T& operator*() const { return *this->pCurrent; }
    BSTArrayIterator& operator++() { ++this->pCurrent; return *this; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(this->data) + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor) {
        for (iterator it = begin(), last = end(); it != last; ++it) {
            BSContainer::ForEachResult result = functor(*it);
            if (result != BSContainer::Continue)
                return result;
        }
        return BSContainer::Continue;
    }
};

class TESNPC {
public:
    unsigned char npcDataBeforeRelationships[0x2f0];
    BSTArray<BGSRelationship*>* pRelationshipA;
    bool HasAssociationType(BGSAssociationType* apType) const;
};

// src: PC_PDB_2019 0x1405b3ac0, character/TESNPC.cpp:5597-5609.
bool TESNPC::HasAssociationType(BGSAssociationType* apType) const
{
    if (pRelationshipA) {
        FindAssociationType visitor(apType);
        pRelationshipA->ForEach(visitor);
        return visitor.bFound;
    }
    return false;
}
}   // namespace f4m_1405b3ac0

// @f4 0x1405b3b10
// TESNPC::HasFamilyRelationship   tesnpc.cpp:5640
namespace f4m_1405b3b20 {
class BGSAssociationType {
public:
    unsigned char formAndLabelData[0x40];
    enum FLAGS { FAMILY = 1 };
    unsigned int uiFlags;

    bool QFamilyAssociation() const { return (uiFlags & FAMILY) != 0; }
};
class TESNPC;

class BGSRelationship {
public:
    // TESForm, not yet present in the shared headers.
    unsigned char formData[0x20];
    TESNPC* pNPC1;
    TESNPC* pNPC2;
    BGSAssociationType* pAssocType;
    unsigned int uiPackedData;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue, SkipChildren };
}

struct FindFamilyType {

    bool bFound;

    FindFamilyType()
        : bFound(false) {}

    BSContainer::ForEachResult operator()(const BGSRelationship* apRel) {
        if (apRel && apRel->pAssocType && apRel->pAssocType->QFamilyAssociation()) {
            bFound = true;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

template <class T>
class BSTArrayConstIterator {
protected:
    T* pCurrent;
public:
    explicit BSTArrayConstIterator(T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayConstIterator& rhs) const { return pCurrent != rhs.pCurrent; }
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    explicit BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    T& operator*() const { return *this->pCurrent; }
    BSTArrayIterator& operator++() { ++this->pCurrent; return *this; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(this->data) + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor) {
        for (iterator it = begin(), last = end(); it != last; ++it) {
            BSContainer::ForEachResult result = functor(*it);
            if (result != BSContainer::Continue)
                return result;
        }
        return BSContainer::Continue;
    }
};

class TESNPC {
public:
    unsigned char npcDataBeforeRelationships[0x2f0];
    BSTArray<BGSRelationship*>* pRelationshipA;
    bool HasFamilyRelationship() const;
};

// src: PC_PDB_2019 0x1405b3b20, character/TESNPC.cpp:5640-5652.
bool TESNPC::HasFamilyRelationship() const
{
    bool found = false;
    if (pRelationshipA) {
        FindFamilyType visitor;
        pRelationshipA->ForEach(visitor);
        found = visitor.bFound;
    }
    return found;
}
}   // namespace f4m_1405b3b20

// @f4 0x1405b3b70
// TESNPC::GetBestRelationship   tesnpc.cpp:5693
namespace f4m_1405b3b80 {
class BGSRelationship {
public:
    enum RELATIONSHIP_LEVEL { RL_ENEMY };
    RELATIONSHIP_LEVEL GetRelationshipLevel() const;
    static int GetRelationshipValue(RELATIONSHIP_LEVEL aeLevel);
};

template <class T>
struct BSTArrayConstIterator_1405b3b80 {
    T const* pCurr;
};

template<class T, class A> class BSTArray_1405b3b80 : public A, public BSTArrayBase {
public:
    T const* begin() const { if (!size) return 0; return static_cast<T const*>(data); }
    T const* end() const { if (!size) return 0; return static_cast<T const*>(data) + size; }
};

class TESNPC {
public:
    uint64_t unk000[0x2f0 / 8];
    BSTArray_1405b3b80<BGSRelationship*, BSTArrayHeapAllocator>* pRelationships;

    const BGSRelationship* GetBestRelationship() const;
};

// src: PC_PDB_2019 0x1405b3b80
const BGSRelationship* TESNPC::GetBestRelationship() const
{
    const BGSRelationship* result = 0;
    if (pRelationships) {
        const BGSRelationship* best = 0;
        int highest = -2147483647 - 1;
        int lowest = 2147483647;
        BSTArray_1405b3b80<BGSRelationship*, BSTArrayHeapAllocator> const& arr = *pRelationships; BSTArrayConstIterator_1405b3b80<BGSRelationship*> it = { arr.begin() }; BGSRelationship* const* end = arr.end();
        for (; it.pCurr != end; ++it.pCurr) {
            const BGSRelationship* relationship = *it.pCurr;
            if (relationship) {
                int value = BGSRelationship::GetRelationshipValue(relationship->GetRelationshipLevel());
                if (value > highest) {
                    highest = value;
                    best = relationship;
                }
                if (value < lowest)
                    lowest = value;
            }
        }
        result = best;
    }
    return result;
}
}   // namespace f4m_1405b3b80

// @f4 0x1405b3c30
// TESNPC::GetWorstRelationship   tesnpc.cpp:5710
namespace f4m_1405b3c40 {
class BGSRelationship {
public:
    enum RELATIONSHIP_LEVEL { RL_ENEMY };
    RELATIONSHIP_LEVEL GetRelationshipLevel() const;
    static int GetRelationshipValue(RELATIONSHIP_LEVEL aeLevel);
};

template <class T>
struct BSTArrayConstIterator_1405b3c40 {
    T const* pCurr;
};

template<class T, class A> class BSTArray_1405b3c40 : public A, public BSTArrayBase {
public:
    T const* begin() const { if (!size) return 0; return static_cast<T const*>(data); }
    T const* end() const { if (!size) return 0; return static_cast<T const*>(data) + size; }
};

class TESNPC {
public:
    uint64_t unk000[0x2f0 / 8];
    BSTArray_1405b3c40<BGSRelationship*, BSTArrayHeapAllocator>* pRelationships;

    const BGSRelationship* GetWorstRelationship() const;
};

// src: PC_PDB_2019 0x1405b3c40
const BGSRelationship* TESNPC::GetWorstRelationship() const
{
    const BGSRelationship* result = 0;
    if (pRelationships) {
        const BGSRelationship* worst = 0;
        int highest = -2147483647 - 1;
        int lowest = 2147483647;
        BSTArray_1405b3c40<BGSRelationship*, BSTArrayHeapAllocator> const& arr = *pRelationships; BSTArrayConstIterator_1405b3c40<BGSRelationship*> it = { arr.begin() }; BGSRelationship* const* end = arr.end();
        for (; it.pCurr != end; ++it.pCurr) {
            const BGSRelationship* relationship = *it.pCurr;
            if (relationship) {
                int value = BGSRelationship::GetRelationshipValue(relationship->GetRelationshipLevel());
                if (value > highest)
                    highest = value;
                if (value < lowest) {
                    lowest = value;
                    worst = relationship;
                }
            }
        }
        result = worst;
    }
    return result;
}
}   // namespace f4m_1405b3c40

// @f4 0x1405b3cf0
// TESNPC::MakeFriendIntoEnemyofPlayer   tesnpc.cpp:5752
namespace f4m_1405b3d00 {
struct Actor;
struct ActorBase;

// The other side of a relationship.
struct RelationshipOwner {
    void BGSRelationship_SetRelationshipLevel(ActorBase* other, uint32_t level);
};

// A relationship between two characters.
struct Relationship {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    RelationshipOwner* owner;
};

int32_t BGSRelationship_GetRelationshipLevel(Relationship* relationship);
ActorBase* Actor_GetNPC(Actor* actor);

// The player.
extern Actor* pPlayer;

struct RelationshipArray : BSTArrayHeapAllocator, BSTArrayBase {
    Relationship** begin()
    {
        Relationship** result = 0;
        if (size) {
            result = static_cast<Relationship**>(data);
        }
        return result;
    }
    Relationship** end()
    {
        Relationship** result = 0;
        if (size) {
            result = static_cast<Relationship**>(data) + size;
        }
        return result;
    }
};

struct Character {
    void TESNPC_MakeFriendIntoEnemyofPlayer();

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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    RelationshipArray* relationships;
};

// Sets every relationship of level 3 or lower to level 6 toward the player.
void Character::TESNPC_MakeFriendIntoEnemyofPlayer()
{
    RelationshipArray* list = relationships;
    if (list) {
        Relationship** it = list->begin();
        Relationship** last = list->end();
        for (; it != last; ++it) {
            Relationship* relationship = *it;
            if (relationship && BGSRelationship_GetRelationshipLevel(relationship) <= 3) {
                RelationshipOwner* owner = relationship->owner;
                owner->BGSRelationship_SetRelationshipLevel(Actor_GetNPC(pPlayer), 6);
            }
        }
    }
}
}   // namespace f4m_1405b3d00

// @f4 0x1405b3d90
// TESNPC::ProcessEvent   tesnpc.cpp:4068
namespace f4m_1405b3da0 {
class BSFixedString {
public:
    const char* data;
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }
};

namespace InterfaceStrings {
const BSFixedString& QContainerMenu();
}

enum BSEventNotifyControl {
    kContinue = 0
};

class MenuOpenCloseEvent {
public:
    BSFixedString MenuName;
    bool bOpening;
};

template <typename T>
class BSTEventSource;

template <typename T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* a_source) = 0;
};

template <typename T>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<T>* apSink);
};

class BGSSoundDescriptorForm;
class NiAVObject;

namespace BGSAudio {
void PlayOneShot(const BGSSoundDescriptorForm* apSound, uint32_t auiFlags, const NiPoint3* apPosition, NiAVObject* apObject);
}

class UI {
public:
    uint8_t pad00[0x18];
    BSTEventSource<MenuOpenCloseEvent> menuOpenCloseEventSource;
};

extern UI* DAT_1458d0898;

class PlayerPosHolder {
public:
    uint8_t pad00[0xD0];
    NiPoint3 pos;
};

extern PlayerPosHolder* pPlayer;

class TESRace {
public:
    uint8_t pad00[0x3D0];
    BGSSoundDescriptorForm* pCloseLootSound;
};

class TESActorBase {
public:
    virtual ~TESActorBase();
    uint8_t pad08[0x1A8];
};

class TESRaceForm {
public:
    virtual ~TESRaceForm();
    TESRace* pFormRace;
};

class BGSOverridePackCollection {
public:
    virtual ~BGSOverridePackCollection();
    uint8_t pad08[0x30];
};

class BGSForcedLocRefType {
public:
    virtual ~BGSForcedLocRefType();
    uint8_t pad08[0x08];
};

class BGSNativeTerminalForm {
public:
    virtual ~BGSNativeTerminalForm();
    uint8_t pad08[0x08];
};

class TESNPC
    : public TESActorBase
    , public TESRaceForm
    , public BGSOverridePackCollection
    , public BGSForcedLocRefType
    , public BGSNativeTerminalForm
    , public BSTEventSink<MenuOpenCloseEvent>
{
public:
    virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent& arEvent, BSTEventSource<MenuOpenCloseEvent>* __formal);
};

// src: PC_PDB_2019 0x1405b3da0
BSEventNotifyControl TESNPC::ProcessEvent(const MenuOpenCloseEvent& arEvent, BSTEventSource<MenuOpenCloseEvent>* __formal) {
    (void)__formal;
    if (arEvent.MenuName == InterfaceStrings::QContainerMenu() && !arEvent.bOpening) {
        if (pFormRace && pFormRace->pCloseLootSound) {
            BGSAudio::PlayOneShot(pFormRace->pCloseLootSound, 0, &pPlayer->pos, nullptr);
        }
        DAT_1458d0898->menuOpenCloseEventSource.UnregisterSink(this);
    }
    return kContinue;
}
}   // namespace f4m_1405b3da0

// @f4 0x1405b3e20
// TESNPC::StoreUniqueActor   tesnpc.cpp:309
namespace f4m_1405b3e30 {
extern unsigned char DAT_1437154a8[];
extern unsigned char DAT_1437154c8[];
extern unsigned char DAT_1459dae90[];
__int64 TESObjectREFR_GetOriginalObjectReference();
__declspec(noalias) __int64 BSTScatterTableKernel_SetAt(__int64, __int64, int, void* __restrict, void* __restrict, void* __restrict);
void BSTScatterTableBase_Rehash(__int64);
__declspec(noalias) void BSCRC32_GenerateCRC(void* __restrict, __int64, int);
void BSReadWriteLock_LockForWrite(__int64);
void BSReadWriteLock_UnlockWrite(__int64);

void TESNPC_StoreUniqueActor(__int64 a0)
{
    __int64 v1006;
    __int64 v1015;
    __int64 v1016;
    __int64 v_lh2;
    __int64 v1030;
    unsigned int v1031;
    __int64 v1032;
    unsigned int v1046;
    int v_lh1;
    __int64 v1047;
    __int64 v1048;
    __int64 v1049;
    __int64 v1050;
    __int64 v1051;
    unsigned int v1052;
    __int64 v1057;
    __int64 v1066;
    __int64 v1080;
    __int64 v1081;
    __int64 v1082;
    __int64 v1083;
    __int64 v1084;
    unsigned int v1085;
    unsigned char v1090;
    __int64 v1099;
    __int64 v_lh3;
    v1006 = (__int64)TESObjectREFR_GetOriginalObjectReference();
    v1015 = (__int64)((__int64)DAT_1459dae90);
    v1016 = (__int64)(v1006);
    v_lh2 = (__int64)(v1006);
    BSReadWriteLock_LockForWrite((__int64)(v1015));
    v1030 = (__int64)((__int64)&v_lh1);
    v1031 = (unsigned int)((unsigned int)0);
    v1032 = (__int64)(v1016);
    BSCRC32_GenerateCRC((void*)((__int64)(v1030)), (__int64)(v1032), (int)((int)(v1031)));
    v1046 = (unsigned int)(v_lh1);
    v1047 = (__int64)((__int64)(*(__int64*)DAT_1437154c8));
    v1048 = (__int64)((__int64)&v_lh3);
    v1049 = (__int64)((__int64)&v_lh2);
    v1050 = (__int64)((__int64)DAT_1437154a8);
    v1051 = (__int64)((__int64)&a0);
    v1052 = (unsigned int)(v1046);
    v1057 = (__int64)BSTScatterTableKernel_SetAt((__int64)(v1050), (__int64)(v1047), (int)((int)(v1052)), (void*)((__int64)(v1049)), (void*)((__int64)(v1051)), (void*)((__int64)(v1048)));
    if ((unsigned char)(v1057) == (unsigned char)0) {
        do {
            v1066 = (__int64)((__int64)DAT_1437154a8);
            BSTScatterTableBase_Rehash((__int64)(v1066));
            v1080 = (__int64)((__int64)(*(__int64*)DAT_1437154c8));
            v1081 = (__int64)((__int64)&v_lh3);
            v1082 = (__int64)((__int64)&a0);
            v1083 = (__int64)((__int64)&v_lh2);
            v1084 = (__int64)((__int64)DAT_1437154a8);
            v1085 = (unsigned int)(v1046);
            v1090 = (unsigned char)BSTScatterTableKernel_SetAt((__int64)(v1084), (__int64)(v1080), (int)((int)(v1085)), (void*)((__int64)(v1083)), (void*)((__int64)(v1082)), (void*)((__int64)(v1081)));
        } while (v1090 == (unsigned char)0);
    }
    v1099 = (__int64)((__int64)DAT_1459dae90);
    BSReadWriteLock_UnlockWrite((__int64)(v1099));
    return;
}
}   // namespace f4m_1405b3e30

// @f4 0x1405b40a0
// TESNPC::GetShortName   tesnpc.cpp:703
namespace f4m_1405b40b0 {
uint64_t BGSLocalizedString_QString(uint64_t);
class DispatchInterface1405b40b0_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t TESNPC_GetShortName(uint64_t arg1)
{
    const uint64_t callResult1 = BGSLocalizedString_QString((arg1 + 0x298));
    if (callResult1 == 0) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x120);
        return reinterpret_cast<DispatchInterface1405b40b0_2e*>(arg1 + 0x120)->Invoke();
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(callResult1);
    if (value2 != 0) {
        return callResult1;
    }
    return reinterpret_cast<DispatchInterface1405b40b0_2e*>(arg1 + 0x120)->Invoke();
}
}   // namespace f4m_1405b40b0

// @f4 0x1405b40e0
// TESNPC::AddMorphPreset   tesnpc.cpp:5907
namespace f4m_1405b40f0 {
extern unsigned char DAT_143715828[];
__int64 op_new(int);
void BSTScatterTableBase_ForEachImpl(__int64, __int64);
unsigned char BSTScatterTableKernel_SetAt_2(__int64, __int64, int, __int64, __int64, __int64);
void BSTScatterTableBase_Rehash_2(__int64);
__int64 TESRace_GetOwnerMorphGroupForPreset(__int64, int);
__int64 TESRace_GetMorphPreset(__int64);
void BSCRC32_GenerateCRC_2(__int64, int, int);

unsigned char TESNPC_AddMorphPreset(__int64 a0, int a1, float a2)
{
    struct { __int64 q[5]; } lframe;
    __int64 v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned char v_lh0;
    __int64 v1011;
    __int64 v1020;
    unsigned int v1021;
    __int64 v1026;
    __int64 v1035;
    __int64 v1036;
    __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1053;
    unsigned int v1054;
    __int64 v1059;
    __int64 v1068;
    __int64 v1069;
    __int64 v1070;
    __int64 v1071;
    unsigned int v1072;
    unsigned int v1073;
    __int64 v1074;
    unsigned int v1088;
    __int64 v1089;
    __int64 v1090;
    __int64 v1091;
    unsigned int v1092;
    __int64 v1093;
    __int64 v1094;
    unsigned char v1099;
    __int64 v1108;
    __int64 v1122;
    __int64 v1123;
    __int64 v1124;
    __int64 v1125;
    unsigned int v1126;
    __int64 v1127;
    unsigned char v1132;
    unsigned int v1141;
    __int64 v_lh3;
    a2 = (float)((float)(a2));
    v1004 = (__int64)((__int64)(a0));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 440));
    v1006 = (unsigned int)((unsigned int)(a1));
    v_lh0 = (unsigned char)((unsigned char)0);
    if (v1005 != (__int64)0) {
        v1011 = (__int64)TESRace_GetMorphPreset((__int64)(v1005));
        if (v1011 != (__int64)0) {
            v1020 = (__int64)(*(__int64*)((char*)(v1004) + 440));
            v1021 = (unsigned int)(v1006);
            v1026 = (__int64)TESRace_GetOwnerMorphGroupForPreset((__int64)(v1020), (int)((int)(v1021)));
            v1035 = (__int64)(*(__int64*)((char*)(v1004) + 760));
            *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1026);
            if (v1035 != (__int64)0) {
                v1036 = (__int64)((__int64)&lframe + (__int64)8);
                v1037 = (__int64)((__int64)&lframe + (__int64)16);
                v1038 = (__int64)(v1035 + (__int64)8);
                *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1036);
                v1039 = (__int64)((__int64)&v_lh0);
                *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1004);
                *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1039);
                BSTScatterTableBase_ForEachImpl((__int64)(v1038), (__int64)(v1037));
            }
            v1053 = (unsigned int)(v_lh0);
            if ((unsigned char)(v1053) == (unsigned char)0) {
                return (unsigned char)(v1053 & 0xff);
            }
            if ((__int64)*(__int64*)((char*)(v1004) + 760) == (__int64)0) {
                v1054 = (unsigned int)((int)48);
                v1059 = (__int64)op_new((int)((int)(v1054)));
                v1068 = (unsigned int)((unsigned int)0);
                if (v1059 != (__int64)0) {
                    v1069 = (__int64)((__int64)DAT_143715828);
                    *(__int64*)((char*)(v1059) + 12) = (__int64)(v1068);
                    *(int*)((char*)(v1059) + 20) = (int)((unsigned int)(v1068));
                    *(__int64*)((char*)(v1059) + 24) = (__int64)(v1069);
                    *(__int64*)((char*)(v1059) + 40) = (__int64)(v1068);
                } else {
                    v1059 = (__int64)(v1068);
                }
                *(__int64*)((char*)(v1004) + 760) = (__int64)(v1059);
            }
            v1070 = (__int64)(*(__int64*)((char*)(v1004) + 760));
            v1071 = (__int64)((__int64)&lframe);
            v1072 = (unsigned int)((unsigned int)0);
            v1073 = (unsigned int)(v1006);
            v1074 = (__int64)(v1070 + (__int64)8);
            BSCRC32_GenerateCRC_2((__int64)(v1071), (int)((int)(v1073)), (int)((int)(v1072)));
            v1088 = (unsigned int)(*(int*)((char*)((__int64)&lframe)));
            v1089 = (__int64)(*(__int64*)((char*)(v1074) + 32));
            v1090 = (__int64)((__int64)&v_lh3);
            v1091 = (__int64)((__int64)&a1);
            v1092 = (unsigned int)(v1088);
            v1093 = (__int64)((__int64)&a2);
            v1094 = (__int64)(v1074);
            v1099 = (unsigned char)BSTScatterTableKernel_SetAt_2((__int64)(v1094), (__int64)(v1089), (int)((int)(v1092)), (__int64)(v1091), (__int64)(v1093), (__int64)(v1090));
            if (v1099 == (unsigned char)0) {
                do {
                    v1108 = (__int64)(v1074);
                    BSTScatterTableBase_Rehash_2((__int64)(v1108));
                    v1122 = (__int64)(*(__int64*)((char*)(v1074) + 32));
                    v1123 = (__int64)((__int64)&v_lh3);
                    v1124 = (__int64)((__int64)&a2);
                    v1125 = (__int64)((__int64)&a1);
                    v1126 = (unsigned int)(v1088);
                    v1127 = (__int64)(v1074);
                    v1132 = (unsigned char)BSTScatterTableKernel_SetAt_2((__int64)(v1127), (__int64)(v1122), (int)((int)(v1126)), (__int64)(v1125), (__int64)(v1124), (__int64)(v1123));
                } while (v1132 == (unsigned char)0);
            }
        }
        v1141 = (unsigned int)(v_lh0);
        return (unsigned char)(v1141);
    }
    v1053 = (unsigned char)((unsigned char)0);
    return (unsigned char)(v1053);
}
}   // namespace f4m_1405b40f0

// @f4 0x1405b4260
// TESNPC::GetMorphPreset   tesnpc.cpp:5948
namespace f4m_1405b4270 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

enum SEX {
    SEX_MALE,
    SEX_FEMALE
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apItem) : item(apItem) {}
        iterator(const iterator& o) : item(o.item) {}
        T& operator*() const { return *item; }
        bool operator!=(const iterator& other) const { return item != other.item; }
        iterator& operator++()
        {
            ++item;
            return *this;
        }
        T* operator->() const { return item; }
        operator T*() const { return item; }

        T* item;
    };

    T* begin()
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(data);
        return p;
    }
    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }
    bool IsEmpty() const { return size == 0; }
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

class BGSCharacterMorph {
public:
    struct Preset {
        uint64_t Name;
        uint64_t cMorph;
        void* pTextureSet;
        uint8_t cFlags;
        unsigned int uiID;

        unsigned int GetID() const { return uiID; }
    };
    struct Group {
        uint64_t Name;
        BSTArray<Preset, BSTArrayHeapAllocator> Presets;
    };
};

class TESRace {
public:
    BGSCharacterMorph::Group* GetMorphGroup(SEX aeSex, const BSFixedString& arcGroupName, bool abCreate);
};

class TESActorBase {
public:
    SEX GetSex() const;
};

class TESNPC : public TESActorBase {
public:

    BGSCharacterMorph::Preset* GetMorphPreset(const BSFixedString& arcGroupName, bool abUseDefaultIfNone) const;

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    TESRace* pFormRace;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    BSTHashMap<unsigned int, float, BSTDefaultScatterTable>* pMorphMap;
};

// src: PC_PDB_2019 0x1405b4270
BGSCharacterMorph::Preset* TESNPC::GetMorphPreset(const BSFixedString& arcGroupName, bool abUseDefaultIfNone) const
{
    BGSCharacterMorph::Preset* ppreset = 0;
    TESRace* prace = pFormRace;
    if (prace) {
        BGSCharacterMorph::Group* pgroup = prace->GetMorphGroup(GetSex(), arcGroupName, false);
        if (pgroup) {
            if (pMorphMap) {
                BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>::iterator iter = pgroup->Presets.begin();
                BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>::iterator iterEnd = pgroup->Presets.end();
                for (; iter != iterEnd; ++iter) {
                    float fvalue;
                    if (pMorphMap->GetAt(iter->GetID(), fvalue) && fvalue > 0.0f) {
                        ppreset = &*iter;
                        break;
                    }
                }
            }
            if (abUseDefaultIfNone && !ppreset && !pgroup->Presets.IsEmpty())
                ppreset = &pgroup->Presets[0];
        }
    }
    return ppreset;
}
}   // namespace f4m_1405b4270

// @f4 0x1405b43d0
// TESNPC::ResetMorphSliderValues   tesnpc.cpp:5892
namespace f4m_1405b43e0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSTScatterTableBase_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void TESNPC_ResetMorphSliderValues(void** self) {
    uint8_t* ptr = static_cast<uint8_t*>(self[95]);
    if (ptr != nullptr) {
        BSTScatterTableBase_dtor(ptr + 8);
        HeapFree(ptr);
        self[95] = nullptr;
        return;
    }
    self[95] = nullptr;
}
}   // namespace f4m_1405b43e0

// @f4 0x1405b4460
// TESNPC::GetMorphSliderValue   tesnpc.cpp:5980
namespace f4m_1405b4470 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Bucket_1405b4470
{
    uint32_t key;                          
    float value;                           
    Bucket_1405b4470* next;                
};

struct Table_1405b4470
{
    uint64_t unk00;                        
    uint32_t unk08;                        
    uint32_t mask;                         
    uint64_t unk10;                        
    Bucket_1405b4470* end;                 
    uint64_t unk20;                        
    Bucket_1405b4470* buckets;             
};

struct Object_1405b4470
{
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
    uint64_t unk58;                        
    uint64_t unk60;                        
    uint64_t unk68;                        
    uint64_t unk70;                        
    uint64_t unk78;                        
    uint64_t unk80;                        
    uint64_t unk88;                        
    uint64_t unk90;                        
    uint64_t unk98;                        
    uint64_t unka0;                        
    uint64_t unka8;                        
    uint64_t unkb0;                        
    uint64_t unkb8;                        
    uint64_t unkc0;                        
    uint64_t unkc8;                        
    uint64_t unkd0;                        
    uint64_t unkd8;                        
    uint64_t unke0;                        
    uint64_t unke8;                        
    uint64_t unkf0;                        
    uint64_t unkf8;                        
    uint64_t unk100;                       
    uint64_t unk108;                       
    uint64_t unk110;                       
    uint64_t unk118;                       
    uint64_t unk120;                       
    uint64_t unk128;                       
    uint64_t unk130;                       
    uint64_t unk138;                       
    uint64_t unk140;                       
    uint64_t unk148;                       
    uint64_t unk150;                       
    uint64_t unk158;                       
    uint64_t unk160;                       
    uint64_t unk168;                       
    uint64_t unk170;                       
    uint64_t unk178;                       
    uint64_t unk180;                       
    uint64_t unk188;                       
    uint64_t unk190;                       
    uint64_t unk198;                       
    uint64_t unk1a0;                       
    uint64_t unk1a8;                       
    uint64_t unk1b0;                       
    uint64_t unk1b8;                       
    uint64_t unk1c0;                       
    uint64_t unk1c8;                       
    uint64_t unk1d0;                       
    uint64_t unk1d8;                       
    uint64_t unk1e0;                       
    uint64_t unk1e8;                       
    uint64_t unk1f0;                       
    uint64_t unk1f8;                       
    uint64_t unk200;                       
    uint64_t unk208;                       
    uint64_t unk210;                       
    uint64_t unk218;                       
    uint64_t unk220;                       
    uint64_t unk228;                       
    uint64_t unk230;                       
    uint64_t unk238;                       
    uint64_t unk240;                       
    uint64_t unk248;                       
    uint64_t unk250;                       
    uint64_t unk258;                       
    uint64_t unk260;                       
    uint64_t unk268;                       
    uint64_t unk270;                       
    uint64_t unk278;                       
    uint64_t unk280;                       
    uint64_t unk288;                       
    uint64_t unk290;                       
    uint64_t unk298;                       
    uint64_t unk2a0;                       
    uint64_t unk2a8;                       
    uint64_t unk2b0;                       
    uint64_t unk2b8;                       
    uint64_t unk2c0;                       
    uint64_t unk2c8;                       
    uint64_t unk2d0;                       
    uint64_t unk2d8;                       
    uint64_t unk2e0;                       
    uint64_t unk2e8;                       
    uint64_t unk2f0;                       
    Table_1405b4470* table;                
};

float TESNPC_GetMorphSliderValue(Object_1405b4470* object, uint32_t key)
{
    Table_1405b4470* table = object->table;
    if (table == nullptr)
        return 0.0f;

    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);

    Bucket_1405b4470* buckets = table->buckets;
    if (buckets == nullptr)
        return 0.0f;

    Bucket_1405b4470* found = nullptr;
    Bucket_1405b4470* bucket = &buckets[hash & (table->mask - 1)];
    if (bucket != nullptr && bucket->next != nullptr)
    {
        do
        {
            if (bucket->key == key)
            {
                found = bucket;
                break;
            }
            bucket = bucket->next;
        } while (bucket != nullptr && bucket != table->end);
    }

    uintptr_t foundBits = (uintptr_t)found;
    if (foundBits != 0)
        return reinterpret_cast<Bucket_1405b4470*>(foundBits)->value;
    return 0.0f;
}
}   // namespace f4m_1405b4470

// @f4 0x1405b4780
// TESNPC::GetFacialBoneRegionTransform   tesnpc.cpp:7326
namespace f4m_1405b4790 {
extern unsigned char NiPoint3_ZERO[];
extern unsigned char DAT_145c08da4[];
extern unsigned char DAT_145c08da8[];
__declspec(noalias) void BGSCharacterMorph_Transform_op_assign(__int64, __int64);
unsigned char BSTScatterTableBase_GetAtImpl(__int64, __int64);
__int64 TESRace_GetFacialBoneRegion(__int64, int);

void TESNPC_GetFacialBoneRegionTransform(__int64 a0, int a1, __int64 a2)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned char v1014;
    __int64 v1023;
    unsigned int v1024;
    __int64 v1029;
    __int64 v1038;
    __int64 v1039;
    float v1043;
    float v1044;
    float v1045;
    float v1046;
    float v1047;
    float v1048;
    float v1049;
    float v1050;
    float v1051;
    v1004 = (__int64)((__int64)(a0));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 736));
    v1006 = (__int64)((__int64)(a2));
    v1007 = (unsigned int)((unsigned int)(a1));
    if (v1005 != (__int64)0) {
        v1008 = (__int64)((__int64)&a1);
        v1009 = (__int64)(v1005 + (__int64)8);
        v1014 = (unsigned char)BSTScatterTableBase_GetAtImpl((__int64)(v1009), (__int64)(v1008));
        if (v1014 != (unsigned char)0) goto L1405b4873;
    }
    v1023 = (__int64)(*(__int64*)((char*)(v1004) + 440));
    if (v1023 != (__int64)0) {
        v1024 = (unsigned int)(v1007);
        v1029 = (__int64)TESRace_GetFacialBoneRegion((__int64)(v1023), (int)((int)(v1024)));
        if (v1029 != (__int64)0) {
            v1038 = (__int64)(v1029);
            v1039 = (__int64)(v1006);
            BGSCharacterMorph_Transform_op_assign((__int64)(v1039), (__int64)(v1038));
            return;
        }
    }
    v1043 = (float)((float)(*(float*)NiPoint3_ZERO));
    *(float*)((char*)(v1006)) = (float)(v1043);
    v1044 = (float)((float)(*(float*)DAT_145c08da4));
    *(float*)((char*)(v1006) + 4) = (float)(v1044);
    v1045 = (float)((float)(*(float*)DAT_145c08da8));
    *(float*)((char*)(v1006) + 8) = (float)(v1045);
    v1046 = (float)((float)(*(float*)NiPoint3_ZERO));
    *(float*)((char*)(v1006) + 12) = (float)(v1046);
    v1047 = (float)((float)(*(float*)DAT_145c08da4));
    *(float*)((char*)(v1006) + 16) = (float)(v1047);
    v1048 = (float)((float)(*(float*)DAT_145c08da8));
    *(float*)((char*)(v1006) + 20) = (float)(v1048);
    v1049 = (float)((float)(*(float*)NiPoint3_ZERO));
    *(float*)((char*)(v1006) + 24) = (float)(v1049);
    v1050 = (float)((float)(*(float*)DAT_145c08da4));
    *(float*)((char*)(v1006) + 28) = (float)(v1050);
    v1051 = (float)((float)(*(float*)DAT_145c08da8));
    *(float*)((char*)(v1006) + 32) = (float)(v1051);
    L1405b4873:;
    return;
}
}   // namespace f4m_1405b4790

// @f4 0x1405b4880
// TESNPC::SetFacialBoneRegionTransform   tesnpc.cpp:7347
namespace f4m_1405b4890 {
namespace BGSCharacterMorph {
    // src: PC_PDB_2019 0x1405b4890
    struct Transform {
        NiPoint3 kPosition;
        NiPoint3 kRotation;
        NiPoint3 kScale;

        bool operator==(const Transform& other) const;
    };

    // src: PC_PDB_2019 0x140604930
    class FacialBoneRegion {
    public:
        Transform defaultTransform; // src: reasoned from the comparison with the race default
    };
}

// src: PC_PDB_2019 0x140604930
class TESRace {
public:
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned int regionID) const;
};

// src: PC_PDB_2019 0x141b107a0
namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 0x141b0efd0
class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    friend class TESNPC;
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 0x1405c9bc0
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(Key key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator;

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int MinCapacity>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef HashPolicy Hash;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

typedef BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Transform, BSTScatterTableDefaultKVStorage>
    FacialBoneRegionEntry;
extern FacialBoneRegionEntry DAT_143715824;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* next;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key, const Value& value,
               PreviousValueFunctor& previousValue);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::Entry Entry;

    BSTScatterTableBase()
        : capacity(0), freeCount(0), freeOffset(0), sentinel(&DAT_143715824), entries(0)
    {
    }

    unsigned int Size() const { return capacity - freeCount; }

    __forceinline void SetAtImpl(const typename Traits::KeyType& key, const typename Traits::ValueType& value, typename Traits::KeyType hashKey)
    {
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previousValue;
        const unsigned int hash = Traits::Hash::Hash(hashKey);
        while (!this->SetAt(entries, hash, key, value, previousValue))
            Rehash();
    }

    unsigned int allocatorState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    Entry* sentinel;
    std::aligned_storage<8, 8>::type allocatorStorage;
    Entry* entries;

protected:
    ~BSTScatterTableBase();

private:
    friend class TESNPC;
    void Rehash();
};

// src: PC_PDB_2019 0x1405b4890
template <class Key, class Value>
class BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<
          Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage>>, 8>> {
};

template <class Key, class Value, class ScatterTable = BSTDefaultScatterTable<Key, Value>>
class BSTHashMap {
public:
    bool Empty() const { return table.Size() == 0; }

    std::aligned_storage<8, 8>::type mapStorage;
    ScatterTable table;
};

// src: PC_PDB_2019 0x1405b4890
class TESNPC {
public:
    void SetFacialBoneRegionTransform(unsigned int auiRegionID, const BGSCharacterMorph::Transform& arTransform);

private:
    std::aligned_storage<432, 8>::type actorBaseStorage;
    const void* raceFormVtable;
    TESRace* pRace; // src: PC_PDB_2019 0x140164ce0
    std::aligned_storage<56, 8>::type overridePackCollectionStorage;
    std::aligned_storage<16, 8>::type forcedLocRefTypeStorage;
    std::aligned_storage<16, 8>::type nativeTerminalFormStorage;
    std::aligned_storage<8, 8>::type menuOpenCloseEventSinkStorage;
    std::aligned_storage<24, 8>::type attachParentsStorage;
    std::aligned_storage<8, 8>::type npcDataStorage;
    class TESClass* pCl;
    struct HeadRelatedData* pHeadRelatedData;
    class BGSListForm* pGiftFilter;
    class TESCombatStyle* pCombatStyle;
    unsigned int iFileOffset;
    TESRace* pOriginalRace;
    TESNPC* pFaceNPC;
    NiPoint3 MorphWeight;
    float fHeight;
    float fHeightMax;
    union {
        TESNPC* pSoundCreature;
        struct CreatureSounds* pCreatureSounds;
    };
    const char* ShortName;
    class TESObjectARMO* pFarSkin;
    class TESFurniture* pPowerArmorFurn;
    class BGSOutfit* pDefOutfit;
    BGSOutfit* pSleepOutfit;
    class BGSListForm* pDefaultPackList;
    class TESFaction* pCrimeFaction;
    class BGSHeadPart** pHeadPartsA;
    class MorphRegionSliderArray* pMorphRegionSliderValuesA;
    typedef BSTHashMap<unsigned int, BGSCharacterMorph::Transform> FacialBoneRegionMap;
    FacialBoneRegionMap* pFacialBoneRegionSliderValues;
};

// src: PC_PDB_2019 0x1405b4890
void TESNPC::SetFacialBoneRegionTransform(unsigned int auiRegionID, const BGSCharacterMorph::Transform& arTransform)
{
    const unsigned int regionID = auiRegionID;
    if (!pRace)
        return;
    BGSCharacterMorph::FacialBoneRegion* region = pRace->GetFacialBoneRegion(regionID);
    if (!region)
        return;

    typedef BSTDefaultScatterTable<unsigned int, BGSCharacterMorph::Transform> Table;
    typedef BSTScatterTableDefaultHashPolicy<unsigned int> HashPolicy;
    typedef Table::Entry Entry;
    if (arTransform == region->defaultTransform) {
        FacialBoneRegionMap* overrides = pFacialBoneRegionSliderValues;
        if (!overrides)
            return;

        Table& table = overrides->table;
        const unsigned int hash = HashPolicy::Hash(regionID);
        Entry* entries = table.entries;
        if (entries) {
            Entry* entry = &entries[(table.capacity - 1) & hash];
            if (entry->next) {
                Entry* previous = 0;
                do {
                    if (entry->key == regionID) {
                        Entry* next = entry->next;
                        Entry* sentinel = table.sentinel;
                        if (next == sentinel) {
                            if (previous)
                                previous->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                            next->next = 0;
                        }
                        ++table.freeCount;
                        break;
                    }
                    previous = entry;
                    entry = entry->next;
                } while (entry != table.sentinel);
            }
        }

        if (pFacialBoneRegionSliderValues->Empty()) {
            overrides = pFacialBoneRegionSliderValues;
            if (overrides) {
                overrides->~FacialBoneRegionMap();
                if (DAT_1438cce00 != 2)
                    MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(overrides, false);
            }
            pFacialBoneRegionSliderValues = 0;
        }
        return;
    }

    if (!pFacialBoneRegionSliderValues) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        void* memory = reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(sizeof(FacialBoneRegionMap), 0, false);
        pFacialBoneRegionSliderValues = memory ? new (memory) FacialBoneRegionMap : 0;
    }

    Table& table = pFacialBoneRegionSliderValues->table;
    table.SetAtImpl(auiRegionID, arTransform, regionID);
}
}   // namespace f4m_1405b4890

// @f4 0x1405b4ac0
// TESNPC::CalcFacialBoneTransform   tesnpc.cpp:6770
namespace f4m_1405b4ad0 {
struct Pt3_1405b4ad0 {
    float x, y, z;
    Pt3_1405b4ad0() {}
    Pt3_1405b4ad0(const Pt3_1405b4ad0& o) : x(o.x), y(o.y), z(o.z) {}
    Pt3_1405b4ad0& operator=(const Pt3_1405b4ad0& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

extern Pt3_1405b4ad0 NiPoint3_ZERO;

struct MorphXform_1405b4ad0 {
    Pt3_1405b4ad0 pos;
    Pt3_1405b4ad0 rot;
    Pt3_1405b4ad0 scale;

    MorphXform_1405b4ad0() : pos(NiPoint3_ZERO), rot(NiPoint3_ZERO), scale(NiPoint3_ZERO) {}
};

struct MorphMap_1405b4ad0 {
    uint64_t unk00;
    uint8_t mapData[8]; // +0x08
};

struct NPC_1405b4ad0 {
    uint8_t pad000[0x1B8];
    void* race;                  // +0x1B8
    uint8_t pad1C0[0x120];
    MorphMap_1405b4ad0* morphs;  // +0x2E0

    void CalcFacialBoneTransform(MorphXform_1405b4ad0& outXform, const void* boneName) const;
};

struct Capture_1405b4ad0 {
    void** race;
    MorphXform_1405b4ad0* localXform;
    const void* boneName;
    float* weight;
    int32_t* count;
    MorphXform_1405b4ad0* outXform;
};

float TESNPC_GetFacialBoneMorphIntensity(const NPC_1405b4ad0* npc);
void BSTScatterTableBase_ForEachImpl_2(void* map, Capture_1405b4ad0* cap);

void NPC_1405b4ad0::CalcFacialBoneTransform(MorphXform_1405b4ad0& outXform, const void* boneName) const
{
    int32_t count = 0;
    MorphXform_1405b4ad0 localXform;
    outXform.pos = NiPoint3_ZERO;
    outXform.rot = NiPoint3_ZERO;
    outXform.scale = NiPoint3_ZERO;

    void* r = race;
    if (r && morphs) {
        float w = TESNPC_GetFacialBoneMorphIntensity(this);
        Capture_1405b4ad0 cap;
        cap.race = &r;
        cap.localXform = &localXform;
        cap.boneName = boneName;
        cap.weight = &w;
        cap.count = &count;
        cap.outXform = &outXform;
        BSTScatterTableBase_ForEachImpl_2(&morphs->mapData, &cap);
    }
}
}   // namespace f4m_1405b4ad0

// @f4 0x1405b4d90
// TESNPC::GetFacialBoneMorphIntensity   tesnpc.cpp:6807
namespace f4m_1405b4da0 {
// src: RTTI (class key)
class TESNPC;


// The value returned when the table has no entry.  src: reasoned (a constant the game keeps in its data)
extern const float DAT_142c48d60;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the facial-bone-morph-intensity hash table.  src: reasoned (key, value, next: 24 bytes)
struct FacialBoneMorphIntensityEntry {
    const TESNPC* key;
    float value;
    FacialBoneMorphIntensityEntry* next;
};

// A hash table from n p c to facial bone morph intensity.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct FacialBoneMorphIntensityMap {
    FacialBoneMorphIntensityEntry* Find(const TESNPC* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        FacialBoneMorphIntensityEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FacialBoneMorphIntensityEntry* sentinel;
    uint64_t pad20;
    FacialBoneMorphIntensityEntry* entries;
};

// The facial bone morph intensity of each n p c.  src: reasoned (read by GetFacialBoneMorphIntensity)
extern FacialBoneMorphIntensityMap DAT_143715368;

// src: RTTI
class TESNPC {
public:
    float GetFacialBoneMorphIntensity() const;
};

// How strongly the facial bone morphs of this actor base apply, or the default.  src: modding community (Buffout 4 PDB)
float TESNPC::GetFacialBoneMorphIntensity() const
{
    float result = DAT_142c48d60;
    FacialBoneMorphIntensityEntry* entry = DAT_143715368.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_1405b4da0

// @f4 0x1405b4e30
// TESNPC::ResetFacialBoneValues   tesnpc.cpp:5899
namespace f4m_1405b4e40 {
struct Entry { uint32_t field00; uint32_t key; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; void* object; };
struct Table { void* field00; uint32_t field08; uint32_t count; uint32_t size; uint32_t occupied; void* field18; void* field20; Entry* entries; };
struct Owner {
    void* field000;
    void* field008;
    void* field010;
    void* field018;
    void* field020;
    void* field028;
    void* field030;
    void* field038;
    void* field040;
    void* field048;
    void* field050;
    void* field058;
    void* field060;
    void* field068;
    void* field070;
    void* field078;
    void* field080;
    void* field088;
    void* field090;
    void* field098;
    void* field0A0;
    void* field0A8;
    void* field0B0;
    void* field0B8;
    void* field0C0;
    void* field0C8;
    void* field0D0;
    void* field0D8;
    void* field0E0;
    void* field0E8;
    void* field0F0;
    void* field0F8;
    void* field100;
    void* field108;
    void* field110;
    void* field118;
    void* field120;
    void* field128;
    void* field130;
    void* field138;
    void* field140;
    void* field148;
    void* field150;
    void* field158;
    void* field160;
    void* field168;
    void* field170;
    void* field178;
    void* field180;
    void* field188;
    void* field190;
    void* field198;
    void* field1A0;
    void* field1A8;
    void* field1B0;
    void* field1B8;
    void* field1C0;
    void* field1C8;
    void* field1D0;
    void* field1D8;
    void* field1E0;
    void* field1E8;
    void* field1F0;
    void* field1F8;
    void* field200;
    void* field208;
    void* field210;
    void* field218;
    void* field220;
    void* field228;
    void* field230;
    void* field238;
    void* field240;
    void* field248;
    void* field250;
    void* field258;
    void* field260;
    void* field268;
    void* field270;
    void* field278;
    void* field280;
    void* field288;
    void* field290;
    void* field298;
    void* field2A0;
    void* field2A8;
    void* field2B0;
    void* field2B8;
    void* field2C0;
    void* field2C8;
    void* field2D0;
    void* field2D8;
    Table* table;
};
void BSTScatterTableKernel_NoOpFunctor(Entry*, uint32_t*);
void TESNPC_ResetFacialBoneValues(Owner* owner)
{
    Table* table = owner->table;
    if (table) {
        Entry* entry = table->entries;
        if (entry) {
            uint32_t count = table->count;
            while (count) {
                --count;
                if (entry->object) {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->key);
                    entry->object = 0;
                }
                ++entry;
            }
        } else {
            table->count = 0;
        }
        table->size = table->count;
        table->occupied = table->count;
    }
}
}   // namespace f4m_1405b4e40

// @f4 0x1405b4eb0
// TESNPC::SetDefaultOutfit   tesnpc.cpp:5836
namespace f4m_1405b4ec0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
	char pad08[0x2a8];
	unsigned __int64 u2b0;
};



void TESNPC_SetDefaultOutfit(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u2b0 = auiArg1;
	apThis->V13(0x1000);
}
}   // namespace f4m_1405b4ec0

// @f4 0x1405b4ed0
// TESNPC::SetSleepOutfit   tesnpc.cpp:5846
namespace f4m_1405b4ee0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
	char pad08[0x2b0];
	unsigned __int64 u2b8;
};



void TESNPC_SetSleepOutfit(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u2b8 = auiArg1;
	apThis->V13(0x2000);
}
}   // namespace f4m_1405b4ee0

// @f4 0x1405b4ef0
// TESNPC::GetDefaultPackList   tesnpc.cpp:827
namespace f4m_1405b4f00 {
// src: reasoned name
struct Defaults {
    char unknown000[0xf0];
    void* value;
};

Defaults* BSTSingletonImplicit_QInstance();

// src: reasoned name
struct Object {
    char unknown000[0x2c0];
    void* value;

    void* TESNPC_GetDefaultPackList() const;
};

// The object's own value, or the default one.
void* Object::TESNPC_GetDefaultPackList() const
{
    void* result = value;
    if (!result)
        result = BSTSingletonImplicit_QInstance()->value;
    return result;
}
}   // namespace f4m_1405b4f00

// @f4 0x1405b4f20
// TESNPC::SetClass   tesnpc.cpp:884
namespace f4m_1405b4f30 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
	char pad08[0x238];
	unsigned __int64 u240;
};



void TESNPC_SetClass(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u240 = auiArg1;
	apThis->V13(0x400);
}
}   // namespace f4m_1405b4f30

// @f4 0x1405b4f40
// TESNPC::GetSkin   tesnpc.cpp:5216
namespace f4m_1405b4f50 {
struct FUN_1405b4f50_Target
{
    uint8_t unk00[0x150];
    void* ptr_150;
    uint8_t unk158[0x60];
    void* ptr_1b8;
};

extern "C" void* TESNPC_GetSkin(FUN_1405b4f50_Target* self)
{
    void* rax_val = self->ptr_150;
    if (rax_val == nullptr)
    {
        void* rcx_val = self->ptr_1b8;
        if (rcx_val != nullptr)
        {
            struct FUN_1405b4f50_SubTarget
            {
                uint8_t unk00[0x60];
                void* ptr_60;
            };
            FUN_1405b4f50_SubTarget* sub_target = (FUN_1405b4f50_SubTarget*)rcx_val;
            rax_val = sub_target->ptr_60;
        }
    }
    return rax_val;
}
}   // namespace f4m_1405b4f50

// @f4 0x1405b4f70
// TESNPC::GetSexFaceOffset   tesnpc.cpp:2205
namespace f4m_1405b4f80 {
// -2.0 for an NPC whose sex is 0, 2.0 otherwise.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: the f4decomp symbol map (TESNPC::GetSex returns the enum SEX)
enum SEX
{
};

// src: RTTI (TESNPC)
class TESNPC
{
public:
    virtual ~TESNPC();

    SEX GetSex();   // src: the f4decomp symbol map
    float TESNPC_GetSexFaceOffset();
};

float TESNPC::TESNPC_GetSexFaceOffset()
{
    if (GetSex() == 0)
        return -2.0f;
    return 2.0f;
}
}   // namespace f4m_1405b4f80

// @f4 0x1405b4fa0
// TESNPC::GetHeadPart   tesnpc.cpp:2211
namespace f4m_1405b4fb0 {
extern uint64_t pPlayer;
uint32_t TESActorBase_GetSex(void);
uint64_t TESRace_GetDefaultHeadPart(int64_t a1, int a2, int a3);

uint64_t TESNPC_GetHeadPart(int64_t a1, int a2)
{
    uint64_t u1;
    uint64_t u2;
    uint32_t u3;
    uint64_t u4;
    uint32_t u5;

    u4 = 0;
    u5 = 0;
    do {
        if (u5 >= (uint32_t)*(uint8_t*)(a1 + 0x2e8)) break;
        u1 = *(uint64_t*)(*(int64_t*)(a1 + 0x2d0) + (uint64_t)u5 * 8);
        if (*(int*)(u1 + 0x74) == a2) {
            u4 = u1;
        }
        u5 = u5 + 1;
    } while (u4 == 0);
    if ((*(int64_t*)(a1 + 0x268) != 0) && (a1 != *(int64_t*)(pPlayer + 0xe0))) {
        u2 = *(uint64_t*)(a1 + 0x1b8);
        u3 = TESActorBase_GetSex();
        return TESRace_GetDefaultHeadPart(u2, u3, a2);
    }
    return u4;
}
}   // namespace f4m_1405b4fb0

// @f4 0x1405b5030
// TESNPC::GetHairColor   tesnpc.cpp:5855
namespace f4m_1405b5040 {
// src: PC_PDB_2019 0x1405b5040 (function name)
// src: PDB 1.10.155 (class, member, method and enumerator names, bases, layouts)

class BGSColorForm;
class TESRace;

// src: PDB 1.10.155
enum SEX
{
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2
};

// src: PDB 1.10.155 (GetSex); a private stand-in until include/ has it
class TESActorBase
{
public:
    virtual ~TESActorBase();

    SEX GetSex() const;

private:
    uint8_t unknown008[0x1A8];
};

// src: PDB 1.10.155 (member, GetRace)
class TESRaceForm
{
public:
    virtual ~TESRaceForm();

    TESRace* GetRace() const { return pFormRace; }

private:
    TESRace* pFormRace;
};

// src: PDB 1.10.155 (members)
class TESRace
{
public:
    struct FaceRelatedData
    {
        uint8_t unknown000[0x28];
        BGSColorForm* pDefaultHairColor;
    };

    uint8_t unknown000[0x698];
    FaceRelatedData* pFaceRelatedData[2];
};

// src: PDB 1.10.155 (bases, members, GetHairColor)
class TESNPC : public TESActorBase, public TESRaceForm
{
public:
    struct HeadRelatedData
    {
        BGSColorForm* pHairColor;
    };

    const BGSColorForm* GetHairColor() const;

private:
    uint8_t unknown1c0[0x88];
    HeadRelatedData* pHeadRelatedData;
};

// The NPC's own hair colour when its head data has one, else the default hair colour of its race for its sex.
const BGSColorForm* TESNPC::GetHairColor() const
{
    const BGSColorForm* hairColor = pHeadRelatedData ? pHeadRelatedData->pHairColor : 0;
    if (!hairColor)
    {
        TESRace* race = GetRace();
        if (race)
        {
            TESRace::FaceRelatedData* faceData = race->pFaceRelatedData[GetSex()];
            hairColor = faceData ? faceData->pDefaultHairColor : 0;
        }
    }
    return hairColor;
}
}   // namespace f4m_1405b5040

// @f4 0x1405b50a0
// TESNPC::SetHairColor   tesnpc.cpp:445
namespace f4m_1405b50b0 {
struct Object;
struct Type1_248;
struct Result1;

struct Object
{
	char pad00[0x248];
	Type1_248* p248;
};

struct Type1_248
{
	unsigned __int64 u0;
};

struct Result1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);

Type1_248* TESNPC_SetHairColor(Object* apThis, unsigned __int64 auiArg1)
{
	if (!apThis->p248)
	{
	if (auiArg1)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x18, 0, false));
	Result1* v0;
	if (r1)
	{
	r1->u0 = 0;
	r1->u8 = 0;
	r1->u10 = 0;
	v0 = r1;
	}
	else
	{
	v0 = 0;
	}
	apThis->p248 = (Type1_248*)v0;
	}
	}
	Type1_248* v1 = apThis->p248;
	if (v1)
	{
	v1->u0 = auiArg1;
	}
	return v1;
}
}   // namespace f4m_1405b50b0

// @f4 0x1405b5130
// TESNPC::GetFacialHairColor   tesnpc.cpp:5866
namespace f4m_1405b5140 {
// src: PC_PDB_2019 0x1405b5140

enum SEX
{
    MALE = 0,
    FEMALE = 1
};

struct BGSColorForm;

struct HeadRelatedData
{
    BGSColorForm* pHairColor;
    BGSColorForm* pFacialHairColor;
};

struct RaceHairDefaults
{
    char unknown00[0x28];
    BGSColorForm* pHairColor;
};

struct TESRace
{
    char unknown000[0x698];
    RaceHairDefaults* pHairDefaults[2];
};

struct TESNPC
{
    char unknown000[0x1b8];
    TESRace* pRace;
    char unknown1c0[0x248 - 0x1c0];
    HeadRelatedData* pHeadRelatedData;

    SEX GetSex();

    const BGSColorForm* GetFacialHairColorOnly() const
    {
        return pHeadRelatedData ? pHeadRelatedData->pFacialHairColor : 0;
    }

    const BGSColorForm* GetHairColor() const
    {
        const BGSColorForm* color = pHeadRelatedData ? pHeadRelatedData->pHairColor : 0;
        if (!color)
        {
            TESRace* race = pRace;
            if (race)
            {
                RaceHairDefaults* defaults = race->pHairDefaults[const_cast<TESNPC*>(this)->GetSex()];
                color = defaults ? defaults->pHairColor : 0;
            }
        }
        return color;
    }

    const BGSColorForm* TESNPC_GetFacialHairColor() const;
};

const BGSColorForm* TESNPC::TESNPC_GetFacialHairColor() const
{
    const BGSColorForm* facialColor = GetFacialHairColorOnly();
    if (facialColor)
        return facialColor;
    return GetHairColor();
}
}   // namespace f4m_1405b5140

// @f4 0x1405b51b0
// TESNPC::SetFacialHairColor   tesnpc.cpp:457
namespace f4m_1405b51c0 {
// The object owning the lazily allocated record.  src: reasoned name
struct Object
{
    uint8_t pad000[0x248];
    void*   field248;   // +0x248
};

// The lazily allocated record.  src: reasoned name
struct Entry
{
    void* field0;    // +0x00
    void* field8;    // +0x08
    void* field10;   // +0x10
};

// The heap and its file/line info.  src: reasoned name
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint8_t DAT_1438cce00[];

extern "C" void MemoryManager_UpdateInitState(void* heap, void* info);
extern "C" void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t flags, uint32_t align);

// Allocates the record on first use and stores the argument.  src: reasoned name
void TESNPC_SetFacialHairColor(Object* self, void* argument)
{
    if (self->field248 == NULL && argument != NULL)
    {
        if (*(int32_t*)DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);

        Entry* entry = (Entry*)MemoryManager_Allocate(DAT_1438cc980, 0x18, 0, 0);
        if (entry != NULL)
        {
            entry->field0 = 0;
            entry->field8 = 0;
            entry->field10 = 0;
        }
        else
        {
            entry = NULL;
        }
        self->field248 = entry;
    }

    Entry* entry = (Entry*)self->field248;
    if (entry != NULL)
        entry->field8 = argument;
}
}   // namespace f4m_1405b51c0

// @f4 0x1405b5240
// TESNPC::SetFaceDetails   tesnpc.cpp:469
namespace f4m_1405b5250 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern void MemoryManager_UpdateInitState(void *cbuffer, unsigned *initState);
extern void *MemoryManager_Allocate(void *cbuffer, unsigned size, unsigned alignment, bool clear);

struct HeadRelatedData
{
    void *pHairColor;
    void *pFacialHairColor;
    void *pFaceDetails;
};

struct TESNPC
{
    char pad0[0x248];
    HeadRelatedData *pHeadRelatedData;

    // src: PDB 1.10.155
    void SetFaceDetails(void *apFaceDetails);
};

void TESNPC::SetFaceDetails(void *apFaceDetails)
{
    if (pHeadRelatedData == nullptr && apFaceDetails != nullptr)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

        HeadRelatedData *data = (HeadRelatedData *)MemoryManager_Allocate(DAT_1438cc980, 0x18, 0, false);
        if (data != nullptr)
        {
            data->pHairColor = nullptr;
            data->pFacialHairColor = nullptr;
            data->pFaceDetails = nullptr;
        }
        else
        {
            data = nullptr;
        }
        pHeadRelatedData = data;
    }

    HeadRelatedData *headData = pHeadRelatedData;
    if (headData != nullptr)
        headData->pFaceDetails = apFaceDetails;
}
}   // namespace f4m_1405b5250

// @f4 0x1405b5720
// TESNPC::GetHeadPart   tesnpc.cpp:6195
namespace f4m_1405b5730 {
// A head part.  src: PC_PDB_2019 BGSHeadPart
class BGSHeadPart {
public:
    // The kind of a head part.  src: PC_PDB_2019 BGSHeadPart::HeadPartType
    enum HeadPartType {
        HPT_MISC = 0
    };

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    char cFlags;
    HeadPartType eType;
};

// A non-player character.  src: PC_PDB_2019 TESNPC
class TESNPC {
public:
    BGSHeadPart* GetHeadPart(BGSHeadPart::HeadPartType aeType);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    BGSHeadPart** pHeadPartsA;
    void* pMorphRegionSliderValuesA;
    void* pFacialBoneRegionSliderValues;
    unsigned char uiNumHeadParts;
};

// Returns the character's head part of a type, or null.  src: PC_PDB_2019 0x1405b5730
BGSHeadPart* TESNPC::GetHeadPart(BGSHeadPart::HeadPartType aeType)
{
    BGSHeadPart* pPart = nullptr;
    for (uint32_t i = 0; !pPart && i < uiNumHeadParts; ++i) {
        BGSHeadPart* pHeadPart = pHeadPartsA[i];
        if (pHeadPart && pHeadPart->eType == aeType) {
            pPart = pHeadPart;
        }
    }
    return pPart;
}
}   // namespace f4m_1405b5730

// @f4 0x1405b5770
// TESNPC::CanUseHeadPart   tesnpc.cpp:5231
namespace f4m_1405b5780 {
enum SEX { SEX_MALE, SEX_FEMALE };

struct Other_1405b5780
{
    char pad00[0x70];
    signed char flags;      // 0x70
};

class TESNPC
{
public:
    SEX GetSex();

    bool TESNPC_CanUseHeadPart(Other_1405b5780* other);

    char pad00[0x1b8];
    void* unknown1b8;       // 0x1b8
};

bool BGSHeadPart_GetIsValidForRace(Other_1405b5780* other, void* arg);

bool TESNPC::TESNPC_CanUseHeadPart(Other_1405b5780* other)
{
    if (other && BGSHeadPart_GetIsValidForRace(other, unknown1b8))
    {
        bool result;
        if (GetSex() == SEX_MALE)
            result = ((~((uint32_t)other->flags >> 2)) & 1) != 0;
        else
            result = ((~((uint32_t)other->flags >> 1)) & 1) != 0;
        if (result)
            return true;
    }
    return false;
}
}   // namespace f4m_1405b5780

// @f4 0x1405b57e0
// TESNPC::GetFaceCustomizationTextureFileName   tesnpc.cpp:2630
namespace f4m_1405b57f0 {
struct SourceFile
{
    const char* Filename() const
    {
        const size_t filenameOffset = 0x70;
        return reinterpret_cast<const char*>(this) + filenameOffset;
    }
};

struct FaceTemplate
{
    void* dispatch;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;

    FaceTemplate* Parent() const
    {
        const size_t parentOffset = 0x270;
        return *reinterpret_cast<FaceTemplate* const*>(reinterpret_cast<const char*>(this) + parentOffset);
    }

    FaceTemplate* Root()
    {
        FaceTemplate* root = this;
        while (FaceTemplate* parent = root->Parent())
            root = parent;
        return root;
    }
};

SourceFile* TESForm_GetFile(FaceTemplate* form, uint32_t fileIndex);
bool TESFile_GetSmallFile(SourceFile* file);
int BSsprintf(char* output, size_t capacity, const char* format, ...);

bool TESNPC_GetFaceCustomizationTextureFileName(FaceTemplate* face, char* output, uint32_t capacity, uint32_t textureType)
{
    while (face->Parent())
        face = face->Root();

    SourceFile* file = TESForm_GetFile(face, 0);
    if (file)
    {
        const char* filename = file->Filename();
        const uint32_t formMask = TESFile_GetSmallFile(file) ? 0xfff : 0xffffff;
        switch (textureType)
        {
        case 0:
            BSsprintf(output, capacity, "data\\Textures\\Actors\\Character\\FaceCustomization\\%s\\%08X_d.dds", filename, face->formId & formMask);
            break;
        case 1:
            BSsprintf(output, capacity, "data\\Textures\\Actors\\Character\\FaceCustomization\\%s\\%08X_msn.dds", filename, face->formId & formMask);
            break;
        case 7:
            BSsprintf(output, capacity, "data\\Textures\\Actors\\Character\\FaceCustomization\\%s\\%08X_s.dds", filename, face->formId & formMask);
            break;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1405b57f0

// @f4 0x1405b5ba0
// TESNPC::GetBodyTextureSet   tesnpc.cpp:5353
namespace f4m_1405b5bb0 {
class BGSTextureSet;
class TESForm;
enum SEX : int;
enum BIPED_OBJECT : int;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm* owner);
    virtual void UnknownComponentOperation();
    virtual void CopyComponent(BaseFormComponent* source);
};

class BGSBipedObjectForm : public BaseFormComponent {
public:
    virtual bool ContainsBipedObject(BIPED_OBJECT) const;

    unsigned int bipedModelData;
};

class TESObjectARMA {
    unsigned char formAndRace[48];
public:
    BGSBipedObjectForm bipedObjectForm;
    unsigned char modelState[400];
    BGSTextureSet* pSkinTexturesA[2];
};

template<class T>
class BSTArrayConstIterator {
    const T* pCurrent;
public:
    BSTArrayConstIterator(const T* current) : pCurrent(current) {}
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }
    bool operator!=(const BSTArrayConstIterator& other) const { return pCurrent != other.pCurrent; }
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const {
        return size == 0 ? nullptr : static_cast<const T*>(this->data);
    }
    BSTArrayConstIterator<T> end() const {
        return size == 0 ? nullptr : static_cast<const T*>(this->data) + size;
    }
};

class TESObjectARMO {
    unsigned char armorState[680];
public:
    struct ArmorAddon {
        unsigned short usIndex;
        TESObjectARMA* pArmorAddon;
    };

    BSTArray<ArmorAddon> ModelArray;
};

class TESRace {
    unsigned char formState[96];
public:
    TESObjectARMO* pFormSkin;
    unsigned char raceState[348];
    BIPED_OBJECT eBodyObject;
};

class TESNPC {
    unsigned char actorState[336];
public:
    TESObjectARMO* pFormSkin;
    unsigned char actorStateAfterSkin[96];
    TESRace* pRace;

    // src: PC_PDB_2019 0x1405b4f50
    TESObjectARMO* GetSkin() const {
        TESObjectARMO* skin = pFormSkin;
        if (!skin && pRace)
            skin = pRace->pFormSkin;
        return skin;
    }

    SEX GetSex();
    BGSTextureSet* GetBodyTextureSet() const;
};

// src: PC_PDB_2019 0x1405b5bb0
BGSTextureSet* TESNPC::GetBodyTextureSet() const
{
    BGSTextureSet* result = nullptr;
    if (const TESObjectARMO* skin = GetSkin()) {
        for (const auto addon : skin->ModelArray) {
            TESObjectARMA* armorAddon = addon.pArmorAddon;
            if (armorAddon && armorAddon->bipedObjectForm.ContainsBipedObject(pRace->eBodyObject)) {
                BGSTextureSet* texture = armorAddon->pSkinTexturesA[const_cast<TESNPC*>(this)->GetSex()];
                // Q14: A direct return here uses a different epilogue.
                result = texture ? texture : armorAddon->pSkinTexturesA[0];
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_1405b5bb0

// @f4 0x1405b5ca0
// TESNPC::ApplyWeightFaceMorph   tesnpc.cpp:5009
namespace f4m_1405b5cb0 {
// Does nothing (an empty override or callback).
void TESNPC_ApplyWeightFaceMorph()
{
}
}   // namespace f4m_1405b5cb0

// @f4 0x1405b5cb0
// TESNPC::ApplyWeightFaceMorph   tesnpc.cpp:5019
namespace f4m_1405b5cc0 {
// Does nothing (an empty override or callback).
void TESNPC_ApplyWeightFaceMorph_2()
{
}
}   // namespace f4m_1405b5cc0

// @f4 0x1405b5cc0
// TESNPC::ApplyAllCustomizationMorphs   tesnpc.cpp:5024
namespace f4m_1405b5cd0 {
class BGSHeadPart;
class BSFaceGenNiNode;
class TESRace;
class TESNPC;
template <class T> class BSScrapArray;

struct MorphEntry {
    unsigned morphID;
    float weight;
    MorphEntry* next;
};

static inline bool IsOccupiedOrEnd(MorphEntry* entry, MorphEntry* end)
{
    return entry >= end || entry->next != 0;
}

struct MorphSliderMap {
    char pad00[0xC];
    unsigned capacity;
    char pad10[0x18];
    MorphEntry* entries;
};

struct ApplyMorph {
    TESRace** race;
    const TESNPC* npc;
    const BSScrapArray<BGSHeadPart*>* headParts;
    BSFaceGenNiNode** node;
};

extern "C" int lambda_7372973e_op_call(ApplyMorph*, unsigned, float);

class TESNPC {
public:
    char pad00[0x1B8];
    TESRace* race;
    char pad1C0[0x138];
    MorphSliderMap* pMorphSliderValues;

    void ApplyAllCustomizationMorphs(const BSScrapArray<BGSHeadPart*>& arHeadPartA, BSFaceGenNiNode* apHeadNode) const;
};

// src: PC_PDB_2019 0x1405b5cd0
void TESNPC::ApplyAllCustomizationMorphs(const BSScrapArray<BGSHeadPart*>& arHeadPartA, BSFaceGenNiNode* apHeadNode) const
{
    TESRace* prace = race;
    if (!prace || !pMorphSliderValues)
        return;

    ApplyMorph apply;
    MorphSliderMap* map = pMorphSliderValues;
    // Q14: Preserve the order of the visitor captures and the first entry lookup.
    apply.npc = this;
    apply.node = &apHeadNode;
    MorphEntry* first = map->entries;
    apply.race = &prace;
    apply.headParts = &arHeadPartA;

    MorphEntry* current = 0;
    MorphEntry* limit = 0;
    if (first) {
        current = first;
        limit = current + map->capacity;
        while (!IsOccupiedOrEnd(current, limit))
            ++current;
    }
    MorphEntry* end = 0;
    if (first)
        end = first + map->capacity;

    int result = 1;
    while (current != end && result == 1) {
        result = lambda_7372973e_op_call(&apply, current->morphID, current->weight);
        do {
            ++current;
        } while (current < limit && !current->next);
    }
}
}   // namespace f4m_1405b5cd0

// @f4 0x1405b6f30
// TESNPC::GetActivateOverrideText   tesnpc.cpp:7414
namespace f4m_1405b6f40 {
struct HashEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    HashEntry* next;
};

extern HashEntry* DAT_1437153c0;
extern uint32_t DAT_1437153a4;
extern HashEntry* DAT_1437153b0;

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, int seed);
void BSFixedStringCS_op_assign(void* dst, void* src);

struct Source {
    uint8_t pad0[0x14];
    uint32_t id;
};

bool TESNPC_GetActivateOverrideText(Source* src, void* dst)
{
    uint32_t key = src->id;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    HashEntry* found = 0;
    HashEntry* table = DAT_1437153c0;
    if (table) {
        HashEntry* e = (HashEntry*)((uint8_t*)table + (uint64_t)((DAT_1437153a4 - 1) & hash) * 24);
        if (e && e->next) {
            HashEntry* end = DAT_1437153b0;
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != end);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSFixedStringCS_op_assign(dst, (uint8_t*)found + 8);
    }
    return ok;
}
}   // namespace f4m_1405b6f40

// @f4 0x1405b7490
// TESNPC::CalculateDoFavor   tesnpc.cpp:3709
namespace f4m_1405b74a0 {
class Actor;
class BGSDialogueBranch;
class TESFaction;
class TESObjectREFR;

enum COMMAND_REFUSAL_TYPE { kAllowCommand = 0, kRefuseActorTarget = 1, kRefuseCrime = 3 };
enum FIGHT_REACTION { kAlly = 2, kFriend = 3 };
enum DIALOGUE_TYPE { kFavor = 4 };
enum DIALOGUE_SUBTYPE { kFavorRefusal = 0x14, kFavorMoralRefusal = 0x16 };

class AIProcess {
public:
    bool ProcessGreet(Actor* actor, DIALOGUE_TYPE type, DIALOGUE_SUBTYPE subtype, TESObjectREFR* target,
                      BGSDialogueBranch* branch, bool force, bool allowCombat, bool command, bool forceSubtitle);
    void SetPCapLineFired(bool fired);
};

class TESObjectREFR {
public:
    bool IsDead(bool includeDying) const { return vtable->isDead(this, includeDying); }

private:
    struct VTable {
        const void* precedingEntries[0x600 / sizeof(void*)];
        bool (*isDead)(const TESObjectREFR*, bool);
    };
    const VTable* vtable;
    unsigned char referenceData[0x110 - sizeof(void*)];
};

class Actor : public TESObjectREFR {
public:
    FIGHT_REACTION GetFactionFightReaction(Actor* target);
    TESFaction* GetCrimeTrackingFaction() const;
    bool IsMount() const { return (uiFlags >> 1 & 1) != 0; }

private:
    unsigned char beforeCurrentProcess[0x300 - 0x110];

public:
    AIProcess* pCurrentProcess;

private:
    unsigned char beforeFlags[0x43c - 0x308];
    uint32_t uiFlags;
};

class PlayerCharacter : public Actor {};
extern "C" PlayerCharacter* pPlayer;

class TESNPC {
public:
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor* commandedActor, bool crime, TESObjectREFR* target,
                                                 float crimeAmount) const;
};

// src: PC_PDB_2019 0x1405b74a0
COMMAND_REFUSAL_TYPE TESNPC::CalculateDoFavor(Actor* commandedActor, bool, TESObjectREFR* target,
                                             float crimeAmount) const {
    if (target && !target->IsDead(true) && !static_cast<Actor*>(target)->IsMount()) {
        Actor* targetActor = static_cast<Actor*>(target);
        const FIGHT_REACTION reaction = commandedActor->GetFactionFightReaction(targetActor);
        if (reaction == kAlly || reaction == kFriend) {
            commandedActor->pCurrentProcess->ProcessGreet(commandedActor, kFavor, kFavorRefusal, pPlayer,
                                                          nullptr, false, false, true, false);
            commandedActor->pCurrentProcess->SetPCapLineFired(false);
            return kRefuseActorTarget;
        }
        if (targetActor->GetCrimeTrackingFaction() && crimeAmount > 0.0f) {
            commandedActor->pCurrentProcess->ProcessGreet(commandedActor, kFavor, kFavorMoralRefusal, pPlayer,
                                                          nullptr, false, false, true, false);
            return kRefuseCrime;
        }
    }
    return kAllowCommand;
}
}   // namespace f4m_1405b74a0

// @f4 0x1405b75d0
// TESNPC::ClearStaticData   tesnpc.cpp:7420
namespace f4m_1405b75e0 {
// addr: 0x1405b75e0
// src: public symbol PC_PDB_2019 0x1405b75e0

struct BSFixedStringCS_1405b75e0 {
    const char* data;
};

struct Entry_1405b75e0 {
    uint64_t key;
    BSFixedStringCS_1405b75e0 value;
    Entry_1405b75e0* next;
};

struct ValueSlot_1405b75e0 {
    BSFixedStringCS_1405b75e0 value;
    Entry_1405b75e0* next;
    uint64_t key;
};

extern Entry_1405b75e0* DAT_1437153c0;
extern uint64_t DAT_1437153a4;
extern uint32_t DAT_1437153ac;
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

extern "C" void BSTScatterTableKernel_NoOpFunctor_2(const void* key, void* value);
extern "C" void MemoryManager_UpdateInitState(void* pool, int* initState);
extern "C" void MemoryManager_Deallocate(void* pool, void* block, bool aligned);
extern "C" void BSFixedStringCS_dtor(BSFixedStringCS_1405b75e0* str);

void TESNPC_ClearStaticData()
{
    Entry_1405b75e0* entries = DAT_1437153c0;
    if (entries) {
        uint32_t count = (uint32_t)DAT_1437153a4;
        if (count) {
            ValueSlot_1405b75e0* slot = (ValueSlot_1405b75e0*)&entries->value;
            do {
                --count;
                if (slot->next) {
                    BSTScatterTableKernel_NoOpFunctor_2(entries, slot);
                    slot->next = 0;
                    BSFixedStringCS_dtor(&slot->value);
                }
                ++entries;
                ++slot;
            } while (count);
            entries = DAT_1437153c0;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, entries, false);
        DAT_1437153c0 = 0;
    }
    DAT_1437153a4 = 0;
    DAT_1437153ac = 0;
}
}   // namespace f4m_1405b75e0

// @f4 0x1405b80c0
// TESNPC::UpdateAttachPointsFromRace   tesnpc.cpp:2849
namespace f4m_1405b80d0 {
struct Source_1405b80d0 {
    uint8_t unk000[0x390];
    uint16_t* entries;      
    uint32_t count;         
};

struct Target_1405b80d0 {
    uint8_t unk000[0x1b8];
    Source_1405b80d0* source;   
    uint8_t unk1c0[0x68];
    uint8_t list228;            
};

void* BGSKeyword_GetTypedKeywordByIndex(int kind, uint16_t id);
void BGSTypedKeywordValueArray_RemoveKeyword(void* list, void* item);
void BGSTypedKeywordValueArray_AddKeyword(void* list, void* item);

void TESNPC_UpdateAttachPointsFromRace(Target_1405b80d0* target, Source_1405b80d0* source)
{
    Source_1405b80d0* previous = target->source;
    if (previous == source)
        return;

    if (source != 0) {
        for (uint32_t i = 0; i < source->count; ++i) {
            void* item = BGSKeyword_GetTypedKeywordByIndex(2, source->entries[i]);
            BGSTypedKeywordValueArray_RemoveKeyword(&target->list228, item);
        }
    }

    if (previous != 0) {
        for (uint32_t i = 0; i < previous->count; ++i) {
            void* item = BGSKeyword_GetTypedKeywordByIndex(2, previous->entries[i]);
            BGSTypedKeywordValueArray_AddKeyword(&target->list228, item);
        }
    }
}
}   // namespace f4m_1405b80d0

// @f4 0x1405b8d10
// TESNPC::UnClone3D   tesnpc.cpp:3277
namespace f4m_1405b8d20 {
void TESObject_UnClone3D();

void TESNPC_UnClone3D(void)
{
    TESObject_UnClone3D();
    return;
}
}   // namespace f4m_1405b8d20

// @f4 0x1405b8d20
// TESNPC::InitValues   tesnpc.cpp:2230
namespace f4m_1405b8d30 {
extern "C" void TESNPC_AutoCalcSkillsAttributes(void* self);

struct Cls_1405b8d30 {
    void** vtable;
    uint8_t unk08[0x1b0];
    void* ptr1b8;
    uint8_t unk1c0[0x80];
    void* ptr240;
};

extern "C" void TESNPC_InitValues(Cls_1405b8d30* self)
{
    if (self->ptr1b8 == nullptr) {
        return;
    }
    if (self->ptr240 == nullptr) {
        return;
    }
    typedef bool (*Fn260)(Cls_1405b8d30*);
    if ((reinterpret_cast<Fn260>(self->vtable[0x260 / 8]))(self)) {
        TESNPC_AutoCalcSkillsAttributes(self);
    }
    typedef void (*Fn68)(Cls_1405b8d30*, uint32_t);
    reinterpret_cast<Fn68>(self->vtable[0x68 / 8])(self, 0x208);
}
}   // namespace f4m_1405b8d30

// @f4 0x1405b8d80
// TESNPC::InitParts   tesnpc.cpp:3452
namespace f4m_1405b8d90 {
class NiAVObject;
class BSFaceGenNiNode;
class TESForm;
class TESObjectARMO;
class TESRace {
public:
  char raceData[0x60];
  TESObjectARMO *pSkin;
};
enum SEX { SEX_MALE, SEX_FEMALE };
enum ENUM_FORM_ID { kNONE = 0, kALCH = 0x2b };
enum RESET_3D_FLAGS { RESET_3D_MODEL = 1, RESET_3D_HEAD = 0x800 };
namespace BGSBodyPartDefs {
enum LIMB_ENUM { LIMB_TORSO, LIMB_HEAD1 };
}

struct BIPOBJECT {
  TESForm *parent;
  char objectData[0x50];
};
class BipedAnim {
public:
  char animHeader[0xf30];
  BIPOBJECT object[44];
  void InitNaked(TESRace *apRace, TESObjectARMO *apSkin, SEX aeSex);
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer {
public:
  T *pObject;
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedAnimPtr;

class DismemberedLimb;
class ExtraDismemberedLimbs {
public:
  char extraHeader[0x30];
  unsigned int uiLimbCount;
  DismemberedLimb *GetDismemberedLimb(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};
class ExtraDataList {
public:
  ExtraDismemberedLimbs *GetDismembermentExtra();
};

struct ProcessCachedValues {
  char cachedHeader[0x24];
  unsigned int uiFlags;
  bool IsNoWeapon() const { return (uiFlags >> 21) & 1; }
};
class AIProcess {
public:
  char processHeader[0x18];
  ProcessCachedValues *GetCachedValues() {
    return middleHigh ? reinterpret_cast<ProcessCachedValues *>(&cachedBase) : 0;
  }
  char cachedBase[8];
  void *middleHigh;
  void Set3DUpdateFlag(RESET_3D_FLAGS aeFlag);
  bool Get3DUpdateFlag(RESET_3D_FLAGS aeFlag) const;
};

class TESObjectREFR {
public:
  virtual ~TESObjectREFR();
  char formData[0x12];
  unsigned char formType;
  char refrData[0x100 - 0x1b];
  ExtraDataList *extraList;
  char refrData2[0x300 - 0x108];
  virtual NiAVObject *Get3D() const;
  void InitDefaultWorn(bool abWeapon, bool abAllowChanges);
  void InitWorn(const BipedAnimPtr &aspBipedAnim);
  void InitFavorites(const BipedAnimPtr &aspBipedAnim, ENUM_FORM_ID aeFormType);
  void FixDisplayedHeadParts(BSFaceGenNiNode *apFaceNode, bool abAllowDismembered,
                             bool abEnableAllSegments);
};
class Actor : public TESObjectREFR {
public:
  AIProcess *currentProcess;
  AIProcess *GetCurrentProcess() const { return currentProcess; }
};
class PlayerCharacter {
public:
  virtual ~PlayerCharacter();
  virtual void vpad0();
  virtual void vpad1();
  virtual void vpad2();
  virtual void vpad3();
  virtual void vpad4();
  virtual void vpad5();
  virtual void vpad6();
  virtual void vpad7();
  virtual void vpad8();
  virtual void vpad9();
  virtual void vpad10();
  virtual void vpad11();
  virtual void vpad12();
  virtual void vpad13();
  virtual void vpad14();
  virtual void vpad15();
  virtual void vpad16();
  virtual void vpad17();
  virtual void vpad18();
  virtual void vpad19();
  virtual void vpad20();
  virtual void vpad21();
  virtual void vpad22();
  virtual void vpad23();
  virtual void vpad24();
  virtual void vpad25();
  virtual void vpad26();
  virtual void vpad27();
  virtual void vpad28();
  virtual void vpad29();
  virtual void vpad30();
  virtual void vpad31();
  virtual void vpad32();
  virtual void vpad33();
  virtual void vpad34();
  virtual void vpad35();
  virtual void vpad36();
  virtual void vpad37();
  virtual void vpad38();
  virtual void vpad39();
  virtual void vpad40();
  virtual void vpad41();
  virtual void vpad42();
  virtual void vpad43();
  virtual void vpad44();
  virtual void vpad45();
  virtual void vpad46();
  virtual void vpad47();
  virtual void vpad48();
  virtual void vpad49();
  virtual void vpad50();
  virtual void vpad51();
  virtual void vpad52();
  virtual void vpad53();
  virtual void vpad54();
  virtual void vpad55();
  virtual void vpad56();
  virtual void vpad57();
  virtual void vpad58();
  virtual void vpad59();
  virtual void vpad60();
  virtual void vpad61();
  virtual void vpad62();
  virtual void vpad63();
  virtual void vpad64();
  virtual void vpad65();
  virtual void vpad66();
  virtual void vpad67();
  virtual void vpad68();
  virtual void vpad69();
  virtual void vpad70();
  virtual void vpad71();
  virtual void vpad72();
  virtual void vpad73();
  virtual void vpad74();
  virtual void vpad75();
  virtual void vpad76();
  virtual void vpad77();
  virtual void vpad78();
  virtual void vpad79();
  virtual void vpad80();
  virtual void vpad81();
  virtual void vpad82();
  virtual void vpad83();
  virtual void vpad84();
  virtual void vpad85();
  virtual void vpad86();
  virtual void vpad87();
  virtual void vpad88();
  virtual void vpad89();
  virtual void vpad90();
  virtual void vpad91();
  virtual void vpad92();
  virtual void vpad93();
  virtual void vpad94();
  virtual void vpad95();
  virtual void vpad96();
  virtual void vpad97();
  virtual void vpad98();
  virtual void vpad99();
  virtual void vpad100();
  virtual void vpad101();
  virtual void vpad102();
  virtual void vpad103();
  virtual void vpad104();
  virtual void vpad105();
  virtual void vpad106();
  virtual void vpad107();
  virtual void vpad108();
  virtual void vpad109();
  virtual void vpad110();
  virtual void vpad111();
  virtual void vpad112();
  virtual void vpad113();
  virtual void vpad114();
  virtual void vpad115();
  virtual void vpad116();
  virtual void vpad117();
  virtual void vpad118();
  virtual void vpad119();
  virtual void vpad120();
  virtual void vpad121();
  virtual void vpad122();
  virtual void vpad123();
  virtual void vpad124();
  virtual void vpad125();
  virtual void vpad126();
  virtual void vpad127();
  virtual void vpad128();
  virtual void vpad129();
  virtual void vpad130();
  virtual void vpad131();
  virtual void vpad132();
  virtual void vpad133();
  virtual void vpad134();
  virtual void vpad135();
  virtual void vpad136();
  virtual void vpad137();
  virtual void vpad138();
  virtual void vpad139();
  virtual void vpad140();
  virtual void vpad141();
  virtual void vpad142();
  virtual void vpad143();
  virtual void vpad144();
  virtual void vpad145();
  virtual void vpad146();
  virtual void vpad147();
  virtual void vpad148();
  virtual void vpad149();
  virtual void vpad150();
  virtual void vpad151();
  virtual void vpad152();
  virtual void vpad153();
  virtual void vpad154();
  virtual void vpad155();
  virtual void vpad156();
  virtual void vpad157();
  virtual void vpad158();
  virtual void vpad159();
  virtual const BipedAnimPtr &GetBiped(bool abFirstPerson);
};
extern TESObjectREFR *TESObjectREFR_pPlayerRefr;
extern bool DAT_1437154d8;
extern PlayerCharacter *pPlayer;

class TESActorBase {
public:
  virtual ~TESActorBase();
  char actorBaseData[0x68];
  union { unsigned int uiActorFlags; struct { unsigned int bFemale : 1; } actorFlags; };
  char actorBaseData2[0x150 - 0x74];
  TESObjectARMO *pSkin;
  char actorBaseData3[0x1b8 - 0x158];
  TESRace *pRace;
  bool ShouldRunInitDefaultWorn(TESObjectREFR *apRef);
  bool IsFemale() const { return (uiActorFlags & 1) != 0; }
  SEX GetSex() const { return static_cast<SEX>(IsFemale()); }
};

class TESNPC : public TESActorBase {
public:
  TESObjectARMO *GetSkin() const {
    TESObjectARMO *pskin = pSkin;
    if (!pskin && pRace)
      pskin = pRace->pSkin;
    return pskin;
  }
  void InitParts(TESObjectREFR *apRef, const BipedAnimPtr &aspBipedAnim,
                 bool abForceInitDefaultWorn);
};

// src: PC_PDB_2019 0x1405b8d90
void TESNPC::InitParts(TESObjectREFR *apRef, const BipedAnimPtr &aspBipedAnim,
                       bool abForceInitDefaultWorn) {
  if (aspBipedAnim && !abForceInitDefaultWorn) {
    for (unsigned int i = 0; i < 44; ++i) {
      if (aspBipedAnim->object[i].parent)
        return;
    }
  }
  Actor *pactor = apRef->formType == 0x41 ? static_cast<Actor *>(apRef) : 0;
  AIProcess *pprocess = pactor ? pactor->GetCurrentProcess() : 0;
  if (pprocess) {
    pprocess->Set3DUpdateFlag(RESET_3D_MODEL);
    if (pactor) {
      ExtraDismemberedLimbs *plimbs = pactor->extraList->GetDismembermentExtra();
      if (plimbs && plimbs->uiLimbCount > 0)
        pprocess->Set3DUpdateFlag(RESET_3D_HEAD);
    }
  }
  if ((!apRef->TESObjectREFR::Get3D() || abForceInitDefaultWorn) &&
      (ShouldRunInitDefaultWorn(apRef) || abForceInitDefaultWorn)) {
    bool bweapon = true;
    if (pprocess) {
      ProcessCachedValues *pcached = pprocess->GetCachedValues();
      if (pcached && pcached->IsNoWeapon())
        bweapon = false;
    }
    apRef->InitDefaultWorn(bweapon, false);
  }
  if (aspBipedAnim)
    aspBipedAnim->InitNaked(pRace, GetSkin(), GetSex());
  apRef->InitWorn(aspBipedAnim);
  if (apRef == TESObjectREFR_pPlayerRefr && !DAT_1437154d8)
    apRef->InitFavorites(aspBipedAnim, kALCH);
  if (pprocess && pprocess->Get3DUpdateFlag(RESET_3D_HEAD)) {
    ExtraDismemberedLimbs *plimbs = pactor->extraList->GetDismembermentExtra();
    if (plimbs && plimbs->GetDismemberedLimb(BGSBodyPartDefs::LIMB_HEAD1))
      return;
  }
  if (aspBipedAnim.pObject != pPlayer->GetBiped(true).pObject)
    apRef->FixDisplayedHeadParts(0, false, true);
}
}   // namespace f4m_1405b8d90

// @f4 0x1405b8f80
// TESNPC::GetFaceGenGeomFileName   tesnpc.cpp:3563
namespace f4m_1405b8f90 {
struct TESFile;
struct TESForm;
struct TESNPC;

extern char DAT_142cbae18[];

TESFile* TESForm_GetFile(TESForm* form, int mode);
bool TESFile_GetSmallFile(TESFile* file);
int BSsprintf(char* buffer, uint64_t size, const char* format, ...);

struct TESNPC
{
    uint8_t pad0[0x14];
    uint32_t flags;
    uint8_t pad18[0x258];
    TESNPC* faceNPC;
    uint8_t pad278[0x30];

    bool GetFaceGenGeomFileName(char* apFileName) const;
};

// src: PC_PDB_2019 0x1405b8f90
bool TESNPC::GetFaceGenGeomFileName(char* apFileName) const
{
    const TESNPC* npc = this;
    while (npc->faceNPC != 0)
    {
        const TESNPC* next = npc;
        while (next->faceNPC != 0)
            next = next->faceNPC;
        npc = next;
    }

    TESFile* file = TESForm_GetFile((TESForm*)npc, 0);
    if (file == 0)
        return false;

    uint32_t flags = npc->flags;
    bool ok = TESFile_GetSmallFile(file);
    uint32_t mask = (ok ? 0xFFFu : 0xFFFFFFu) & flags;
    BSsprintf(apFileName, 0x104, DAT_142cbae18, (char*)file + 0x70, mask);
    return true;
}
}   // namespace f4m_1405b8f90

// @f4 0x1405b9040
// TESNPC::GenerateFlattenedHeadPartArray   tesnpc.cpp:3627
namespace f4m_1405b9050 {
class BGSHeadPart;
template <class T>
class BSScrapArray;

// src: PC_PDB_2019 0x1405cd410
namespace BSContainer {
enum ForEachResult {
    Stop,
    Continue
};
}

// src: PC_PDB_2019 0x1405cd410
namespace TESNPCHelper {
struct MergeHeadPartsFunctor {
    BSScrapArray<BGSHeadPart*>& headParts; // src: reasoned, destination of the merge
    unsigned int& usedFlags; // src: reasoned, head part types already merged

    BSContainer::ForEachResult operator()(BGSHeadPart* headPart) const;
};
}

enum SEX : int;

// src: reasoned, array of default head parts in race face data
template <class T>
class BSTArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase arrayBase;
};

// src: PC_PDB_2019 0x140602bf0
class TESRace {
public:
    // src: PC_PDB_2019 0x140607030
    struct FaceRelatedData {
        std::aligned_storage<0x30, 8>::type faceMorphData; // src: reasoned, preceding face data
        BSTArray<BGSHeadPart*>* headParts; // src: reasoned, default head parts
    };

    std::aligned_storage<0x698, 8>::type raceFormData; // src: reasoned, preceding race data
    FaceRelatedData* faceRelatedData[2]; // src: reasoned, face data for each sex
};

// src: PC_PDB_2019 0x1405b9050
class TESNPC {
public:
    SEX GetSex(); // src: PC_PDB_2019 0x1405a2560
    bool QUsingAlternateHeadPartList() const; // src: PC_PDB_2019 0x1405c0110
    static BGSHeadPart** GetAlternateHeadPartList(const TESNPC* npc); // src: PC_PDB_2019 0x1405c0230
    static unsigned int GetAlternateHeadPartListSize(const TESNPC* npc); // src: PC_PDB_2019 0x1405c02e0
    void GenerateFlattenedHeadPartArray(BSScrapArray<BGSHeadPart*>& arScrapHeadPartA) const;

    std::aligned_storage<432, 8>::type actorBase;
    const void* raceFormVtable;
    TESRace* pRace;
    std::aligned_storage<56, 8>::type overridePackCollection;
    std::aligned_storage<16, 8>::type forcedLocRefType;
    std::aligned_storage<16, 8>::type nativeTerminalForm;
    std::aligned_storage<8, 8>::type menuOpenCloseEventSink;
    std::aligned_storage<176, 8>::type npcDataBeforeHeadParts;
    BGSHeadPart** pHeadPartsA;
    std::aligned_storage<16, 8>::type sliderData;
    unsigned char uiNumHeadParts;
};

// src: PC_PDB_2019 0x1405b9050
void TESNPC::GenerateFlattenedHeadPartArray(BSScrapArray<BGSHeadPart*>& arScrapHeadPartA) const
{
    BGSHeadPart** headParts = pHeadPartsA;
    unsigned int numHeadParts = uiNumHeadParts;
    unsigned int uiusedFlags = 0;
    TESNPCHelper::MergeHeadPartsFunctor doMergeHeadParts = { arScrapHeadPartA, uiusedFlags };

    if (QUsingAlternateHeadPartList()) {
        headParts = GetAlternateHeadPartList(this);
        numHeadParts = GetAlternateHeadPartListSize(this);
    }

    BSContainer::ForEachResult result = BSContainer::Continue;
    for (unsigned int index = 0; index < numHeadParts && result == BSContainer::Continue; ++index) {
        result = doMergeHeadParts(*headParts);
        ++headParts;
    }

    const TESRace* race = pRace;
    if (race) {
        const TESRace::FaceRelatedData* faceData = race->faceRelatedData[const_cast<TESNPC*>(this)->GetSex()];
        if (faceData && faceData->headParts) {
            const BSTArray<BGSHeadPart*>& defaultHeadParts = *faceData->headParts;
            const unsigned int count = defaultHeadParts.arrayBase.size;
            BGSHeadPart** part = nullptr;
            if (count)
                part = static_cast<BGSHeadPart**>(defaultHeadParts.allocator.data);
            BGSHeadPart** end = nullptr;
            if (count)
                end = static_cast<BGSHeadPart**>(defaultHeadParts.allocator.data) + count;
            for (; part != end; ++part) {
                if (doMergeHeadParts(*part) != BSContainer::Continue)
                    break;
            }
        }
    }
}
}   // namespace f4m_1405b9050

// @f4 0x1405b97b0
// TESNPC::ClearHeadParts   tesnpc.cpp:540
namespace f4m_1405b97c0 {
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
__int64 MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);

__int64 TESNPC_ClearHeadParts(__int64 obj)
{
    __int64 result;
    __int64 value = *(__int64*)((char*)obj + 0x2d0);
    unsigned int value2 = *(unsigned char*)((char*)obj + 0x2e8);
    if (value != 0) {
        if (*(int*)DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
        }
        result = MemoryManager_Deallocate((__int64)DAT_1438cc980, value, 0);
        *(__int64*)((char*)obj + 0x2d0) = 0;
        *(unsigned char*)((char*)obj + 0x2e8) = 0;
        return result;
    }
    *(unsigned char*)((char*)obj + 0x2e8) = (unsigned char)value2;
    return (int)value2;
}
}   // namespace f4m_1405b97c0

// @f4 0x1405b9840
// TESNPC::ClearHeadParts   tesnpc.cpp:548
namespace f4m_1405b9850 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();
void  MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: reasoned
struct Owner_1405b9850
{
    void TESNPC_ClearHeadParts_2(void** block, uint32_t* size);
};

// Frees the block (if any) and clears it and its size.
void Owner_1405b9850::TESNPC_ClearHeadParts_2(void** block, uint32_t* size)
{
    void* b = *block;
    if (b)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), b, false);
        *block = NULL;
        *size = 0;
    }
}
}   // namespace f4m_1405b9850

// @f4 0x1405b98b0
// TESNPC::CopyHeadPartsFrom   tesnpc.cpp:494
namespace f4m_1405b98c0 {
class BGSHeadPart;

struct TESNPC
{
	void CopyHeadPartsFrom(BGSHeadPart* const* apFromHeadPartsA, unsigned int auiFromNumHeadParts,
			       BGSHeadPart**& apToHeadPartsA, unsigned int& auiToNumHeadParts);
};

extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, unsigned int* pInitFence);
void* MemoryManager_Allocate(void* manager, size_t size, unsigned int alignment, bool zero);
void MemoryManager_Deallocate(void* manager, void* block, bool flag);

inline void* operator new[](size_t size)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

inline void operator delete[](void* block)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}

// TESNPC::CopyHeadPartsFrom  // src: PC_PDB_2019 0x1405b98c0
void TESNPC::CopyHeadPartsFrom(BGSHeadPart* const* apFromHeadPartsA, unsigned int auiFromNumHeadParts,
			       BGSHeadPart**& apToHeadPartsA, unsigned int& auiToNumHeadParts)
{
	if (auiFromNumHeadParts == 0)
		return;

	unsigned int oldCount = auiToNumHeadParts;
	if (apToHeadPartsA != 0) {
		BGSHeadPart** newData = new BGSHeadPart*[oldCount + auiFromNumHeadParts];
		for (unsigned int i = 0; i < auiToNumHeadParts; ++i)
			newData[i] = apToHeadPartsA[i];
		delete[] apToHeadPartsA;
		apToHeadPartsA = newData;
	} else {
		apToHeadPartsA = new BGSHeadPart*[auiFromNumHeadParts];
	}

	unsigned int remaining = auiFromNumHeadParts;
	if (remaining > 0) {
		unsigned __int64 offset = (unsigned __int64)oldCount * 8;
		__int64 n = remaining;
		char* source = (char*)apFromHeadPartsA - offset;
		do {
			*(BGSHeadPart**)((char*)apToHeadPartsA + offset) = *(BGSHeadPart**)(source + offset);
			offset += 8;
		} while (--n != 0);
	}

	auiToNumHeadParts = (unsigned char)(oldCount + auiFromNumHeadParts);
}
}   // namespace f4m_1405b98c0

// @f4 0x1405b9a50
// TESNPC::CopyHeadPartsFrom   tesnpc.cpp:533
namespace f4m_1405b9a60 {
uint64_t TESNPC_CopyHeadPartsFrom(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

void TESNPC_CopyHeadPartsFrom_2(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    TESNPC_CopyHeadPartsFrom(arg1, value2, value1, arg3, arg4);
    return;
}
}   // namespace f4m_1405b9a60

// @f4 0x1405b9a80
// TESNPC::CopyHeadPartsFrom   tesnpc.cpp:483
namespace f4m_1405b9a90 {
// Passes the given head parts, with the NPC's head-part array and its count, to the callee, which may replace the
// array and changes the count; then stores the new count.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class BGSHeadPart;   // src: RTTI

// src: RTTI (TESNPC); fields after CommonLibF4 TESBoundAnimObjects.h
class TESNPC
{
public:
    void TESNPC_CopyHeadPartsFrom_3(BGSHeadPart* const* parts, uint32_t count);

    uint8_t unknown000[0x2D0];
    BGSHeadPart** headParts;   // 2D0
    uint8_t unknown2D8[0x10];
    uint8_t numHeadParts;      // 2E8
};

void TESNPC_CopyHeadPartsFrom(TESNPC* npc, BGSHeadPart* const* parts, uint32_t count, BGSHeadPart**& list, uint32_t& size);

void TESNPC::TESNPC_CopyHeadPartsFrom_3(BGSHeadPart* const* parts, uint32_t count)
{
    uint32_t size = numHeadParts;
    TESNPC_CopyHeadPartsFrom(this, parts, count, headParts, size);
    numHeadParts = static_cast<uint8_t>(size);
}
}   // namespace f4m_1405b9a90

// @f4 0x1405b9ad0
// TESNPC::CopyHeadPartsFrom   tesnpc.cpp:524
namespace f4m_1405b9ae0 {
struct Source_1405b9ae0
{
    char pad00[0x8];
    void* data08;
    char pad10[0x8];
    uint32_t count18;
};

struct Owner_1405b9ae0
{
    char pad000[0x2d0];
    char payload2d0[0x18];
    uint8_t flag2e8;
};

void TESNPC_CopyHeadPartsFrom(void* owner, void* data, uint32_t count, void* target, uint32_t* flag);

void TESNPC_CopyHeadPartsFrom_4(Owner_1405b9ae0* owner, Source_1405b9ae0* source)
{
    if (source->count18 == 0)
        return;

    uint32_t flag = owner->flag2e8;
    TESNPC_CopyHeadPartsFrom(owner, source->data08, source->count18, &owner->payload2d0, &flag);
    owner->flag2e8 = (uint8_t)flag;
}
}   // namespace f4m_1405b9ae0

// @f4 0x1405ba120
// TESNPC::GetCombatStyle   tesnpc.cpp:3688
namespace f4m_1405ba130 {
struct Obj {
    char m_pad_0x0[0x258];
    void* m_value;
};

void* TESNPC_GetCombatStyle(Obj* self) { return self->m_value; }
}   // namespace f4m_1405ba130

// @f4 0x1405ba130
// TESNPC::GetSoundLevelValue   tesnpc.cpp:5209
namespace f4m_1405ba140 {
struct Object;

struct Object
{
	char pad00[0x2e9];
	unsigned char u2e9;
};

void AiFormulas_GetSoundLevelValue(unsigned int, float);

void TESNPC_GetSoundLevelValue(Object* apThis)
{
	AiFormulas_GetSoundLevelValue(apThis->u2e9, 1.0f);
}
}   // namespace f4m_1405ba140

// @f4 0x1405ba150
// TESNPC::GetEffectiveCreatureSounds   tesnpc.cpp:5197
namespace f4m_1405ba160 {
struct LinkedObject
{
    uint8_t objectState[0x70];
    uint32_t flags;
    uint8_t objectData[0x21c];
    LinkedObject* linkedObject;

    bool HasDirectLink() const { return (flags & 0x100) ? true : false; }
    LinkedObject* GetDirectLink() const { return HasDirectLink() ? linkedObject : 0; }
};

LinkedObject* TESNPC_GetEffectiveCreatureSounds(LinkedObject* object)
{
    LinkedObject* result = object->GetDirectLink();
    if (result)
        return result;
    if (!object->HasDirectLink())
    {
        object = object->linkedObject;
        if (object)
            result = object->GetDirectLink();
    }
    return result;
}
}   // namespace f4m_1405ba160

// @f4 0x1405ba1a0
// TESNPC::RemoveInvalidHeadParts   tesnpc.cpp:7133
namespace f4m_1405ba1b0 {
enum SEX { kMale, kFemale };

class BGSHeadPart {
public:
    enum HeadPartType : int;

    bool SupportsFemale() const { return (~(static_cast<unsigned int>(flags) >> 1) & 1) != 0; }
    bool SupportsMale() const { return (~(static_cast<unsigned int>(flags) >> 2) & 1) != 0; }
    HeadPartType GetType() const { return type; }

private:
    uint8_t formAndModels[0x70];
    int8_t flags;
    HeadPartType type;
};

class TESRace {
public:
    BGSHeadPart* GetDefaultHeadPart(SEX sex, BGSHeadPart::HeadPartType type) const;
};

// src: reasoned; recognizes head parts with race defaults.
bool IsSelectedValue(int type);

class TESNPC {
public:
    void RemoveInvalidHeadParts(bool checkRace, bool addDefaults, bool includeExtraParts);
    SEX GetSex();
    void RemoveHeadPart(BGSHeadPart* part, bool includeExtraParts);
    bool AddHeadPart(BGSHeadPart* part, bool replaceSameType, bool rejectDefault, bool includeExtraParts);

private:
    BGSHeadPart* GetHeadPart(int index) const { return headParts ? headParts[index] : nullptr; }

    uint8_t actorBaseAndRaceComponent[0x1B8];
    TESRace* race;
    uint8_t npcAppearance[0x110];
    BGSHeadPart** headParts;
    uint8_t faceData[0x10];
    uint8_t numHeadParts;
};

// src: PC_PDB_2019 0x1405ba1b0
void TESNPC::RemoveInvalidHeadParts(bool, bool addDefaults, bool includeExtraParts) {
    for (int index = 0; index < numHeadParts; ++index) {
        BGSHeadPart* headPart = GetHeadPart(index);
        if (!headPart)
            continue;

        SEX sex = GetSex();
        if ((sex != kFemale || headPart->SupportsFemale()) && (sex != kMale || headPart->SupportsMale()))
            continue;

        RemoveHeadPart(headPart, includeExtraParts);
        --index;
        if (addDefaults && race && IsSelectedValue(headPart->GetType())) {
            BGSHeadPart::HeadPartType type = headPart->GetType();
            TESRace* npcRace = race;
            BGSHeadPart* defaultPart = npcRace->GetDefaultHeadPart(GetSex(), type);
            AddHeadPart(defaultPart, true, false, includeExtraParts);
        }
    }
}
}   // namespace f4m_1405ba1b0

// @f4 0x1405ba420
// TESNPC::RemoveInvalidSliderValues   tesnpc.cpp:7247
namespace f4m_1405ba430 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class TESRace
{
public:
    bool IsFlagSet() const { return (flags >> 1) & 1; }

    char pad00[0x1a0];
    uint32_t flags;                 // 0x1a0
};

// Stand-in for the scatter table base; its destructor is BSTScatterTableBase_dtor.
class Table_FUN_1405cc030
{
public:
    ~Table_FUN_1405cc030() throw();
    void* data[4];
};

struct RemoveInvalidFunctor
{
    TESRace*& prace;
    bool& abWarn;
};

void BSTScatterTableBase_ConditionalRemoveImpl(Table_FUN_1405cc030* table, const RemoveInvalidFunctor& functor);

class SliderMap_1405ba430
{
public:
    static void operator delete(void* memory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
    }

    char pad00[8];
    Table_FUN_1405cc030 table;      // 0x08
};

class TESNPC
{
public:
    void RemoveInvalidSliderValues(bool abWarn);

    char pad000[0x1b8];
    TESRace* pRace;                 // 0x1b8
    char pad1c0[0x2f8 - 0x1c0];
    SliderMap_1405ba430* pMorphSliderValues;    // 0x2f8
};

// src: PC_PDB_2019 0x1405ba430
void TESNPC::RemoveInvalidSliderValues(bool abWarn)
{
    if (pMorphSliderValues)
    {
        TESRace* prace = pRace;
        if (prace)
        {
            if (prace->IsFlagSet())
            {
                RemoveInvalidFunctor functor = { prace, abWarn };
                BSTScatterTableBase_ConditionalRemoveImpl(&pMorphSliderValues->table, functor);
            }
            else
            {
                delete pMorphSliderValues;
                pMorphSliderValues = 0;
            }
        }
    }
}
}   // namespace f4m_1405ba430

// @f4 0x1405ba680
// TESNPC::GetRaceHeight   tesnpc.cpp:2596
namespace f4m_1405ba690 {
// src: PC_PDB_2019 0x1405ba690
extern "C" float DAT_142c48d60;
extern "C" int TESActorBase_GetSex(void* npc);
struct Race { char pad[0x180]; float heights[2]; };
struct NPC { char pad[0x14]; int kind; char pad2[0x102]; Race* race; };
float TESNPC_GetRaceHeight(NPC* self, Race* overrideRace) {
    float result = DAT_142c48d60;
    if (self->kind != 7) {
        Race* race = overrideRace ? overrideRace : *(Race**)((char*)self + 0x1b8);
        if (race) {
            int sex = TESActorBase_GetSex(self);
            if ((unsigned int)sex <= 1) result = race->heights[sex];
            else result = 0.0f;
        }
    }
    return result;
}
}   // namespace f4m_1405ba690

// @f4 0x1405bac30
// TESNPC::SetMorphWeight   tesnpc.cpp:6994
namespace f4m_1405bac40 {
// src: REASONED copies the observed fields in order.
void CopyDword0To278And4To27CAnd8To280(uint32_t* dest, const uint32_t* src) {
    dest[158] = src[0];
    dest[159] = src[1];
    dest[160] = src[2];
}
}   // namespace f4m_1405bac40

// @f4 0x1405bac60
// TESNPC::ConvertFloatToMorphWeight   tesnpc.cpp:6961
namespace f4m_1405bac70 {
// addr: 0x1405bac70
// src: PC_PDB_2019 0x1405bac70
// src: reasoned from the name TESNPC::ConvertFloatToMorphWeight(afWeight, arkWeight), blends the three body morph corners over a weight of 0 to 100

struct NiPoint3_1405bac70
{
    float x, y, z;

    NiPoint3_1405bac70() {}
    NiPoint3_1405bac70(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    NiPoint3_1405bac70& operator=(const NiPoint3_1405bac70& arPt) { x = arPt.x; y = arPt.y; z = arPt.z; return *this; }
    NiPoint3_1405bac70 operator+(const NiPoint3_1405bac70& arPt) const { return NiPoint3_1405bac70(x + arPt.x, y + arPt.y, z + arPt.z); }
    NiPoint3_1405bac70 operator*(float afScalar) const { return NiPoint3_1405bac70(x * afScalar, y * afScalar, z * afScalar); }
};

extern NiPoint3_1405bac70 NiPoint3_UNIT_X;     // morph weight at 0
extern NiPoint3_1405bac70 NiPoint3_UNIT_Y;     // morph weight at 100
extern NiPoint3_1405bac70 NiPoint3_UNIT_Z;     // morph weight at 50

class TESNPC_1405bac70
{
public:
    static void TESNPC_ConvertFloatToMorphWeight(float afWeight, NiPoint3_1405bac70& arkWeight);
};

void TESNPC_1405bac70::TESNPC_ConvertFloatToMorphWeight(float afWeight, NiPoint3_1405bac70& arkWeight)
{
    if (!(afWeight >= 50.0f))
    {
        float t = afWeight * 0.02f;
        arkWeight = NiPoint3_UNIT_X * (1.0f - t) + NiPoint3_UNIT_Z * t;
    }
    else
    {
        float t = (afWeight - 50.0f) * 0.02f;
        arkWeight = NiPoint3_UNIT_Z * (1.0f - t) + NiPoint3_UNIT_Y * t;
    }
}
}   // namespace f4m_1405bac70

// @f4 0x1405bad40
// TESNPC::QDefaultMorphWeight   tesnpc.cpp:6986
namespace f4m_1405bad50 {
extern void* kDefaultMorphWeight;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143715478.
void* TESNPC_QDefaultMorphWeight()
{
    return &kDefaultMorphWeight;
}
}   // namespace f4m_1405bad50

// @f4 0x1405bad50
// TESNPC::GetObjectVoiceType   tesnpc.cpp:2663
namespace f4m_1405bad60 {
extern "C" int TESActorBase_GetSex(void* self);
extern "C" void* BSTSingletonImplicit_QInstance();

struct Cls_1405bad60 {
    uint8_t unk00[0x14];
    uint32_t unk14;
    uint8_t unk18[0x78];
    void* unk90;
    uint8_t unk98[0x120];
    void* unk1b8;
};

extern "C" void* TESNPC_GetObjectVoiceType(Cls_1405bad60* self)
{
    void* result = nullptr;
    if (self->unk14 == 7) {
        if (TESActorBase_GetSex(self) == 1) {
            BSTSingletonImplicit_QInstance();
            void* p = BSTSingletonImplicit_QInstance();
            result = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x88);
            if (result != nullptr) {
                return result;
            }
        }
        BSTSingletonImplicit_QInstance();
        void* p = BSTSingletonImplicit_QInstance();
        result = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x78);
        if (result != nullptr) {
            return result;
        }
    }
    result = self->unk90;
    if (result != nullptr) {
        return result;
    }
    void* rdi = self->unk1b8;
    if (rdi != nullptr) {
        int sex = TESActorBase_GetSex(self);
        result = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + static_cast<int64_t>(sex) * 8 + 0x368);
    }
    return result;
}
}   // namespace f4m_1405bad60

// @f4 0x1405bade0
// TESNPC::AutoCalcSkillsAttributes   tesnpc.cpp:2524
namespace f4m_1405badf0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class ActorValueInfo;
class TESClass;

class ActorValue
{
public:
    void* pad00;
    ActorValueInfo* pActionPoints;      // +0x08
    char pad10[0xd8 - 0x10];
    ActorValueInfo* pHealth;            // +0xd8
};

template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance() throw();
};

class BGSPropertySheet
{
public:
    float GetPropertyValue(const ActorValueInfo& arActorValue) const throw();

    void* vfptr;
    void* pProperties;
};

class TESRace
{
public:
    char pad00[0xa8];
    BGSPropertySheet PropertySheet;
};

class TESActorBaseData
{
public:
    unsigned short GetLevel() const throw();

    char pad00[0x1a0 - 0x68];
};

namespace NPCAutoCalc
{
    class AVWeightPairPool
    {
    public:
        char Attributes[0x20];
        char Skills[0x20];
    };
    AVWeightPairPool* GetAVWeightPairPool() throw();
}

struct NPC_DATA
{
    short sHealth;
    short sActionPoints;
};

struct WeightedAttributeList
{
    void* pHead;
};

extern int NPCAutoCalc_Initialize(WeightedAttributeList* apList, void* apPool, ActorValueInfo* apActorValue, TESClass* apClass) throw();
extern void NPCAutoCalc_DistributePoints(void* apNPC, int aiLevel, WeightedAttributeList* apList, int aiCount, int aiTotal, int aiValue) throw();

extern int iAVDAutoCalcSkillMaxCache, iAVDSkillStartCache, DAT_143715520, DAT_143715568, DAT_143715550;
extern float DAT_14372afc8, DAT_14372afe0;

class TESNPC
{
public:
    virtual ~TESNPC();
    void AutoCalcSkillsAttributes();

    void* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    char pad18[0x68 - 0x18];
    TESActorBaseData ActorData;         // +0x068
    BGSPropertySheet PropertySheet;     // +0x1a0
    void* pRaceFormVtable;              // +0x1b0
    TESRace* pFormRace;                 // +0x1b8
    char pad1c0[0x238 - 0x1c0];
    NPC_DATA data;                      // +0x238
    TESClass* pCl;                      // +0x240
};

// src: PC_PDB_2019 0x1405badf0
void TESNPC::AutoCalcSkillsAttributes()
{
    ScopedMemoryContext scope(0x65);
    NPCAutoCalc::AVWeightPairPool* pool = NPCAutoCalc::GetAVWeightPairPool();
    TESRace* race = pFormRace;
    TESClass* npcClass = pCl;
    iAVDAutoCalcSkillMaxCache = iAVDAutoCalcSkillMaxCache < 0 ? DAT_143715520 : iAVDAutoCalcSkillMaxCache;
    iAVDSkillStartCache = iAVDSkillStartCache < 0 ? DAT_143715568 : iAVDSkillStartCache;
    int level = ActorData.GetLevel() - 1;
    int levelHealth = (int)(level * (uiFormID == 7 ? DAT_14372afc8 : DAT_14372afe0));

    int raceHealth = race ? (short)race->PropertySheet.GetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().pHealth) : 0;
    data.sHealth = (short)PropertySheet.GetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().pHealth) + raceHealth + levelHealth;

    int raceActionPoints = race ? (short)race->PropertySheet.GetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().pActionPoints) : 0;
    data.sActionPoints = (short)PropertySheet.GetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().pActionPoints) + raceActionPoints;

    WeightedAttributeList weightedAttributeList;
    weightedAttributeList.pHead = 0;
    int total = NPCAutoCalc_Initialize(&weightedAttributeList, pool->Attributes, BSTSingletonImplicit<ActorValue>::QInstance().pHealth, npcClass);
    total += NPCAutoCalc_Initialize(&weightedAttributeList, pool->Skills, BSTSingletonImplicit<ActorValue>::QInstance().pActionPoints, npcClass);
    NPCAutoCalc_DistributePoints(this, level, &weightedAttributeList, 3, total, DAT_143715550);
}
}   // namespace f4m_1405badf0

// @f4 0x1405bafd0
// TESNPC::ModAutoCalcActorValue   tesnpc.cpp:2569
namespace f4m_1405bafe0 {
struct ActorValueInfo;

// Singleton of actor values returned by BSTSingletonImplicit<ActorValue>::QInstance.
struct ActorValueSingleton {
    char reserved0[8];
    const ActorValueInfo* pACTION_POINTS; // +0x08
    char reserved1[0xC8];
    const ActorValueInfo* pHEALTH; // +0xD8
};

// src: PDB 1.10.155
// Auto-calculated actor value fields in the NPC record.
struct TESNPCData {
    char reserved0[0x238];
    short sAutoCalcHealth; // +0x238
    short sAutoCalcActionPoints; // +0x23A
};

struct TESNPC {
    TESNPCData data;
};

// src: PDB 1.10.155
extern "C" ActorValueSingleton* BSTSingletonImplicit_QInstance_2();

// src: PDB 1.10.155 - TESNPC::ModAutoCalcActorValue
__int64 TESNPC_ModAutoCalcActorValue(TESNPC* pNpc, const ActorValueInfo* arInfo, int aiAmount, bool* abCapped)
{
    *abCapped = false;
    if (aiAmount > 0)
    {
        if (arInfo == BSTSingletonImplicit_QInstance_2()->pHEALTH)
        {
            pNpc->data.sAutoCalcHealth += aiAmount;
            return 0;
        }
        if (arInfo == BSTSingletonImplicit_QInstance_2()->pACTION_POINTS)
            pNpc->data.sAutoCalcActionPoints += aiAmount;
    }
    return 0;
}
}   // namespace f4m_1405bafe0

// @f4 0x1405bb050
// TESNPC::GetActorValue   tesnpc.cpp:3645
namespace f4m_1405bb060 {
struct Actor_1405bb060
{
    char pad00[0x16e];
    uint8_t flags;                  // 0x16e
};

struct Globals_1405bb060
{
    char pad00[8];
    Actor_1405bb060* second;        // 0x08
    char pad10[0xd8 - 0x10];
    Actor_1405bb060* first;         // 0xd8
};

class Base_1405bb060
{
public:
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
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual bool Check();           // 0x260
};

struct Flags_1405bb060
{
    bool IsSet() const { return (flags >> 3) & 1; }
    uint32_t flags;
};

Globals_1405bb060* BSTSingletonImplicit_QInstance_2();
float BGSPropertySheet_GetPropertyValue(void* part, Actor_1405bb060* actor);

class Sub_1405bb060
{
public:
    float TESNPC_GetActorValue(Actor_1405bb060* actor);
    float TESActorBase_GetActorValue(Actor_1405bb060* actor);

    char pad00[0x88];
    char* part88;                   // 0x88
    char pad90[0x108 - 0x90];
    int16_t value108;               // 0x108
    int16_t value10a;               // 0x10a
    char pad10c[4];
    char* part110;                  // 0x110
};

float Sub_1405bb060::TESNPC_GetActorValue(Actor_1405bb060* actor)
{
    Base_1405bb060* base = (Base_1405bb060*)((char*)this - 0x130);
    if (base->Check() && (actor->flags & 1))
    {
        if (actor == BSTSingletonImplicit_QInstance_2()->first)
            return (float)value108;
        if (actor == BSTSingletonImplicit_QInstance_2()->second)
            return (float)value10a;
        return 0.0f;
    }
    float result = TESActorBase_GetActorValue(actor);
    Flags_1405bb060* f = (Flags_1405bb060*)((char*)this - 0x120);
    if (f->IsSet())
    {
        if (part88)
            result += BGSPropertySheet_GetPropertyValue(part88 + 0xa8, actor);
        if (part110)
            result += BGSPropertySheet_GetPropertyValue(part110 + 0x58, actor);
    }
    return result;
}
}   // namespace f4m_1405bb060

// @f4 0x1405bb150
// TESNPC::SetActorValue   tesnpc.cpp:3677
namespace f4m_1405bb160 {
struct Cls_1405bb160 {
    void* vtable;
};

extern "C" void TESNPC_SetActorValue(Cls_1405bb160* self, uint8_t* arg)
{
    void** vt = *reinterpret_cast<void***>(self);
    typedef void (*Fn20)(Cls_1405bb160*);
    reinterpret_cast<Fn20>(vt[4])(self);
    if (*reinterpret_cast<uint32_t*>(arg + 0x170) != 0) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) - 0x130;
        void** vt2 = *reinterpret_cast<void***>(p);
        typedef void (*Fn68)(uint8_t*, int);
        reinterpret_cast<Fn68>(vt2[13])(p, 0x200);
    }
}
}   // namespace f4m_1405bb160

// @f4 0x1405bb1a0
// TESNPC::GetTextForParsedSubTag   tesnpc.cpp:5452
namespace f4m_1405bb1b0 {
uint64_t TESForm_GetTextForParsedSubTag();
uint64_t TESNPC_GetShortName();
uint64_t TESActorBase_GetSex();
uint64_t TESFullName_GetFullName(uint64_t);

extern uint64_t DAT_1459daee0;
extern uint64_t DAT_1459daee8;
extern uint64_t DAT_1459daef0;
extern uint64_t DAT_1459daef8;
extern uint64_t DAT_1459daf00;
extern uint64_t DAT_1459daf08;
extern uint64_t DAT_1459daf18;
extern uint64_t DAT_1459daf10;
extern uint64_t DAT_1459daf20;
extern uint64_t DAT_1437156b8;
extern uint64_t DAT_1437156a0;
extern uint64_t DAT_143715688;
extern uint64_t DAT_143715670;
extern uint64_t DAT_143715658;
extern uint64_t DAT_143715640;
extern uint64_t DAT_143715628;
extern uint64_t DAT_143715610;
extern uint64_t DAT_1437155f8;
extern uint64_t DAT_1437155e0;
extern uint64_t DAT_1437155c8;
extern uint64_t DAT_1437155b0;
extern uint64_t DAT_143715598;
extern uint64_t DAT_143715580;

uint64_t TESNPC_GetTextForParsedSubTag(uint64_t arg1, uint64_t arg2)
{
    uint64_t result;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value71 = DAT_1459daee0;
    if (!(value41 != value71)) {
        const uint64_t callResult161 = TESActorBase_GetSex();
        const uint64_t value211 = DAT_143715598;
        const uint64_t value301 = DAT_143715580;
        result = (static_cast<uint32_t>(callResult161) == 0) ? value301 : value211;
    } else {
        const uint64_t value461 = DAT_1459daee8;
        if (!(value41 != value461)) {
            const uint64_t callResult551 = TESActorBase_GetSex();
            const uint64_t value601 = DAT_1437155c8;
            const uint64_t value691 = DAT_1437155b0;
            result = (static_cast<uint32_t>(callResult551) == 0) ? value691 : value601;
        } else {
            const uint64_t value851 = DAT_1459daef0;
            if (!(value41 != value851)) {
                const uint64_t callResult941 = TESActorBase_GetSex();
                const uint64_t value991 = DAT_1437155f8;
                const uint64_t value1081 = DAT_1437155e0;
                result = (static_cast<uint32_t>(callResult941) == 0) ? value1081 : value991;
            } else {
                const uint64_t value1241 = DAT_1459daef8;
                if (!(value41 != value1241)) {
                    const uint64_t callResult1331 = TESActorBase_GetSex();
                    const uint64_t value1381 = DAT_143715628;
                    const uint64_t value1471 = DAT_143715610;
                    result = (static_cast<uint32_t>(callResult1331) == 0) ? value1471 : value1381;
                } else {
                    const uint64_t value1631 = DAT_1459daf00;
                    if (!(value41 != value1631)) {
                        const uint64_t callResult1721 = TESActorBase_GetSex();
                        const uint64_t value1771 = DAT_143715658;
                        const uint64_t value1861 = DAT_143715640;
                        result = (static_cast<uint32_t>(callResult1721) == 0) ? value1861 : value1771;
                    } else {
                        const uint64_t value2021 = DAT_1459daf08;
                        if (!(value41 != value2021)) {
                            const uint64_t callResult2111 = TESActorBase_GetSex();
                            const uint64_t value2161 = DAT_143715688;
                            const uint64_t value2251 = DAT_143715670;
                            result = (static_cast<uint32_t>(callResult2111) == 0) ? value2251 : value2161;
                        } else {
                            const uint64_t value2411 = DAT_1459daf18;
                            if (!(value41 != value2411)) {
                                const uint64_t value2501 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1b8);
                                const uint64_t callResult2571 = TESFullName_GetFullName(value2501);
                                result = callResult2571;
                            } else {
                                const uint64_t value2701 = DAT_1459daf10;
                                if (!(value41 != value2701)) {
                                    const uint64_t callResult2791 = TESActorBase_GetSex();
                                    const uint64_t value2841 = DAT_1437156b8;
                                    const uint64_t value2931 = DAT_1437156a0;
                                    result = (static_cast<uint32_t>(callResult2791) == 0) ? value2931 : value2841;
                                } else {
                                    const uint64_t value3091 = DAT_1459daf20;
                                    if (!(value41 != value3091)) {
                                        const uint64_t callResult3181 = TESNPC_GetShortName();
                                        result = callResult3181;
                                    } else {
                                        const uint64_t callResult3311 = TESForm_GetTextForParsedSubTag();
                                        result = callResult3311;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1405bb1b0

// @f4 0x1405bcb80
// TESNPC::SaveSharedPlayerData   tesnpc.cpp:4262
namespace f4m_1405bcb90 {
class TESForm;
namespace BSStreamer {
class ScrapStreamer {
public:
  char storage[0x10];
  unsigned char *cursor;
  template<class T> void Write(T value) {
    const unsigned char *bytes = reinterpret_cast<const unsigned char *>(&value);
    for (unsigned i = 0; i < sizeof(T); ++i) {
      *cursor = *bytes++;
      ++cursor;
    }
  }
};
class BGSFormStreamer : public ScrapStreamer {
public:
  void WriteForm(const TESForm *apForm);
};
}

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &o) : x(o.x), y(o.y), z(o.z) {}
  NiPoint3 &operator=(const NiPoint3 &o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct ScatterTable {
  unsigned indexMask, capacity, freeCount;
  unsigned size() const { return capacity - freeCount; }
};
struct SliderMap {
  void *allocator;
  ScatterTable table;
};

struct FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
  unsigned uiSize() const { return size; }
  struct iterator {
    float *ptr;
    explicit iterator(float *p) : ptr(p) {}
    float &operator*() const { return *ptr; }
    bool operator!=(const iterator &other) const { return ptr != other.ptr; }
    iterator &operator++() { ++ptr; return *this; }
  };
  iterator begin() const { float *r = 0; if (size) r = static_cast<float *>(data); return iterator(r); }
  iterator end() const { float *r = 0; if (size) r = static_cast<float *>(data) + size; return iterator(r); }

};

class TESNPC;
class BGSCharacterTint {
public:
  class Template {
  public:
    class Groups;
  };
  class Entries : public BSTArrayHeapAllocator, public BSTArrayBase {
  public:
    void SaveToBuffer(const Template::Groups &arTemplate, BSStreamer::ScrapStreamer &arStreamer) const;
  };
};

struct TintTemplate {
  BGSCharacterTint::Template::Groups *groups;
};
class TESRace {
public:
  char pad[0x698];
  TintTemplate *tintTemplates[2];
};

struct HeadRelatedData {
  TESForm *pHairColor;
  TESForm *pFaceTexture;
  TESForm *pHeadTexture;
};

struct SaveClosure { BSStreamer::BGSFormStreamer &streamer; explicit SaveClosure(BSStreamer::BGSFormStreamer &s) : streamer(s) {} };
extern void BSTScatterTableBase_ForEachImpl_3(ScatterTable *, const SaveClosure &);
extern void BSTScatterTableBase_ForEachImpl_4(ScatterTable *, const SaveClosure &);
enum SEX { MALE = 0, FEMALE = 1 };

class TESActorBase {
public:
  char actorComponents[0x70];
  unsigned actorFlags;
  char pad74[0x1b8 - 0x74];
};
struct ColorF {
  float r, g, b, a;
};
static __forceinline unsigned PackColor(float r, float g, float b, float a) {
  return (((((unsigned)(a * 255.0f) << 8) | (unsigned char)(unsigned)(b * 255.0f)) << 8) | (unsigned char)(unsigned)(g * 255.0f)) << 8 | (unsigned char)(unsigned)(r * 255.0f);
}

class TESNPC : public TESActorBase {
public:
  void SaveSharedPlayerData(BSStreamer::BGSFormStreamer &arStreamer) const;
  SEX GetSex();
  TESRace *pRace;
  char pad1c0[0x238 - 0x1c0];
  unsigned char data[8];
  TESForm *pCl;
  HeadRelatedData *pHeadRelatedData;
  char pad250[0x268 - 0x250];
  TESForm *pOriginalRace;
  char pad270[8];
  NiPoint3 MorphWeight;
  char pad284[0x2b0 - 0x284];
  TESForm *pDefOutfit;
  TESForm *pSleepOutfit;
  char pad2c0[0x2d0 - 0x2c0];
  TESForm **pHeadPartsA;
  FloatArray *pMorphRegionSliderValuesA;
  SliderMap *pFacialBoneRegionSliderValues;
  unsigned char uiNumHeadParts;
  unsigned char ucSoundLevel;
  unsigned char uiBodyTintColorR;
  unsigned char uiBodyTintColorG;
  unsigned char uiBodyTintColorB;
  unsigned char uiBodyTintColorA;
  char pad2ee[2];
  char pad2f0[8];
  SliderMap *pMorphSliderValues;
  BGSCharacterTint::Entries *pTintingData;
};

// src: PC_PDB_2019 0x1405bcb90
void TESNPC::SaveSharedPlayerData(BSStreamer::BGSFormStreamer &arStreamer) const {
  arStreamer.Write(bool(actorFlags & 1));
  if (pHeadRelatedData) {
    arStreamer.Write(true);
    arStreamer.WriteForm(pHeadRelatedData->pHairColor);
    ColorF color = {uiBodyTintColorR * 0.003921569f, uiBodyTintColorG * 0.003921569f,
                    uiBodyTintColorB * 0.003921569f, uiBodyTintColorA * 0.003921569f};
    arStreamer.Write(PackColor(color.r, color.g, color.b, color.a));
    arStreamer.WriteForm(pHeadRelatedData->pHeadTexture);
  } else {
    arStreamer.Write(false);
  }
  arStreamer.Write(uiNumHeadParts);
  for (unsigned i = 0; i < uiNumHeadParts; ++i)
    arStreamer.WriteForm(pHeadPartsA[i]);

  bool hasSliders = pMorphSliderValues && pMorphSliderValues->table.size() != 0;
  arStreamer.Write(hasSliders);
  if (hasSliders) {
    arStreamer.Write(pMorphSliderValues->table.size());
    BSTScatterTableBase_ForEachImpl_3(&pMorphSliderValues->table, SaveClosure(arStreamer));
  }
  unsigned uifacialBoneRegionDataCount = pFacialBoneRegionSliderValues ? pFacialBoneRegionSliderValues->table.size() : 0;
  arStreamer.Write(uifacialBoneRegionDataCount);
  if (uifacialBoneRegionDataCount) {
    BSTScatterTableBase_ForEachImpl_4(&pFacialBoneRegionSliderValues->table, SaveClosure(arStreamer));
  }
  TESRace *race;
  if (pTintingData && pTintingData->size && (race = pRace)) {
    TintTemplate *tint = race->tintTemplates[const_cast<TESNPC *>(this)->GetSex()];
    if (tint && tint->groups) {
      pTintingData->SaveToBuffer(*tint->groups, arStreamer);
      goto afterTint;
    }
  }
  arStreamer.Write(0u);
afterTint:
  unsigned uinumScales = pMorphRegionSliderValuesA ? pMorphRegionSliderValuesA->size : 0;
  arStreamer.Write(uinumScales);
  if (uinumScales)
    for (float scale : *pMorphRegionSliderValuesA)
      arStreamer.Write(scale);
  arStreamer.Write(MorphWeight);
}
}   // namespace f4m_1405bcb90

// @f4 0x1405bda00
// TESNPC::FindInFileFast   tesnpc.cpp:4822
namespace f4m_1405bda10 {
class Actor1405bda10;

bool TESFile_OpenTES(Actor1405bda10* actor, void* arg1, void* arg2);
bool TESFile_SetOffset(Actor1405bda10* actor, uint32_t value);
uint32_t TESFile_GetTESForm(Actor1405bda10* actor);

extern uint8_t DAT_1436d6c08;

class Actor1405bda10
{
public:
    char unk000[0x2a8];
    uint32_t ownerFormID;  // 2A8
};

class Owner1405bda10
{
public:
    bool IsEligibleActor(Actor1405bda10* actor);

    char unk000[0x14];
    uint32_t formID;     // 014
    char unk018[0x248];
    uint32_t required;   // 260
};

// src: reasoned name (checks that the actor passes every requirement and belongs to this form)
bool Owner1405bda10::IsEligibleActor(Actor1405bda10* actor)
{
    if (actor && required && TESFile_OpenTES(actor, 0, 0) && TESFile_SetOffset(actor, required) &&
        TESFile_GetTESForm(actor) == DAT_1436d6c08 && actor->ownerFormID == formID)
        return true;
    return false;
}
}   // namespace f4m_1405bda10

// @f4 0x1405bda80
// TESNPC::ApplyChangesToTemplatedNPCs   tesnpc.cpp:7375
namespace f4m_1405bda90 {
uint64_t TESDataHandler_ForEachFormOfType(uint64_t, uint32_t, uint64_t);

extern uint64_t DAT_1458cf080;

uint64_t TESNPC_ApplyChangesToTemplatedNPCs(uint64_t arg1)
{
    uint64_t outputValue1;
    outputValue1 = arg1;
    const uint64_t value2 = DAT_1458cf080;
    const uint64_t callResult1 = TESDataHandler_ForEachFormOfType(value2, 0x2d, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_1405bda90

// @f4 0x1405bdab0
// TESNPC::ComputePackage   tesnpc.cpp:869
namespace f4m_1405bdac0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
        return eResult;
    }
};

class Actor;

// src: PC_PDB_2019 (TESPackage, 200 bytes)
class TESPackage : public TESForm
{
public:
    bool QualifyAsCurrentPackage(Actor* apActor);
};

// src: PC_PDB_2019 (BGSListForm, 72 bytes: ArrayOfForms at 0x20)
class BGSListForm : public TESForm
{
public:
    BSTArray<TESForm*> ArrayOfForms;
};

// src: PC_PDB_2019 (TESNPC)
class TESNPC
{
public:
    TESPackage* ComputePackage(Actor* apActor, BGSListForm* apFormList);
};

// Finds the first package in a list that qualifies as the actor's current package.
struct FindCurrentPackageFunctor
{
    Actor* pActor;
    TESPackage* pPackage;

    BSContainer::ForEachResult operator()(TESForm* apForm)
    {
        TESPackage* pCurrent = static_cast<TESPackage*>(apForm);
        if (pCurrent && pCurrent->QualifyAsCurrentPackage(pActor))
        {
            pPackage = pCurrent;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x1405bdac0
TESPackage* TESNPC::ComputePackage(Actor* apActor, BGSListForm* apFormList)
{
    TESPackage* pPackage = 0;
    if (apFormList)
    {
        FindCurrentPackageFunctor kFunctor = { apActor, 0 };
        apFormList->ArrayOfForms.ForEach(kFunctor);
        pPackage = kFunctor.pPackage;
    }
    return pPackage;
}
}   // namespace f4m_1405bdac0

// @f4 0x1405bdb40
// TESNPC::FreeTintingData   tesnpc.cpp:6100
namespace f4m_1405bdb50 {
// src: PC_PDB_2019 0x1405bdb50 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_143733ce0;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
bool BSGameDataSystemUtility_IsDLCMasterOrCCFile(uint8_t*);
int32_t TESActorBase_GetSex(uint8_t*);
uint8_t TESFile_GetCompileIndex(uint8_t*);
uint8_t* TESForm_GetFile(uint8_t*, int32_t);
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void BGSCharacterTint_Entries_MakeContiguous(uint8_t*, uint8_t*);
void BGSCharacterTint_Entries_Clear(uint8_t*);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
void BSTArrayBase_ctor(uint8_t*);
void BSTArrayBase_dtor(uint8_t*);
void BSTArrayHeapAllocator_ctor(uint8_t*);
void BSTArrayHeapAllocator_Deallocate(uint8_t*);
void BSTArrayHeapAllocator_dtor(uint8_t*);

void TESNPC_FreeTintingData(uint8_t* self, bool a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint8_t* v8;
    uint64_t v9;
    uint64_t v10;
    uint8_t* v11;
    uint64_t v12;
    uint8_t* v13;
    uint64_t v14;
    uint8_t* v15;
    uint64_t v16;
    uint64_t v17;
    uint8_t* v18;
    uint8_t* r0;
    uint64_t t1;
    int32_t r2;
    uint8_t* r3;
    uint8_t r4;
    bool r5;
    uint64_t t6;
    uint64_t t7;
    uint64_t t8;
    if (((uint8_t)((uint8_t)(*(uint32_t*)(self + 0x10) >> (uint8_t)0xe) & (uint8_t)0x1) != (uint8_t)0x0)) {
        if ((*(uint64_t*)(self + 0x300) != (uint64_t)0)) {
            BGSCharacterTint_Entries_Clear((uint8_t*)*(uint64_t*)(self + 0x300));
            v1 = (uint8_t*)(uint32_t)(uint8_t)a1;
        } else {
            if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
            }
            r0 = MemoryManager_Allocate(DAT_1438cc980, (uint64_t)(0 + 0x18), 0, false);
            if (((uint64_t)r0 != (uint64_t)0)) {
                BSTArrayHeapAllocator_ctor(r0);
                BSTArrayBase_ctor((r0 + 0x10));
                if ((*(uint64_t*)(r0) != (uint64_t)0)) {
                    *(uint32_t*)(r0 + 0x10) = 0;
                }
                *(uint32_t*)(r0 + 0x10) = 0;
                v0 = r0;
            } else {
                v0 = 0;
            }
            *(uint64_t*)(self + 0x300) = (uint64_t)v0;
            v1 = v0;
        }
        t1 = *(uint64_t*)(self + 0x1b8);
        if ((t1 != (uint64_t)0)) {
            r2 = TESActorBase_GetSex(self);
            if ((*(uint64_t*)(((uint8_t*)(uint8_t*)t1 + (int64_t)r2 * 8) + 0x698) != (uint64_t)0)) {
                v2 = *(uint64_t*)(((uint8_t*)(uint8_t*)t1 + (int64_t)r2 * 8) + 0x698);
                v3 = *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(((uint8_t*)(uint8_t*)t1 + (int64_t)r2 * 8) + 0x698));
            } else {
                v2 = (uint64_t)0;
                v3 = 0;
            }
            v4 = t1;
            v5 = v3;
        } else {
            v4 = (uint64_t)0;
            v5 = 0;
        }
        BGSCharacterTint_Entries_MakeContiguous((uint8_t*)*(uint64_t*)(self + 0x300), (uint8_t*)v5);
        return;
    } else {
        r3 = TESForm_GetFile(self, (int32_t)((uint32_t)a1 | 0xffffffffu));
        if (((uint8_t)(uint8_t)a1 != (uint8_t)0x0)) {
            if (((uint8_t)((uint8_t)(*(uint32_t*)(self + 0x70) >> (uint8_t)0x2) & (uint8_t)0x1) == (uint8_t)0x0)) {
                if ((DAT_143733ce0 != (uint8_t)0x0)) {
                    r4 = TESFile_GetCompileIndex(r3);
                    if ((r4 != (uint8_t)0x0)) {
                        r5 = BSGameDataSystemUtility_IsDLCMasterOrCCFile((r3 + 0x70));
                        if (((uint8_t)r5 != (uint8_t)0x0)) {
                            t6 = *(uint64_t*)(self + 0x300);
                            if ((t6 != (uint64_t)0)) {
                                BGSCharacterTint_Entries_Clear((uint8_t*)t6);
                                if ((*(uint64_t*)((uint8_t*)(uint8_t*)t6) != (uint64_t)0)) {
                                    BSTArrayHeapAllocator_Deallocate((uint8_t*)t6);
                                    *(uint32_t*)((uint8_t*)(uint8_t*)t6 + 0x10) = 0;
                                }
                                BSTArrayBase_dtor((uint8_t*)(t6 + (uint64_t)0x10));
                                BSTArrayHeapAllocator_dtor((uint8_t*)t6);
                                if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                                    MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
                                }
                                MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t6, false);
                                v6 = t6;
                            } else {
                                v6 = (uint64_t)0;
                            }
                            *(uint64_t*)(self + 0x300) = (uint64_t)0;
                            v7 = v6;
                            v8 = 0;
                        } else {
                            v7 = (uint64_t)(uint32_t)(uint8_t)a1;
                            v8 = r3;
                        }
                        v10 = v7;
                        v11 = v8;
                    } else {
                        t7 = *(uint64_t*)(self + 0x300);
                        if ((t7 != (uint64_t)0)) {
                            BGSCharacterTint_Entries_Clear((uint8_t*)t7);
                            if ((*(uint64_t*)((uint8_t*)(uint8_t*)t7) != (uint64_t)0)) {
                                BSTArrayHeapAllocator_Deallocate((uint8_t*)t7);
                                *(uint32_t*)((uint8_t*)(uint8_t*)t7 + 0x10) = 0;
                            }
                            BSTArrayBase_dtor((uint8_t*)(t7 + (uint64_t)0x10));
                            BSTArrayHeapAllocator_dtor((uint8_t*)t7);
                            if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                                MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
                            }
                            MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t7, false);
                            v9 = t7;
                        } else {
                            v9 = (uint64_t)0;
                        }
                        *(uint64_t*)(self + 0x300) = (uint64_t)0;
                        v10 = v9;
                        v11 = 0;
                    }
                    v12 = v10;
                    v13 = v11;
                } else {
                    v12 = (uint64_t)(uint32_t)(uint8_t)a1;
                    v13 = r3;
                }
                v14 = v12;
                v15 = v13;
            } else {
                v14 = (uint64_t)(uint32_t)(uint8_t)a1;
                v15 = r3;
            }
            v17 = v14;
            v18 = v15;
        } else {
            t8 = *(uint64_t*)(self + 0x300);
            if ((t8 != (uint64_t)0)) {
                BGSCharacterTint_Entries_Clear((uint8_t*)t8);
                if ((*(uint64_t*)((uint8_t*)(uint8_t*)t8) != (uint64_t)0)) {
                    BSTArrayHeapAllocator_Deallocate((uint8_t*)t8);
                    *(uint32_t*)((uint8_t*)(uint8_t*)t8 + 0x10) = 0;
                }
                BSTArrayBase_dtor((uint8_t*)(t8 + (uint64_t)0x10));
                BSTArrayHeapAllocator_dtor((uint8_t*)t8);
                if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                    MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
                }
                MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t8, false);
                v16 = t8;
            } else {
                v16 = (uint64_t)0;
            }
            *(uint64_t*)(self + 0x300) = (uint64_t)0;
            v17 = v16;
            v18 = 0;
        }
        return;
    }
}
}   // namespace f4m_1405bdb50

// @f4 0x1405bdcf0
// TESNPC::SetTintingData   tesnpc.cpp:6125
namespace f4m_1405bdd00 {
class MemoryManager;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // allocates from the heap

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void BSTArrayHeapAllocator_ctor(void* allocator) throw();   // the heap allocator's constructor
void BSTArrayBase_ctor(uint32_t* size) throw();    // the array base's constructor

// A list built for a reference (0x18 bytes).
struct DD00List {
    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10

    __forceinline DD00List()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base.size);
        if (allocator.data) {
            base.size = 0;
        }
        base.size = 0;
    }
};

// What a kind's holder holds first.
struct DD00Holder {
    void* first;   // 00
};

// The owner of the holders: one per kind at +0x698.
struct DD00Owner {
    char unk000[0x698];        // 000
    DD00Holder* holders[1];    // 698
};

// The reference: its owner at +0x1B8 and its list at +0x300.
struct DD00Reference {
    char unk000[0x1B8];        // 000
    DD00Owner* owner;          // 1B8
    char unk1C0[0x140];        // 1C0
    DD00List* list;            // 300
};

int32_t TESActorBase_GetSex(DD00Reference* reference);                                     // the reference's kind
void BGSCharacterTint_Entries_SetEntryData(DD00List* list, void* source, uint16_t unk1, float unk2, uint32_t unk3);  // fills the list
void BGSCharacterTint_Entries_scalar_deleting_destructor(DD00List* list, uint32_t flags);                                  // deletes the list

// src: reasoned name (rebuilds a reference's list; the real name is not known yet).
// When the owner has a holder for the reference's kind: makes the reference's list on first use, fills it from the
// holder's first entry, and deletes it again when it stays empty.
void TESNPC_SetTintingData(DD00Reference* reference, uint16_t unk1, float unk2, uint32_t unk3)
{
    DD00Owner* owner = reference->owner;
    if (!owner) {
        return;
    }
    DD00Holder* holder = owner->holders[TESActorBase_GetSex(reference)];
    if (!holder) {
        return;
    }
    void* first = holder->first;
    if (!first) {
        return;
    }
    if (!reference->list) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(DD00List), 0, false);
        reference->list = memory ? new (memory) DD00List : NULL;
    }
    if (reference->list) {
        BGSCharacterTint_Entries_SetEntryData(reference->list, first, unk1, unk2, unk3);
    }
    if (reference->list && !reference->list->base.size) {
        BGSCharacterTint_Entries_scalar_deleting_destructor(reference->list, 1);
        reference->list = NULL;
    }
}
}   // namespace f4m_1405bdd00

// @f4 0x1405bde30
// TESNPC::GetTintingTemplate   tesnpc.cpp:6094
namespace f4m_1405bde40 {
extern "C" int32_t TESActorBase_GetSex(void* self);

struct TESNPC_1405bde40 {
    uint8_t unk000[0x1b8];
    void* unk1b8;
};

extern "C" void* TESNPC_GetTintingTemplate(TESNPC_1405bde40* self)
{
    void* obj = self->unk1b8;
    if (obj != nullptr) {
        int32_t sex = TESActorBase_GetSex(self);
        void** slot = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + static_cast<int64_t>(sex) * 8 + 0x698);
        void* result = *slot;
        if (result != nullptr) {
            return *reinterpret_cast<void**>(result);
        }
    }
    return nullptr;
}
}   // namespace f4m_1405bde40

// @f4 0x1405bde70
// TESNPC::CopyMorphSlidersFrom   tesnpc.cpp:7395
namespace f4m_1405bde80 {
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern char DAT_143715828[];

extern "C" {
    void MemoryManager_UpdateInitState(void* apBuffer, uint32_t* apFence);
    void* MemoryManager_Allocate(void* apThis, uint64_t aSize, uint32_t aAlign, bool abAligned);
    void MemoryManager_Deallocate(void* apThis, void* apMemory, bool abAligned);
    void BSTScatterTableBase_dtor(void* apTable);
    void BSTHashMapBase_CopyTo(void* apSource, void* apDest);
}

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

struct Map
{
    char pad0[0xc];
    volatile uint32_t size;
    uint32_t capacity;
    uint32_t f14;
    void* f18;
    char pad20[0x10];
    void* f28;

    Map(void* apInit)
    {
        *(uint64_t*)((char*)this + 0xc) = 0;
        *(uint32_t*)((char*)this + 0x14) = 0;
        *(void**)((char*)this + 0x18) = apInit;
        *(uint64_t*)((char*)this + 0x28) = 0;
    }
};

struct NPC
{
    char pad[0x2f8];
    Map* morphMap;
};

// src: PC_PDB_2019 0x1405bde80
void CopyMorphSlidersFrom(NPC* apThis, const Map* apSource)
{
    if (apSource->size != apSource->capacity)
    {
        void* zero = 0;
        if (!apThis->morphMap)
        {
            MemoryManager& mgr = MemoryManager::GetSingleton();
            void* memory = MemoryManager_Allocate(&mgr, 0x30, 0, false);
            Map* map = memory ? new (memory) Map(DAT_143715828) : (Map*)zero;
            apThis->morphMap = map;
        }
        BSTHashMapBase_CopyTo((void*)apSource, apThis->morphMap);
        return;
    }
    Map* old = apThis->morphMap;
    if (old)
    {
        BSTScatterTableBase_dtor((char*)old + 8);
        MemoryManager::GetSingleton();
        MemoryManager_Deallocate(DAT_1438cc980, old, false);
        apThis->morphMap = 0;
    }
}
}   // namespace f4m_1405bde80

// @f4 0x1405bdf70
// TESNPC::InitMorphRegionDefinitions   tesnpc.cpp:7003
namespace f4m_1405bdf80 {
enum class SkinRegion : uint32_t {
    Head = 0,
    Chest = 1,
    Arm = 2,
    Abdomen = 3,
    LowerBody = 4
};

struct SkinNodeName {
    const char* text;
};

struct SkinRegionEntry {
    SkinNodeName name;
    SkinRegion region;
    SkinRegionEntry* next;
};

struct SkinRegionMap {
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const SkinRegionEntry* chainEnd;
    size_t allocatorState;
    SkinRegionEntry* entries;
};

struct SkinNodeKeyPolicy {};

extern SkinRegionMap DAT_1437156d0;

SkinNodeName* BSFixedString_ctor(SkinNodeName* name, const char* text);
void BSFixedString_dtor(SkinNodeName* name);
void BSCRC32_GenerateCRC(uint32_t* hash, const char* text, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(SkinRegionMap* lookup, SkinRegionEntry* entries, uint32_t hash,
                   const SkinNodeName& name, const SkinRegion& region, const SkinNodeKeyPolicy& policy);
void BSTScatterTableBase_Rehash_3(SkinRegionMap* lookup);

void TESNPC_InitMorphRegionDefinitions()
{
    SkinNodeName name;

    {
        const SkinRegion region = SkinRegion::Head;
        const SkinNodeName* key = BSFixedString_ctor(&name, "Head_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Head;
        const SkinNodeName* key = BSFixedString_ctor(&name, "Face_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Head;
        const SkinNodeName* key = BSFixedString_ctor(&name, "Neck1_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = BSFixedString_ctor(&name, "Neck_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = BSFixedString_ctor(&name, "chest_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = BSFixedString_ctor(&name, "LBreast_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = BSFixedString_ctor(&name, "RBreast_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = BSFixedString_ctor(&name, "Chest_Rear_Skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = BSFixedString_ctor(&name, "Chest_Upper_Skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = BSFixedString_ctor(&name, "Neck_Low_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = BSFixedString_ctor(&name, "Spine2_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = BSFixedString_ctor(&name, "UpperBelly_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Chest;
        const SkinNodeName* key = BSFixedString_ctor(&name, "Spine2_Rear_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Abdomen;
        const SkinNodeName* key = BSFixedString_ctor(&name, "Spine1_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Abdomen;
        const SkinNodeName* key = BSFixedString_ctor(&name, "Belly_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Abdomen;
        const SkinNodeName* key = BSFixedString_ctor(&name, "Spine1_Rear_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor(&name, "LArm_ForeArm3_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor(&name, "LArm_ForeArm2_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor(&name, "LArm_ForeArm1_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor(&name, "LArm_UpperTwist2_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor(&name, "LArm_UpperFat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor(&name, "LArm_UpperTwist1_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor(&name, "LArm_UpperArm_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor(&name, "LArm_CollarBone_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor(&name, "LArm_ShoulderFat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor(&name, "RArm_ForeArm3_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor(&name, "RArm_ForeArm2_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor(&name, "RArm_ForeArm1_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor(&name, "RArm_UpperTwist2_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor(&name, "RArm_UpperFat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor(&name, "RArm_UpperTwist1_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor(&name, "RArm_UpperArm_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor(&name, "RArm_CollarBone_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::Arm;
        const SkinNodeName* key = BSFixedString_ctor(&name, "RArm_ShoulderFat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = BSFixedString_ctor(&name, "LLeg_Calf_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = BSFixedString_ctor(&name, "LLeg_Calf_Low_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = BSFixedString_ctor(&name, "LLeg_Thigh_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = BSFixedString_ctor(&name, "LLeg_Thigh_Low_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = BSFixedString_ctor(&name, "LLeg_Thigh_Fat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = BSFixedString_ctor(&name, "RLeg_Calf_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = BSFixedString_ctor(&name, "RLeg_Calf_Low_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = BSFixedString_ctor(&name, "RLeg_Thigh_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = BSFixedString_ctor(&name, "RLeg_Thigh_Low_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        SkinNodeName detailName;
        const SkinNodeName* key = BSFixedString_ctor(&detailName, "RLeg_Thigh_Fat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&detailName);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = BSFixedString_ctor(&name, "Pelvis_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        SkinNodeName detailName;
        const SkinNodeName* key = BSFixedString_ctor(&detailName, "RButtFat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&detailName);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        const SkinNodeName* key = BSFixedString_ctor(&name, "LButtFat_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&name);
    }

    {
        const SkinRegion region = SkinRegion::LowerBody;
        SkinNodeName detailName;
        const SkinNodeName* key = BSFixedString_ctor(&detailName, "Pelvis_Rear_skin");
        SkinNodeKeyPolicy policy;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key->text, 0);
        const uint32_t keyHash = hash;

        while (!BSTScatterTableKernel_SetAt_3(&DAT_1437156d0, DAT_1437156d0.entries, keyHash, *key, region, policy))
            BSTScatterTableBase_Rehash_3(&DAT_1437156d0);

        BSFixedString_dtor(&detailName);
    }
}
}   // namespace f4m_1405bdf80

// @f4 0x1405bfe80
// TESNPC::GetBodyMorphRegionValue   tesnpc.cpp:7077
namespace f4m_1405bfe90 {
struct TargetObject_1405bfe90 {
    uint8_t unk00[0x2d8];
    float** data_array;
};

extern "C" float TESNPC_GetBodyMorphRegionValue(TargetObject_1405bfe90* self, uint32_t index)
{
    if (self->data_array != nullptr)
    {
        if (index != 5)
        {
            float* array = self->data_array[0];
            return array[index];
        }
    }

    return 0.0f;
}
}   // namespace f4m_1405bfe90

// @f4 0x1405c00d0
// TESNPC::FreeDefaultNPC   tesnpc.cpp:2713
namespace f4m_1405c00e0 {
struct Releaseable0e0_1405c00e0 {
    virtual void unk00(int flags) = 0;
};

extern Releaseable0e0_1405c00e0* TESNPC_pDefaultNPC;

void TESNPC_FreeDefaultNPC()
{
    if (TESNPC_pDefaultNPC != 0) {
        TESNPC_pDefaultNPC->unk00(1);
        TESNPC_pDefaultNPC = 0;
    }
}
}   // namespace f4m_1405c00e0

// @f4 0x1405c0100
// TESNPC::QUsingAlternateHeadPartList   tesnpc.cpp:6209
namespace f4m_1405c0110 {
class BGSHeadPart;
class TESRace;
class TESNPC;

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class Key, class Value> class BSTDefaultScatterTable {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* terminator;
    void* allocator;
    Entry* entries;

public:
    const Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        const Entry* found = 0;
        if (entries) {
            const Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != terminator);
            }
        }
        return found;
    }

    bool GetAt(const Key& key, Value& value) const
    {
        const Entry* entry = Find(key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }
};

class TESActorBase {
protected:
    virtual ~TESActorBase();
    unsigned char opaqueFormData[0xc];
    uint32_t formID;
    unsigned char opaqueActorData[0x198];
};

class TESRaceForm {
protected:
    virtual ~TESRaceForm();
    TESRace* pRace;
};

class TESNPC : public TESActorBase, public TESRaceForm {
    unsigned char opaqueNPCData[0xa8];
    TESRace* pOriginalRace;

public:
    bool QUsingAlternateHeadPartList() const;
};

class Actor {
public:
    TESNPC* GetNPC() const;
};

class PlayerCharacter : public Actor {
    unsigned char opaquePlayerData[0xd10];

public:
    TESRace* pCharacterGenRace;
};

extern PlayerCharacter* pPlayer;
extern BSTDefaultScatterTable<const TESNPC*, BSTArray<BGSHeadPart*>*> DAT_143715308;

// src: PC_PDB_2019 0x1405c0110
bool TESNPC::QUsingAlternateHeadPartList() const
{
    if (formID == 7 && pPlayer) {
        BSTArray<BGSHeadPart*>* headParts = 0;
        DAT_143715308.GetAt(pPlayer->GetNPC(), headParts);
        const TESRace* race = pPlayer->pCharacterGenRace;
        return race && race != pRace && headParts;
    }
    return pOriginalRace && pOriginalRace != pRace;
}
}   // namespace f4m_1405c0110

// @f4 0x1405c0220
// TESNPC::GetAlternateHeadPartList   tesnpc.cpp:6226
namespace f4m_1405c0230 {
struct Target {
    void* first;
    uint32_t pad08;
    uint32_t pad0c;
    uint32_t active;
};

struct Entry {
    void* key;
    Target* value;
    Entry* next;
};

extern Entry* DAT_143715328;
extern uint32_t DAT_14371530c;
extern Entry* DAT_143715318;

void BSCRC32_GenerateCRC(uint32_t* out, void* key, uint32_t seed);

void* TESNPC_GetAlternateHeadPartList(void* key)
{
    void* result = 0;
    if (key) {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry* table = DAT_143715328;
        if (table) {
            Entry* e = table + ((DAT_14371530c - 1) & (uint64_t)hash);
            if (e && e->next) {
                Entry* sentinel = DAT_143715318;
                Entry* found = 0;
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
                Target* t = 0;
                if (found) t = found->value;
                {
                    if (t && t->active)
                        result = t->first;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1405c0230

// @f4 0x1405c02d0
// TESNPC::GetAlternateHeadPartListSize   tesnpc.cpp:6242
namespace f4m_1405c02e0 {
void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);  // CRC32 of the key

struct FormInfo
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint32_t id;     // 10
};

struct MapEntry
{
	void*     key;    // 00
	FormInfo* value;  // 08
	MapEntry* next;   // 10
};

struct MapIterator
{
	MapIterator(MapEntry* a_entry) : entry(a_entry) {}
	MapIterator(const MapIterator& a_rhs) : entry(a_rhs.entry) {}

	MapEntry* entry;
};

struct FormInfoMap
{
	MapIterator find(void* a_key) const { return MapIterator(Find(a_key)); }

	MapEntry* Find(void* a_key) const
	{
		uint32_t hash;
		BSCRC32_GenerateCRC(&hash, a_key, 0);
		if (!entries)
			return 0;
		MapEntry* probe = &entries[hash & (capacity - 1)];
		if (!probe || !probe->next)
			return 0;
		do {
			if (probe->key == a_key)
				return probe;
			probe = probe->next;
		} while (probe && probe != sentinel);
		return 0;
	}

	uint64_t  unk00;     // 00
	uint32_t  unk08;     // 08
	uint32_t  capacity;  // 0C
	uint32_t  unk10;     // 10
	uint32_t  unk14;     // 14
	MapEntry* sentinel;  // 18
	uint64_t  unk20;     // 20
	MapEntry* entries;   // 28
};

extern FormInfoMap TESNPC_AlternateHeadPartListMap;  // the global info map

// src: reasoned - id registered for a_key in the global map, or 0.
uint32_t TESNPC_GetAlternateHeadPartListSize(void* a_key)
{
	uint32_t result = 0;
	if (a_key) {
		MapIterator it = TESNPC_AlternateHeadPartListMap.find(a_key);
		if (it.entry && it.entry->value)
			result = it.entry->value->id;
	}
	return result;
}
}   // namespace f4m_1405c02e0

// @f4 0x1405c0680
// TESNPC::ClearThreadLocalStorage   tesnpc.cpp:2513
namespace f4m_1405c0690 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* NPCAutoCalc_pThreadLocalStorage;

struct Node_1405c0690 {
    Node_1405c0690* next;
};

extern "C" void TESNPC_ClearThreadLocalStorage()
{
    Node_1405c0690* node = static_cast<Node_1405c0690*>(NPCAutoCalc_pThreadLocalStorage);
    if (node != nullptr) {
        do {
            Node_1405c0690* cur = node;
            node = node->next;
            NPCAutoCalc_pThreadLocalStorage = node;
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, cur, false);
            node = static_cast<Node_1405c0690*>(NPCAutoCalc_pThreadLocalStorage);
        } while (node != nullptr);
    }
}
}   // namespace f4m_1405c0690

// @f4 0x1405c06f0
// TESNPC::BakeChargenMorphs   tesnpc.cpp:5087
namespace f4m_1405c0700 {
// src: PC_PDB_2019 0x1405c0700 (declaration types; members are read and written at byte offsets)

void NiNode_ForEachChild_2(uint8_t*, uint8_t*);
void NiAVObject_Update(uint8_t*, uint8_t*);

void TESNPC_BakeChargenMorphs(uint8_t* self, uint8_t* a1, uint64_t a2, uint64_t a3)
{
    uint8_t* a2_in = (uint8_t*)a2;
    uint8_t* a3_in = (uint8_t*)a3;
    uint64_t l48[3];
    uint64_t l30[5];
    if (((uint64_t)a1 != (uint64_t)0)) {
        a3 = (uint64_t)a3_in;
        a2 = (uint64_t)a2_in;
        *(uint64_t*)((uint8_t*)l30 + 0x8) = (uint64_t)0;
        *(uint64_t*)((uint8_t*)l30 + 0x10) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)l30 + 0x18) = 0;
        *(float*)((uint8_t*)l30) = 0.0f;
        NiAVObject_Update(a1, ((uint8_t*)l30));
        NiAVObject_Update((uint8_t*)a2, ((uint8_t*)l30));
        *(uint64_t*)((uint8_t*)l48) = (uint64_t)(uint8_t*)&a2;
        *(uint64_t*)((uint8_t*)l48 + 0x10) = (uint64_t)(uint8_t*)&a3;
        *(uint64_t*)((uint8_t*)l48 + 0x8) = (uint64_t)self;
        NiNode_ForEachChild_2(a1, ((uint8_t*)l48));
        return;
    } else {
        return;
    }
}
}   // namespace f4m_1405c0700

// @f4 0x1405c0790
// TESNPC::SetCombatStyle   tesnpc.cpp:3695
namespace f4m_1405c07a0 {
struct Obj {
    char m_pad_0x0[0x258];
    void* m_value;
};

void TESNPC_SetCombatStyle(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1405c07a0

// @f4 0x1405c07a0
// TESNPC::GetDefaultNPC   tesnpc.cpp:2697
namespace f4m_1405c07b0 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D(int);
};

extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern __int64 DAT_1458cf080;
extern __int64 TESNPC_pDefaultNPC;
__int64 TESDataHandler_GetFormOfTypeAtIndex(__int64, unsigned char, int);
void TESForm_SetTemporary(__int64);
__int64 TESNPC_ctor(__int64);
__int64 MemoryManager_Allocate(__int64, int, int, int);
void MemoryManager_UpdateInitState(__int64, __int64);

__int64 TESNPC_GetDefaultNPC(void)
{
    __int64 value;
    __int64 value2;
    __int64 value3;
    __int64 ptr;
    __int64 result = TESNPC_pDefaultNPC;
    if (result == 0) {
        if (*(int*)DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
        }
        value = MemoryManager_Allocate((__int64)DAT_1438cc980, 776, 0, 0);
        if (value != 0) {
            value = TESNPC_ctor(value);
        }
        value2 = value;
        TESNPC_pDefaultNPC = value;
        TESForm_SetTemporary(value2);
        *(__int64*)((char*)TESNPC_pDefaultNPC + 0x1b8) = TESDataHandler_GetFormOfTypeAtIndex(DAT_1458cf080, 17, 0);
        value3 = TESDataHandler_GetFormOfTypeAtIndex(DAT_1458cf080, 13, 0);
        ptr = TESNPC_pDefaultNPC;
        *(__int64*)((char*)ptr + 0x240) = value3;
        ((VObject*)ptr)->Unk_0D(1024);
        result = TESNPC_pDefaultNPC;
    }
    return result;
}
}   // namespace f4m_1405c07b0

// @f4 0x1405c0940
// TESNPC::IntegrityCheckForPackFormLists   tesnpc.cpp:5380
namespace f4m_1405c0950 {
extern "C" void* TESForm_GetFile(void* self, int32_t id);
extern "C" void* TESForm_AddCompileIndex(void* out, void* arg);
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);

extern "C" void TESNPC_IntegrityCheckForPackFormLists(void* self, void** out, void* arg)
{
    if (*out == nullptr || arg == nullptr) {
        return;
    }
    uint32_t id = *reinterpret_cast<uint32_t*>(out);
    int32_t local = static_cast<int32_t>(id);
    void* a = TESForm_GetFile(self, -1);
    TESForm_AddCompileIndex(&local, a);
    void* result = TESForm_GetFormByNumericID(static_cast<uint32_t>(local));
    if (result != nullptr && *reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(result) + 0x1A) == 0x5E) {
        *out = result;
        return;
    }
    *out = nullptr;
}
}   // namespace f4m_1405c0950

// @f4 0x1405c0ee0
// TESNPC::SetSoundCreature   tesnpc.cpp:5173
namespace f4m_1405c0ef0 {
struct ItemArray_1405c0ef0 : BSTArrayHeapAllocator {
    BSTArrayBase items;
};

struct Object_1405c0ef0 {
    uint8_t unk00[0x68];
    void* unk68;
    uint32_t flags;
    uint8_t unk74[0x21c];
    ItemArray_1405c0ef0* array;
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);
void TESActorBaseData_SetFlagBit(void* target, uint32_t size, uint32_t count, bool flag);

void TESNPC_SetSoundCreature(Object_1405c0ef0* object, ItemArray_1405c0ef0* newArray)
{
    uint32_t flags = object->flags;
    if (((uint8_t)(flags >> 8) & 1) != 0) {
        ItemArray_1405c0ef0* array = object->array;
        if (array) {
            if (array->data) {
                array->Deallocate();
                array->items.size = 0;
            }
            BSTArrayBase_dtor(&array->items);
            BSTArrayHeapAllocator_dtor(array);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            ((MemoryManager*)&DAT_1438cc980)->Deallocate(array, false);
        }
        TESActorBaseData_SetFlagBit(&object->unk68, 0x100, 0, true);
        object->array = newArray;
        return;
    }
    object->array = newArray;
}
}   // namespace f4m_1405c0ef0

// @f4 0x1405c10a0
// <lambda_aca36f50397ef17e7ac22af71f34f604>::operator()   bgsbasealias.h:166
namespace f4m_1405c10b0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_aca36f50_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1405c10b0

// @f4 0x1405c10d0
// <lambda_aca36f50397ef17e7ac22af71f34f604>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1405c10e0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_aca36f50(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1405c10e0

// @f4 0x1405c1150
// <lambda_abcb7d41e14d43998a9ca289306e9b94>::operator()   aiprocess.h:1380
namespace f4m_1405c1160 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_abcb7d41_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1405c1160

// @f4 0x1405c1180
// <lambda_98d7f784b9c20f658dab013ea6f1b329>::operator()   aiprocess.h:1395
namespace f4m_1405c1190 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_98d7f784_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1405c1190

// @f4 0x1405c11a0
// `anonymous namespace'::ModKeywords   tesnpcbridge.cxx:34
namespace f4m_1405c11b0 {
void BGSKeywordForm_ModKeywords();

void ModKeywords_f(void)
{
    BGSKeywordForm_ModKeywords();
    return;
}
}   // namespace f4m_1405c11b0

// @f4 0x1405c11b0
// `anonymous namespace'::ModForcedInventory   tesnpcbridge.cxx:44
namespace f4m_1405c11c0 {
// The constructors, destructors and InitialReserve of the BSTArray parts are not declared in BSTArray.h yet; they are
// called by placeholder with the address of the part.
void BSTArrayBase_ctor(void* apArray);                       // BSTArrayBase::BSTArrayBase
void BSTArrayBase_dtor(void* apArray);                       // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);  // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
bool BSTArrayBase_InitialReserve(void* apArray, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCapacity,
                   uint32_t auiItemSize);  // BSTArrayBase::InitialReserve

void MemoryManager_UpdateInitState(char* buffer, uint32_t* fence); // MemoryManager::UpdateInitState

// MemoryManager::GetSingleton's storage and its initialization fence.
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pHeap(nullptr), data(nullptr), capacity(0) {}

    void Deallocate();

    ScrapHeap* pHeap;
    void* data;
    uint32_t capacity;
};

inline void ConstructAllocator(BSTArrayHeapAllocator* apAllocator) {
    BSTArrayHeapAllocator_ctor(apAllocator);
}
inline void ConstructAllocator(BSScrapArrayAllocator*) {
}
inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator) {
    BSTArrayHeapAllocator_dtor(apAllocator);
}
inline void DestroyAllocator(BSScrapArrayAllocator*) {
}

struct CALCED_OBJECT;

template <class T>
inline void DestroyArrayItem(T& item) {
    item.~T();
}

inline void DestroyArrayItem(CALCED_OBJECT& item);

// src: PC_PDB_2019 array iterator symbols.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}

    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    BSTArrayIterator& operator++() {
        ++item;
        return *this;
    }

    T& operator*() const { return *item; }

private:
    T* item;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Initialize() {
        ConstructAllocator(this);
        BSTArrayBase_ctor(&size);
    }
    void Destroy() {
        Clear();
        BSTArrayBase_dtor(&size);
        DestroyAllocator(this);
    }

    BSTArrayIterator<T> begin() {
        T* items = static_cast<T*>(this->data);
        return BSTArrayIterator<T>(size == 0 ? nullptr : items);
    }

    BSTArrayIterator<T> end() {
        return BSTArrayIterator<T>(size == 0 ? nullptr : static_cast<T*>(this->data) + size);
    }

    void Clear() {
        if (this->data) {
            T* items = static_cast<T*>(this->data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                DestroyArrayItem(items[i]);
            }
            this->Deallocate();
            size = 0;
        }
    }

    uint32_t Add(const T& arItem);

    uint32_t Add(T&& arItem) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != static_cast<uint32_t>(-1)) {
            new (&static_cast<T*>(this->data)[index]) T(arItem);
        }
        return index;
    }
};

// A BSTArray that allocates from the thread's scrap heap.
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t auiInitialCapacity) {
        this->Initialize();
        BSTArrayBase_InitialReserve(&this->size, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiInitialCapacity, sizeof(T));
    }
};

template <class T, class Allocator, class Key>
bool RemoveFirstEqual(BSTArray<T, Allocator>& arArray, const Key& arItem);

class TESForm {
public:
    virtual ~TESForm();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual bool IsBoundObject() const;

    void* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint16_t usInGameFormFlags;
    uint8_t ucFormType;
};

// src: PC_PDB_2019 component layouts.
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

namespace BGSMod {
namespace Template {

class Item;

class Items : public BaseFormComponent {
public:
    BSTArray<Item*, BSTArrayHeapAllocator> items;
};

} // namespace Template
} // namespace BGSMod

class BGSTransform;

class BGSPreviewTransform : public BaseFormComponent {
public:
    BGSTransform* transform;
};

class BGSSoundTagComponent : public BaseFormComponent {};

class TESObject : public TESForm {};

class TESBoundObject : public TESObject {
public:
    struct BOUND_POINT {
        int16_t x;
        int16_t y;
        int16_t z;
    };

    struct BOUND_DATA {
        BOUND_POINT minimum;
        BOUND_POINT maximum;
    };

    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

static_assert(sizeof(TESBoundObject) == 104, "TESBoundObject size");

class TESGlobal;
struct INSTANCE_FILTER;

// src: reasoned from the ownership and condition data on leveled entries.
class ContainerItemExtra {
public:
    ~ContainerItemExtra();

    TESForm* owner;
    union {
        TESGlobal* global;
        int32_t requiredRank;
    } ownershipCondition;
    float healthMultiplier;
    const char* displayName;
};

// One object a leveled list resolved to.
struct CALCED_OBJECT {
    TESBoundObject* pForm;
    int32_t count;
    uint16_t level;
    const INSTANCE_FILTER* filter;
    ContainerItemExtra itemExtra;
    BSScrapArray<TESForm*> forms;
};

static_assert(sizeof(CALCED_OBJECT) == 88, "CALCED_OBJECT size");

inline void DestroyArrayItem(CALCED_OBJECT& item) {
    item.forms.Destroy();
    item.itemExtra.~ContainerItemExtra();
}

enum LeveledListAllBelowForce {
    LEVELED_LIST_ALL_BELOW_FORCE_NONE
};

class TESLeveledList {
public:
    void CalculateCurrentFormList(uint16_t ausLevel, uint16_t ausCount, BSScrapArray<CALCED_OBJECT>& arCalcedObjects,
                                  LeveledListAllBelowForce aeAllBelowForce, bool abUseFilters,
                                  INSTANCE_FILTER* apFilter, const char* apOverrideName);

    virtual ~TESLeveledList();
};

class TESLevItem : public TESBoundObject, public TESLeveledList {};

class Actor {
public:
    uint16_t GetLevel() const;
};

class PlayerCharacter : public Actor {};

extern PlayerCharacter* pPlayer;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    uint32_t uiRefCount;
};

class TESNPC {
public:
    class InstanceData : public TBO_InstanceData {
    public:
        BSTArray<TESBoundObject*, BSTArrayHeapAllocator>* pForcedInventory;
    };
};

namespace BGSMod {
namespace Property {

enum OP {
    OP_SET,
    OP_REM,
    OP_ADD
};

class Mod {
public:
    union DATATYPE {
        TESForm* pForm;
    };

    DATATYPE Data;
    uint32_t uiTarget : 11;
    uint32_t eOp : 2;
    uint32_t eType : 3;
    int16_t sStep;
};

}  // namespace Property
}  // namespace BGSMod

enum {
    FORM_TYPE_LVLI = 0x38
};

namespace {

// src: PC_PDB_2019 0x1405c11c0
void ModForcedInventory(TESNPC::InstanceData& arData, const BGSMod::Property::Mod& arMod, const TESBoundObject*,
                        unsigned char) {
    TESForm* form = arMod.Data.pForm;
    if (form && form->IsBoundObject()) {
        TESBoundObject* pobject = static_cast<TESBoundObject*>(form);
        if (!arData.pForcedInventory && arMod.eOp != BGSMod::Property::OP_REM) {
            typedef BSTArray<TESBoundObject*, BSTArrayHeapAllocator> InventoryArray;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            auto* manager = reinterpret_cast<MemoryManager*>(DAT_1438cc980);
            void* memory = manager->Allocate(sizeof(InventoryArray), 0, false);
            InventoryArray* inventory;
            if (memory) {
                inventory = new (memory) InventoryArray;
                inventory->Initialize();
            } else {
                inventory = nullptr;
            }
            arData.pForcedInventory = inventory;
        }
        if (arData.pForcedInventory) {
            switch (static_cast<int>(arMod.eOp)) {
            case BGSMod::Property::OP_REM:
                RemoveFirstEqual(*arData.pForcedInventory, pobject);
                break;
            case BGSMod::Property::OP_SET:
                arData.pForcedInventory->Clear();
                // A replacement clears the inventory before adding its new entries.
            case BGSMod::Property::OP_ADD:
                if (form->ucFormType == FORM_TYPE_LVLI) {
                    BSScrapArray<CALCED_OBJECT> calcobjA(16);
                    const uint16_t level = pPlayer->GetLevel();
                    static_cast<TESLevItem*>(form)->CalculateCurrentFormList(
                        level, 1, calcobjA, LEVELED_LIST_ALL_BELOW_FORCE_NONE, true, nullptr, nullptr);
                    for (const auto& calced : calcobjA) {
                        arData.pForcedInventory->Add(calced.pForm);
                    }
                    calcobjA.Destroy();
                } else {
                    arData.pForcedInventory->Add(static_cast<TESBoundObject*>(form));
                }
                break;
            }
            if (arData.pForcedInventory->size == 0) {
                auto* inventory = arData.pForcedInventory;
                if (inventory) {
                    inventory->Clear();
                    BSTArrayBase_dtor(&inventory->size);
                    BSTArrayHeapAllocator_dtor(inventory);
                    if (DAT_1438cce00 != 2) {
                        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                    }
                    reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(inventory, false);
                }
                arData.pForcedInventory = nullptr;
            }
        }
    }
}

}  // namespace
}   // namespace f4m_1405c11c0

// @f4 0x1405c14a0
// `anonymous namespace'::ModEnchantments   tesnpcbridge.cxx:101
namespace f4m_1405c14b0 {
void EnchantmentItem_ModEnchantments();

void ModEnchantments_f(void)
{
    EnchantmentItem_ModEnchantments();
    return;
}
}   // namespace f4m_1405c14b0

// @f4 0x1405c14b0
// `anonymous namespace'::ModMaterialSwaps   tesnpcbridge.cxx:111
namespace f4m_1405c14c0 {
void BGSMaterialSwap_ModMaterialSwaps();

void ModMaterialSwaps_f(void)
{
    BGSMaterialSwap_ModMaterialSwaps();
    return;
}
}   // namespace f4m_1405c14c0

// @f4 0x1405c14c0
// ModsXPOffset   tesnpcbridge.cxx:116
namespace f4m_1405c14d0 {
extern "C" uint16_t Property_Mod_StepValue(void* a, int32_t b, int32_t c, uint8_t d);

struct Cls_1405c14d0 {
    uint8_t unk00[0x34];
    int16_t unk34;
};

struct Vtbl_1405c14d0 {
    uint8_t unk00[0x2b8];
    void* (*fn2b8)(void* self);
};

extern "C" void ModsXPOffset_f(Cls_1405c14d0* self, void* a2, void* a3, uint8_t a4)
{
    int16_t cx;
    if (a3 != nullptr) {
        Vtbl_1405c14d0* vtbl = *reinterpret_cast<Vtbl_1405c14d0**>(a3);
        void* r = vtbl->fn2b8(a3);
        if (r != nullptr) {
            Vtbl_1405c14d0* vtbl2 = *reinterpret_cast<Vtbl_1405c14d0**>(a3);
            void* r2 = vtbl2->fn2b8(a3);
            cx = *reinterpret_cast<int16_t*>(reinterpret_cast<uint8_t*>(r2) + 0x34);
        } else {
            cx = 0;
        }
    } else {
        cx = 0;
    }
    uint16_t result = Property_Mod_StepValue(a2, self->unk34, cx, a4);
    self->unk34 = static_cast<int16_t>(result);
}
}   // namespace f4m_1405c14d0

// @f4 0x1405c1540
// GetsXPOffset   tesnpcbridge.cxx:117
namespace f4m_1405c1550 {
struct FUN_1405c1550_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    int32_t  value; // 0x08
};

// Reasoned: reports the 16-bit value at 0x34 as a kind-1 result.
struct FUN_1405c1550_Object
{
    bool GetsXPOffset_f(FUN_1405c1550_Result* result) const;

    uint8_t unk00[0x34];
    int16_t value; // 0x34
};

bool FUN_1405c1550_Object::GetsXPOffset_f(FUN_1405c1550_Result* result) const
{
    int32_t v = value;
    result->kind = 1;
    result->value = v;
    return true;
}
}   // namespace f4m_1405c1550

// @f4 0x1405c1560
// ModfColorRemappingIndex   tesnpcbridge.cxx:118
namespace f4m_1405c1570 {
// A small record whose interesting member is a float at +0x30.
struct ValueHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    float value;
};

// Provider of a ValueHolder through vtable slot 0x2B8.
struct ValueProvider
{
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual ValueHolder* GetValueHolder();
};

float Property_Mod_StepValue_2(void* source, float current, float delta, bool flag);

// Recomputes the holder's value from the source and the provider's entry.
void ModfColorRemappingIndex_f(ValueHolder* holder, void* source, ValueProvider* provider, bool flag)
{
    float delta = provider && provider->GetValueHolder() ? provider->GetValueHolder()->value : 0.0f;
    holder->value = Property_Mod_StepValue_2(source, holder->value, delta, flag);
}
}   // namespace f4m_1405c1570

// @f4 0x1405c15e0
// GetfColorRemappingIndex   tesnpcbridge.cxx:119
namespace f4m_1405c15f0 {
struct FUN_1405c15f0_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    float    value; // 0x08
};

// Reasoned: reports the float at 0x30 as a kind-0 result.
struct FUN_1405c15f0_Object
{
    bool GetfColorRemappingIndex_f(FUN_1405c15f0_Result* result) const;

    uint8_t unk00[0x30];
    float   value; // 0x30
};

bool FUN_1405c15f0_Object::GetfColorRemappingIndex_f(FUN_1405c15f0_Result* result) const
{
    float v = value;
    result->kind = 0;
    result->value = v;
    return true;
}
}   // namespace f4m_1405c15f0

// @f4 0x1405c1600
// `anonymous namespace'::GetComponentsNPC   tesnpc.cpp:283
namespace f4m_1405c1610 {
struct Subsystem_1405c1610;

struct QueryableObject_1405c1610 {
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* unk40();
    virtual void* unk48();
    virtual void* unk50();
    virtual void* unk58();
    virtual void* unk60();
    virtual void* unk68();
    virtual void* unk70();
    virtual void* unk78();
    virtual void* unk80();
    virtual void* unk88();
    virtual void* unk90();
    virtual void* unk98();
    virtual void* unka0();
    virtual void* unka8();
    virtual void* unkb0();
    virtual void* unkb8();
    virtual void* unkc0();
    virtual void* unkc8();
    virtual void* unkd0();
    virtual void* unkd8();
    virtual void* unke0();
    virtual void* unke8();
    virtual void* unkf0();
    virtual void* unkf8();
    virtual void* unk100();
    virtual void* unk108();
    virtual void* unk110();
    virtual void* unk118();
    virtual void* unk120();
    virtual void* unk128();
    virtual void* unk130();
    virtual void* unk138();
    virtual void* unk140();
    virtual void* unk148();
    virtual void* unk150();
    virtual void* unk158();
    virtual void* unk160();
    virtual void* unk168();
    virtual void* unk170();
    virtual void* unk178();
    virtual void* unk180();
    virtual void* unk188();
    virtual void* unk190();
    virtual void* unk198();
    virtual void* unk1a0();
    virtual void* unk1a8();
    virtual void* unk1b0();
    virtual void* unk1b8();
    virtual void* unk1c0();
    virtual void* unk1c8();
    virtual void* unk1d0();
    virtual void* unk1d8();
    virtual void* unk1e0();
    virtual void* unk1e8();
    virtual void* unk1f0();
    virtual void* unk1f8();
    virtual void* unk200();
    virtual void* unk208();
    virtual void* unk210();
    virtual void* unk218();
    virtual void* unk220();
};

void* GetComponentsNPC_f(QueryableObject_1405c1610* object, uint32_t kind)
{
    void* result = 0;
    if (kind == 0x544e4343) {
        if (object != 0)
            result = (char*)object + 0xd0;
    }
    else if (kind == 0x544a424f) {
        return object->unk220();
    }
    else if (kind == 0x41505041) {
        result = (char*)object + 0x220;
    }
    else if (kind == 0x53525043) {
        if (object != 0)
            result = (char*)object + 0x1a0;
    }
    else if (kind == 0x524c4643) {
        if (object != 0)
            result = (char*)object + 0x1f8;
    }
    else if (kind == 0x52544e43) {
        if (object != 0)
            result = (char*)object + 0x208;
    }
    return result;
}
}   // namespace f4m_1405c1610

// @f4 0x1405c1680
// <lambda_52269e97c076955c498720647ab1a299>::<lambda_52269e97c076955c498720647ab1a299>   tesnpc.cpp:649
namespace f4m_1405c1690 {
void* lambda_52269e97_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1405c1690

// @f4 0x1405c1690
// <lambda_52269e97c076955c498720647ab1a299>::operator()   tesnpc.cpp:646
namespace f4m_1405c16a0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

void BGSPropertySheet_SetPropertyValue(unsigned __int64, unsigned __int64, float);

unsigned int lambda_52269e97_op_call(Object* apThis, unsigned __int64 auiArg1)
{
	BGSPropertySheet_SetPropertyValue(apThis->u0 + 0x1a0, auiArg1, 0.0f);
	return 1;
}
}   // namespace f4m_1405c16a0

// @f4 0x1405c16e0
// <lambda_6cba09bc86df42690efc53febe05f70e>::operator()   tesnpc.cpp:1175
namespace f4m_1405c16f0 {
void BGSPropertySheet_SetPropertyValue(void* target, void* key, float value);

struct Owner_1405c16f0
{
    uint8_t unk000[0x1a0];
    uint8_t target[8]; // 0x1a0
};

struct Values_1405c16f0
{
    uint8_t unk00[0x12];
    uint8_t values[1]; // 0x12
};

// Reads the next byte value and applies it as a float.
struct Reader_1405c16f0
{
    int lambda_6cba09bc_op_call(void* key);

    Owner_1405c16f0*  owner;  // 0x00
    Values_1405c16f0* values; // 0x08
    uint32_t*         index;  // 0x10
};

int Reader_1405c16f0::lambda_6cba09bc_op_call(void* key)
{
    int value = values->values[(*index)++];
    BGSPropertySheet_SetPropertyValue(owner->target, key, (float)value);
    return 1;
}
}   // namespace f4m_1405c16f0

// @f4 0x1405c1730
// PresetIndexSortFunction   tesnpc.cpp:1585
namespace f4m_1405c1740 {
class BGSLocalizedStringBase_1405c1740 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual const char* GetString();   // 0x30? placeholder
    virtual const char* GetName();     // 0x40
};

class TESNPC {
public:
    char pad000[0x120];
    BGSLocalizedStringBase_1405c1740 fullName;   // 0x120
};

// src: PC_PDB_2019 0x1405c1740
int PresetIndexSortFunction(TESNPC* const& apPtr1, TESNPC* const& apPtr2)
{
    if (!apPtr1 || !apPtr2)
        return 0;
    const char* name2 = apPtr2->fullName.GetName();
    const char* name1 = apPtr1->fullName.GetName();
    return strcmp(name1, name2);
}
}   // namespace f4m_1405c1740

// @f4 0x1405c17b0
// NPCAutoCalc::Initialize   tesnpc.cpp:2290
namespace f4m_1405c17c0 {
struct Actor_1405c17c0;

struct Node_1405c17c0
{
    Actor_1405c17c0* actor;     // 0x00
    int32_t priority;           // 0x08
    Node_1405c17c0* prev;       // 0x10
    Node_1405c17c0* next;       // 0x18
};

struct Source_1405c17c0
{
    char pad00[0x58];
    char part[8];               // 0x58
};

float BGSPropertySheet_GetPropertyValue(void* part, Actor_1405c17c0* actor) throw();

class List_1405c17c0
{
public:
    Node_1405c17c0* head;       // 0x00

    int32_t NPCAutoCalc_Initialize(Node_1405c17c0* node, Actor_1405c17c0* actor, Source_1405c17c0* source);
};

int32_t List_1405c17c0::NPCAutoCalc_Initialize(Node_1405c17c0* node, Actor_1405c17c0* actor, Source_1405c17c0* source)
{
    node->actor = actor;
    node->priority = source ? (int64_t)BGSPropertySheet_GetPropertyValue(source->part, actor) : 0;
    Node_1405c17c0* current = head;
    if (!current)
    {
        node->next = current;
        node->prev = current;
        head = node;
        return node->priority;
    }

    bool pending = true;
    Node_1405c17c0* last = 0;
    bool done = false;
    while (!done)
    {
        if (!pending)
            done = true;
        else
        {
            Node_1405c17c0* next = current->next;
            last = current;
            if (current->priority <= node->priority)
            {
                if (current == head)
                    head = node;
                node->prev = current->prev;
                node->next = current;
                if (current->prev)
                    current->prev->next = node;
                current->prev = node;
                pending = false;
            }
            current = next;
            if (!current)
                done = true;
        }
    }
    if (pending && last)
    {
        last->next = node;
        node->prev = last;
        node->next = current;
    }
    return node->priority;
}
}   // namespace f4m_1405c17c0

// @f4 0x1405c19e0
// NPCAutoCalc::GetAVWeightPairPool   tesnpc.cpp:2472
namespace f4m_1405c19f0 {
extern "C"
{
    extern unsigned int _tls_index;
    extern "C" unsigned char DAT_1438ccdf0[0x40];
    extern "C" unsigned char DAT_1438cc970[0x40];
    extern "C" unsigned char DAT_1459dacc8[0x20];
    void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitState);
    void* MemoryManager_Allocate(char* apBuffer, unsigned long long auiSize, unsigned int auiAlign, bool abUnknown);
}

struct AVWeightPairPoolNode;
extern __declspec(thread) AVWeightPairPoolNode* DAT_146a8c8a8;
extern __declspec(thread) unsigned int etMemContextS;

namespace NPCAutoCalc
{
    class AVWeightPair
    {
    public:
        AVWeightPair() : unk00(0), pad08(0), unk10(0), unk18(0) {}

        unsigned long long unk00;
        unsigned int pad08;
        unsigned long long unk10;
        unsigned long long unk18;
    };

    class AVWeightPairPool
    {
    public:
        AVWeightPairPool() : healthPair(), actionPointsPair(), staminaPair() {}

        AVWeightPair healthPair;
        AVWeightPair actionPointsPair;
        AVWeightPair staminaPair;
    };

    AVWeightPairPool* GetAVWeightPairPool();
}

struct AVWeightPairPoolNode
{
    AVWeightPairPoolNode();

    AVWeightPairPoolNode* pNext;
    NPCAutoCalc::AVWeightPairPool pool;
};

inline AVWeightPairPoolNode::AVWeightPairPoolNode() : pNext(0), pool()
{
}

inline void* operator new(size_t auiSize)
{
    if (*(unsigned int*)(DAT_1438ccdf0 + 0x10) != 2)
        MemoryManager_UpdateInitState((char*)(DAT_1438cc970 + 0x10), &*(unsigned int*)(DAT_1438ccdf0 + 0x10));
    return MemoryManager_Allocate((char*)(DAT_1438cc970 + 0x10), auiSize, 0, false);
}

class MemoryContext
{
public:
    MemoryContext() : m_uiPrevious(etMemContextS)
    {
        etMemContextS = 101;
    }

    ~MemoryContext() { etMemContextS = m_uiPrevious; }

private:
    unsigned int m_uiPrevious;
};

// Q14: statement order, temporaries and loop/condition forms in this function were chosen to reproduce the original code.
// src: PC_PDB_2019 0x1405c19f0
NPCAutoCalc::AVWeightPairPool* NPCAutoCalc::GetAVWeightPairPool()
{
    NPCAutoCalc::AVWeightPairPool * pResult = 0;
    if (!DAT_146a8c8a8)
    {
        MemoryContext context;
        AVWeightPairPoolNode * pNode = new AVWeightPairPoolNode;
        AVWeightPairPoolNode * pHead =(AVWeightPairPoolNode *) *(void * *)(DAT_1459dacc8 + 0x10);
        DAT_146a8c8a8 = pNode;
        AVWeightPairPoolNode * pPrevious;
        do
        {
            pPrevious = pHead;
            pNode = DAT_146a8c8a8;
            pNode->pNext = pPrevious;
            pHead =(AVWeightPairPoolNode *) _InterlockedCompareExchange64((__int64 *)(DAT_1459dacc8 + 0x10),(__int64) DAT_146a8c8a8,(__int64) pPrevious);
        }
        while (pHead != pPrevious);
    }
    AVWeightPairPoolNode * pNode =(AVWeightPairPoolNode *) DAT_146a8c8a8;
    if (pNode)
    {
        pResult = & pNode->pool;
    }
    return pResult;
}
}   // namespace f4m_1405c19f0

// @f4 0x1405c1b10
// NPCAutoCalc::ClearThreadLocalStorage   tesnpc.cpp:2502
namespace f4m_1405c1b20 {
// One node of the global pending list.  src: reasoned name
struct PendingNode {
    PendingNode* m_pNext;       // 0x00
};

// The head of the global pending list.  src: reasoned name
extern "C" PendingNode* NPCAutoCalc_pThreadLocalStorage;

// The memory manager and its thread mode word.  src: reasoned name
extern "C" char DAT_1438cc980[];
extern "C" int DAT_1438cce00;

extern "C" void MemoryManager_UpdateInitState(void* manager, void* mode);
extern "C" void MemoryManager_Deallocate(void* manager, void* block, bool flag);

// Releases every pending node through the memory manager.  src: reasoned name
void NPCAutoCalc_ClearThreadLocalStorage()
{
    while (NPCAutoCalc_pThreadLocalStorage != 0) {
        PendingNode* node = NPCAutoCalc_pThreadLocalStorage;
        NPCAutoCalc_pThreadLocalStorage = node->m_pNext;

        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

        MemoryManager_Deallocate(DAT_1438cc980, node, false);
    }
}
}   // namespace f4m_1405c1b20

// @f4 0x1405c1b90
// <lambda_3816f56683d65b977e4b910705f65dde>::operator()   tesnpc.cpp:2857
namespace f4m_1405c1ba0 {
extern "C" {
    void BGSTypedKeywordValueArray_RemoveKeyword(void* param_rcx);
}

int32_t lambda_3816f566_op_call(void* param_rcx)
{
    void* param_rcx_deref = *(void**)param_rcx;
    void* param_rcx_offset = (uint8_t*)param_rcx_deref + 0x228;

    BGSTypedKeywordValueArray_RemoveKeyword(param_rcx_offset);

    return 1;
}
}   // namespace f4m_1405c1ba0

// @f4 0x1405c1bd0
// <lambda_82f0185dd8dfe618c6375559f2c99c42>::operator()   tesnpc.cpp:2865
namespace f4m_1405c1be0 {
extern "C" {
    void BGSTypedKeywordValueArray_AddKeyword(void* param_rcx);
}

int32_t lambda_82f0185d_op_call(void* param_rcx)
{
    void* param_rcx_deref = *(void**)param_rcx;
    void* param_rcx_offset = (uint8_t*)param_rcx_deref + 0x228;

    BGSTypedKeywordValueArray_AddKeyword(param_rcx_offset);

    return 1;
}
}   // namespace f4m_1405c1be0

// @f4 0x1405c1c20
// <lambda_7de9b6977689bbff1d705ee9bddaa762>::operator()   tesnpc.cpp:2922
namespace f4m_1405c1c30 {
struct Part_1405c1c30
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void Reset(int arg);        // 0x38
};

struct Entry_1405c1c30
{
    char pad00[0x1a];
    uint8_t type;                       // 0x1a
    char pad1b[0x4d];
    Part_1405c1c30 part;                // 0x68
};

struct Owner_1405c1c30
{
    char pad00[0x68];
    Part_1405c1c30 part;                // 0x68
};

struct EntryList_1405c1c30
{
    Entry_1405c1c30** entries;          // 0x00
};

Entry_1405c1c30* TESActorBaseData_GetTemplateForm(Part_1405c1c30* part, int index) throw();
bool TESActorBaseData_GetUsesTemplate(Part_1405c1c30* part) throw();
Entry_1405c1c30* TESNPC_GetDefaultNPC() throw();
unsigned int ShiftRightWordAt16ByF(const unsigned short* word) throw();

struct Closure_1405c1c30
{
    Owner_1405c1c30* owner;             // 0x00
    Entry_1405c1c30** result;           // 0x08
    EntryList_1405c1c30* list;          // 0x10

    Entry_1405c1c30* lambda_7de9b697_op_call(int index);
};

// src: PC_PDB_2019 0x1405c1c30 (TESNPC.cpp lambda operator(); callees TESActorBaseData::GetTemplateForm/GetUsesTemplate, TESNPC::GetDefaultNPC)
Entry_1405c1c30* Closure_1405c1c30::lambda_7de9b697_op_call(int index)
{
    Entry_1405c1c30* found = TESActorBaseData_GetTemplateForm(&owner->part, index);
    if (found && found->type == 0x2d)
        *result = found;
    Entry_1405c1c30** entries = list->entries;
    if (entries)
    {
        Entry_1405c1c30* e = entries[index];
        if (e && e->type == 0x2d)
            *result = e;
    }
    if (!*result)
    {
        *result = TESNPC_GetDefaultNPC();
    }
    else
    {
        uint8_t shifted = ShiftRightWordAt16ByF((const unsigned short*)&(*result)->part);
        if (!shifted && TESActorBaseData_GetUsesTemplate(&(*result)->part))
            (*result)->part.Reset(0);
    }
    return *result;
}
}   // namespace f4m_1405c1c30

// @f4 0x1405c1d00
// <lambda_5638f28cd1535fecfc4581d5c19b9dc0>::operator()   tesnpc.cpp:4210
namespace f4m_1405c1d10 {
// src: RTTI
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    // src: PC_PDB_2019, SaveData overloads
    template <class T>
    void SaveData(const T* source, uint32_t count)
    {
        if (count != 1)
        {
            SaveDataToBuffer(source, count * sizeof(T), 0, false);
            return;
        }

        const T value = *source;
        const uint32_t end = position + sizeof(T);
        if (end > capacity)
            ExpandBuffer(end);
        *reinterpret_cast<T*>(data + position) = value;
        position = end;
    }

protected:
    // src: PC_PDB_2019 0x140d0a110
    void ExpandBuffer(uint32_t size);
    void SaveDataToBuffer(const void* source, uint32_t size, uint32_t version, bool swapBytes);

    uint8_t* data;
    uint32_t capacity;
    uint32_t position;
};

// src: reasoned name for the callback that writes an ID and its value
struct SaveValueCallback
{
    BGSSaveGameBuffer*& buffer;
};

// src: PC_PDB_2019 0x1405c1d10
int lambda_5638f28c_op_call(const SaveValueCallback& callback, uint32_t auiID, float afValue)
{
    callback.buffer->SaveData(&auiID, 1);
    callback.buffer->SaveData(&afValue, 1);
    return 1;
}
}   // namespace f4m_1405c1d10

// @f4 0x1405c1dc0
// <lambda_4623e97c5adec8c8c277daf19aed40a7>::operator()   tesnpc.cpp:4222
namespace f4m_1405c1dd0 {
// addr: 0x1405c1dd0
// src: reasoned name, PC_PDB_2019 0x1405c1dd0, save game transform writer lambda

struct NiTransformData_1405c1dd0
{
    float m_afData[9];    // +0x00
};

struct SaveBufferLayout_1405c1dd0
{
    void* m_pUnk00;                 // +0x00
    unsigned char* m_pData;         // +0x08
    unsigned int m_uiCapacity;      // +0x10
    unsigned int m_uiPosition;      // +0x14
};

class BGSSaveGameBuffer : public SaveBufferLayout_1405c1dd0
{
public:
    template <class T>
    void Put(T aValue, unsigned int auiSize)
    {
        unsigned int uiNewPosition = m_uiPosition + auiSize;
        if (uiNewPosition > m_uiCapacity)
            ExpandBuffer(uiNewPosition);
        *(T*)(m_pData + m_uiPosition) = aValue;
        m_uiPosition = uiNewPosition;
    }

    void SaveData(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta)
    {
        if (auiSize == 4)
            Put(*(const unsigned int*)apData, auiSize);
        else
            SaveDataEndian(apData, auiSize, auiType, auiMeta);
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta);

protected:
    void ExpandBuffer(unsigned int auiSize);
};

struct SaveTransformClosure_1405c1dd0
{
    BGSSaveGameBuffer** m_ppBuffer;    // +0x00

    int lambda_4623e97c_op_call(unsigned int auiID, const NiTransformData_1405c1dd0& akTransform) const;
};

int SaveTransformClosure_1405c1dd0::lambda_4623e97c_op_call(unsigned int auiID, const NiTransformData_1405c1dd0& akTransform) const
{
    (*m_ppBuffer)->SaveData(&auiID, 4, 1, 0);
    (*m_ppBuffer)->SaveData(&akTransform, sizeof(akTransform), 1, 0);
    return 1;
}
}   // namespace f4m_1405c1dd0

// @f4 0x1405c1f10
// <lambda_e2fb1b88f1832920d6ba367edce3f652>::operator()   tesnpc.cpp:4318
namespace f4m_1405c1f20 {
namespace BSStreamer {
class ScrapStreamer
{
public:
    char pad0[0x10];
    uint8_t* pCurrent;

    template <class T> void Write(const T& aValue)
    {
        const uint8_t* p = (const uint8_t*)&aValue;
        for (int i = 0; i < (int)sizeof(T); ++i)
        {
            *pCurrent = p[i];
            ++pCurrent;
        }
    }
};
}

class BGSCharacterMorph
{
public:
    class Transform
    {
    public:
        void SaveTo(BSStreamer::ScrapStreamer& arStream) const;
    };
};

struct SaveTransformFunctor
{
    BSStreamer::ScrapStreamer* pStream;

    int operator()(uint32_t auiID, const BGSCharacterMorph::Transform& akTransform) const;
};

// src: PC_PDB_2019 0x1405c1f20
int SaveTransformFunctor::operator()(uint32_t auiID, const BGSCharacterMorph::Transform& akTransform) const
{
    pStream->Write(auiID);
    akTransform.SaveTo(*pStream);
    return 1;
}
}   // namespace f4m_1405c1f20

// @f4 0x1405c21a0
// <lambda_eff6b177c3625158bbdc37e2ee7911d3>::operator()   tesnpc.cpp:5101
namespace f4m_1405c21b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf4();
    virtual void vf3();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual Object2* vf10();
};

struct Object2
{
    uint8_t pad0[0x140];
    void* m140; // +0x140
};

struct Object3
{
    Object4* volatile m0; // +0x0
    char pad8[8];
    Object5* m10; // +0x10
    int lambda_eff6b177_op_call(Object* apArg2);
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    void* m0; // +0x0
    Object5& operator=(const Object5& rhs_) { m0 = rhs_.m0; return *this; }
};

struct Object6
{
    uint8_t pad0[0x140];
    void* m140; // +0x140
};

struct Object7
{
    uint8_t pad0[0x164];
    unsigned short m164; // +0x164
};

struct StackObj20
{
    void* volatile m0; // +0x0
    void* m8; // +0x8
};

extern bool BSFaceGenBaseMorphExtraData_sTag[];
void* TESNPC_ScaleSkinBones(void*, void*, int, int);
extern "C" void* NiNode_ForEachChild_3(void*, void*);
void* BSFaceGenBaseMorphExtraData_ResetAllBaseVertices(void*, void*);
void* MemoryManager_AutoScrapBuffer_ctor(void*, int32_t, uint32_t) throw();
void* MemoryManager_AutoScrapBuffer_dtor(void*);
void* NiObjectNET_GetExtraData(void*, void*);
void* BSGraphics_Utility_GetCustomizationRemapExtraData(void*);
uint8_t BSGraphics_Utility_ApplyExtraDataRemapBones(void*, void*);
void* BSGraphics_Utility_BakeSkinningToSkinnedGeometry(void*, void*, void*);
unsigned char BSGraphics_Utility_CreateCustomizationRemapData(void*, void*, void*) throw();
int Object3::lambda_eff6b177_op_call(Object* apArg2)
{
    Object7* tmp;
    
    StackObj20 tmp3;
    unsigned char tmp4;
    Object2* result;
    
    void* value3;
    void* result2;
    void* result3;
    unsigned char result4;
    void* result5;
    void* result6;
    void* result7;
    void* value10;
    unsigned char result8;
    void* result9;
    void* result10;
    void* result11;
    void* result12;
    result = (Object2*)apArg2->vf10();
    tmp = (Object7*)result;
    Object4* __restrict value2;
    if (result && result->m140 != 0)
    {
        Object6* tmp2;
        value2 = this->m0;
        tmp2 = 0;
        tmp3.m0 = &tmp;
        value3 = value2->m0;
        tmp3.m8 = &tmp2;
        result2 = NiNode_ForEachChild_3(value3, &tmp3);
        if (tmp2 != 0)
        {
            result3 = BSGraphics_Utility_GetCustomizationRemapExtraData(tmp2);
            void* value15;
            if (result3 != 0)
            {
                tmp4 = 0;
                result4 = BSGraphics_Utility_ApplyExtraDataRemapBones(tmp2, &tmp4);
                if (result4 == 0)
                {
                    goto L_116;
                }
                if (tmp4 != 0)
                {
                    auto t1 = tmp2->m140;
                    result5 = TESNPC_ScaleSkinBones(t1, this->m10->m0, 0, 0);
                }
                result6 = BSGraphics_Utility_BakeSkinningToSkinnedGeometry(tmp, tmp2, result3);
                value15 = result3;
            }
            else
            {
                result7 = MemoryManager_AutoScrapBuffer_ctor(&tmp4, (tmp->m164 + tmp->m164 * 2) << 2, 8);
                value10 = (*(void**)&tmp4);
                result8 = BSGraphics_Utility_CreateCustomizationRemapData(tmp, tmp2, (*(void**)&tmp4));
                if (result8 != 0)
                {
                    result9 = BSGraphics_Utility_BakeSkinningToSkinnedGeometry(tmp, tmp2, value10);
                }
                result10 = MemoryManager_AutoScrapBuffer_dtor(&tmp4);
                value15 = value10;
            }
            L_116: ;
        }
        if (tmp)
        {
            result11 = NiObjectNET_GetExtraData(tmp, BSFaceGenBaseMorphExtraData_sTag);
            if (result11 != 0)
            {
                result12 = BSFaceGenBaseMorphExtraData_ResetAllBaseVertices(result11, tmp);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1405c21b0

// @f4 0x1405c2320
// <lambda_3566300ad7e65a34460ec788c255b07d>::operator()   tesnpc.cpp:5111
namespace f4m_1405c2330 {
class DispatchInterface1405c2330_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t) = 0;
};

bool lambda_3566300a_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value121 = *reinterpret_cast<const uint64_t*>(value61);
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(value121 + 0x10);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (!(value191 != value151)) {
        const uint64_t value251 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult311 = reinterpret_cast<DispatchInterface1405c2330_1f*>(arg2)->Invoke(arg2, value121);
        if (!(callResult311 == 0)) {
            const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg1);
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value391);
            const uint16_t value451 = *reinterpret_cast<const uint16_t*>(value421 + 0x164);
            const uint16_t value521 = *reinterpret_cast<const uint16_t*>(callResult311 + 0x164);
            if (!(value521 != static_cast<uint16_t>(static_cast<uint32_t>(value451)))) {
                const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                *reinterpret_cast<uint64_t*>(value611) = callResult311;
            }
        }
    }
    const uint64_t value681 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value741 = *reinterpret_cast<const uint64_t*>(value681);
    return value741 == static_cast<uint64_t>(0);
}
}   // namespace f4m_1405c2330

// @f4 0x1405c23e0
// <lambda_515a81c7c492877fbcd3b4ff787a5aaf>::operator()   tesnpc.cpp:5918
namespace f4m_1405c23f0 {
// src: PC_PDB_2019 0x1405c23f0 (declaration types; members are read and written at byte offsets)

uint8_t* TESRace_GetOwnerMorphGroupForPreset(uint8_t*, uint32_t);
uint8_t* TESRace_GetMorphPreset(uint8_t*, uint32_t);

bool lambda_515a81c7_op_call(uint8_t* a0, uint32_t a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t t0;
    uint64_t t1;
    uint8_t* r2;
    uint64_t t3;
    uint64_t t4;
    uint8_t* r5;
    uint64_t t6;
    t0 = *(uint64_t*)(a0);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x1b8);
    r2 = TESRace_GetMorphPreset((uint8_t*)t1, a1);
    if (((uint64_t)r2 != (uint64_t)0)) {
        t3 = *(uint64_t*)(a0);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x1b8);
        r5 = TESRace_GetOwnerMorphGroupForPreset((uint8_t*)t4, a1);
        if (((uint64_t)r5 == *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0x8)))) {
            t6 = *(uint64_t*)(a0 + 0x10);
            *(uint8_t*)((uint8_t*)(uint8_t*)t6) = (uint8_t)0x0;
            v0 = (uint8_t*)t6;
        } else {
            v0 = r5;
        }
        v1 = v0;
    } else {
        v1 = 0;
    }
    return (*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0x10)) != (uint8_t)0x0);
}
}   // namespace f4m_1405c23f0

// @f4 0x1405c2450
// <lambda_b294399e6d5785bb3dc59f92c6c1edb0>::operator()   tesnpc.cpp:6016
namespace f4m_1405c2460 {
void TESNPC_RemoveHeadPart(void* object, void* context, bool flag);

int lambda_b294399e_op_call(void** object, void* context)
{
    TESNPC_RemoveHeadPart(*object, context, true);
    return 1;
}
}   // namespace f4m_1405c2460

// @f4 0x1405c2480
// <lambda_fdc2ba580b2a2dd3ed3ec7bd8b4c6bd3>::operator()   tesnpc.cpp:6163
namespace f4m_1405c2490 {
uint64_t TESNPC_AddHeadPart(uint64_t, uint64_t, uint8_t, uint32_t, uint8_t);

uint32_t lambda_fdc2ba58_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    TESNPC_AddHeadPart(value1, arg2, 1, 0, 1);
    return 1;
}
}   // namespace f4m_1405c2490

// @f4 0x1405c2970
// <lambda_f273d9393c62cfeb8aec4c4c05211a96>::operator()   tesnpc.cpp:6497
namespace f4m_1405c2980 {
enum SEX { SEX_MALE = 0, SEX_FEMALE = 1 };

struct TESNPC {
    SEX GetSex();  // src: PC_PDB_2019 TESActorBase::GetSex
};

// Template record holding one record per sex.
struct TemplateForm {
    char unknown0[0x218];
    void* bySex[2];
};

struct TemplateEntry {
    void* key;
    TemplateForm* form;
};

struct TemplateArray {
    TemplateEntry* entries;
    unsigned int capacity;
    unsigned int padding;
    unsigned int count;

    unsigned int GetSize() const { return count; }
    TemplateEntry& operator[](unsigned int idx) { return entries[idx]; }
};

struct ActorForm {
    char unknown0[0x1a];
    unsigned char formType;
    char unknown1[0x2a8 - 0x1b];
    TemplateArray templates;
};

struct TemplateLambda {
    void** result;
    TESNPC* npc;
    TemplateForm** found;

    int operator()(ActorForm*& arItem) const;
};

// src: PC_PDB_2019 0x1405c2980
int TemplateLambda::operator()(ActorForm*& arItem) const
{
        int keepGoing = 1;
        if (arItem && arItem->formType == 0x1d) {
            TemplateArray* list = &arItem->templates;
            unsigned int n = list ? list->GetSize() : 0;
            if (n != 0) {
                for (unsigned int i = 0; keepGoing == 1 && i < n; ++i) {
                    TemplateForm* form = list->entries[i].form;
                    *result = form->bySex[npc->GetSex()];
                    if (*result) {
                        *found = form;
                        keepGoing = 0;
                    }
                }
            }
        }
        return keepGoing;
}
}   // namespace f4m_1405c2980

// @f4 0x1405c2a70
// <lambda_b806f3b02f9f77e012e526fb88030acd>::operator()   tesnpc.cpp:6528
namespace f4m_1405c2a80 {
class Payload {
public:
    virtual ~Payload();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct Target {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Source {
    uint8_t pad[0x18];
    Target* target;
    uint8_t pad2[0x30 - 0x20];
    Payload* payload;
};

struct Holder {
    Target* current;
};

struct Context {
    Holder* holder;
    Payload** slot;
    void* table;
};

Payload** BSTObjectArena_Reserve(void* table);

bool lambda_b806f3b0_op_call(Context* context, void* unused, Source* source)
{
    Target* target = source->target;
    if (!target)
        return true;
    Target* current = context->holder->current;
    if (current && target == current) {
        Payload** slot = context->slot;
        if (!*slot)
            *slot = source->payload;
        return true;
    }
    if ((bool)((target->flags >> 6) & 1))
        return true;
    Payload* payload = source->payload;
    if (payload)
        _InterlockedIncrement((long*)&payload->refCount);
    Payload** found = BSTObjectArena_Reserve(context->table);
    if (found)
        *found = payload;
    if (payload) {
        if (_InterlockedDecrement((long*)&payload->refCount) == 0)
            payload->DeleteThis();
    }
    return true;
}
}   // namespace f4m_1405c2a80

// @f4 0x1405c2b40
// <lambda_58b78af59acd90a5181ccb7dfe7458d2>::operator()   tesnpc.cpp:6571
namespace f4m_1405c2b50 {
class NiPoint3;
class BSFixedString;
struct BSTDefaultScatterTable;
template <class K, class V, class T> class BSTHashMap;
namespace BSSkin { class Instance; }

typedef BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> BoneScaleMap;

class TESNPC
{
public:
    static void ScaleSkinBones(BSSkin::Instance* apTargetSkin, const BoneScaleMap* apBoneScaleMap,
                               const BoneScaleMap* apScaleModifiers, const NiPoint3* apNeckFatAdjustment);
};

class NiAVObject
{
public:
    char pad0[0x28];
    NiAVObject* m_pkParent;   // 0x28
};

class BSGeometry : public NiAVObject
{
public:
    char pad30[0x140 - 0x30];
    BSSkin::Instance* spSkinInstance;   // 0x140
};

struct BSTObjectArenaScrapAlloc
{
    void* pScrapHeap;
};

template <class T, class A, int N>
class BSTObjectArena : public A
{
public:
    struct Page
    {
        char cBuffer[sizeof(T) * N];
        Page* pNext;
    };

    class iterator
    {
    public:
        iterator(char* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}

        bool operator!=(const iterator& arOther) const { return pPos != arOther.pPos; }
        T& operator*() const { return *reinterpret_cast<T*>(pPos); }
        iterator& operator++()
        {
            pPos += sizeof(T);
            if (pPos >= pPage->cBuffer + sizeof(T) * N) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }

        char* pPos;
        Page* pPage;
    };

    iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->cBuffer + sizeof(T) * N && pCurr->pNext) {
            pPos = pCurr->pNext->cBuffer;
        }
        return iterator(pPos, 0);
    }

    iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    Page* pHead;          // 0x08
    Page** ppTail;        // 0x10
    Page* pCurr;          // 0x18
    Page* pAvail;         // 0x20
    char* pCurrAddPos;    // 0x28
    char* pCurrHeadPos;   // 0x30
    unsigned int Size;    // 0x38
};

typedef BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 6> ObjectArena;

__forceinline unsigned int FindIndex(const ObjectArena& arArena, const NiAVObject* apObject)
{
    unsigned int uiIndex = 0;
    for (ObjectArena::iterator it = arArena.begin(), itEnd = arArena.end(); it != itEnd; ++uiIndex, ++it) {
        if (*it == apObject) {
            return uiIndex;
        }
    }
    return 0xffffffff;
}

__forceinline bool Contains(const ObjectArena& arArena, const NiAVObject* apObject)
{
    return FindIndex(arArena, apObject) < 0xffffffff;
}

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };
}

struct ScaleSkinClosure
{
    NiAVObject*& rpFaceNode;                 // 0x00
    ObjectArena& rModifiedObjects;           // 0x08
    void* pUnreferenced;                     // 0x10
    const BoneScaleMap*& rpBoneScaleMap;     // 0x18
    const BoneScaleMap*& rpScaleModifiers;   // 0x20
    bool& rbAdjustNeck;                      // 0x28
    NiPoint3& rNeckFatAdjustment;            // 0x30
};

// Visitor lambda of TESNPC.cpp, written as a plain function over its closure.
// src: PC_PDB_2019 0x1405c2b50
BSVisit::BSVisitControl lambda_58b78af5_op_call(ScaleSkinClosure* apClosure, BSGeometry* apGeom)
{
    BSSkin::Instance* pSkin = apGeom->spSkinInstance;
    if (pSkin) {
        bool bFace = apClosure->rpFaceNode == apGeom || apClosure->rpFaceNode == apGeom->m_pkParent;
        bool bModified = Contains(apClosure->rModifiedObjects, apGeom) ||
                         Contains(apClosure->rModifiedObjects, apGeom->m_pkParent);
        TESNPC::ScaleSkinBones(pSkin, apClosure->rpBoneScaleMap,
                               bModified ? apClosure->rpScaleModifiers : 0,
                               apClosure->rbAdjustNeck && (bModified || bFace) ? &apClosure->rNeckFatAdjustment : 0);
    }
    return BSVisit::kContinue;
}
}   // namespace f4m_1405c2b50

// @f4 0x1405c2d50
// `anonymous namespace'::GetIsFaceBone   tesnpc.cpp:6658
namespace f4m_1405c2d60 {
struct FixedString
{
    const char* entry;
};

struct SceneObject
{
    void** dispatch;
    uint32_t references;
    FixedString name;
};

const char* BSFixedString_QString(const FixedString* name);
const char* BSstristr_f(const char* text, const char* pattern);

bool GetIsFaceBone_f(const SceneObject* object)
{
    if (object)
    {
        const char* name = BSFixedString_QString(&object->name);
        if (name && BSstristr_f(name, "skin_bone") == name)
            return true;
    }
    return false;
}
}   // namespace f4m_1405c2d60

// @f4 0x1405c2da0
// `anonymous namespace'::ResetFaceBones   tesnpc.cpp:6665
namespace f4m_1405c2db0 {
// The owner the value is looked up from.  src: reasoned name
struct Owner {
    char pad00[0x10];
};

extern "C" void BSVisit_TraverseScenegraphNodes_2(Owner* self, uint32_t* value);

// Looks up a value into a local scratch slot.  src: reasoned name
void ResetFaceBones_f(Owner* self)
{
    uint32_t value;
    BSVisit_TraverseScenegraphNodes_2(self, &value);
}
}   // namespace f4m_1405c2db0

// @f4 0x1405c2dc0
// <lambda_989850a1c494a805c3857dcb2d6117ba>::operator()   tesnpc.cpp:6667
namespace f4m_1405c2dd0 {
struct StringHandle
{
    void* entry;
};

struct SceneObject
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    StringHandle name;
};

struct SceneVisitor;
extern StringHandle BSTransformExtra_TagS;
const char* BSFixedString_QString(const StringHandle* name);
const char* BSstristr_f(const char* string, const char* substring);
void NiObjectNET_RemoveExtraData(SceneObject* object, const StringHandle* tag);

uint32_t lambda_989850a1_op_call(SceneVisitor*, SceneObject* object)
{
    if (object)
    {
        const char* name = BSFixedString_QString(&object->name);
        if (name && BSstristr_f(name, "skin_bone") == name)
            NiObjectNET_RemoveExtraData(object, &BSTransformExtra_TagS);
    }
    return 0;
}
}   // namespace f4m_1405c2dd0

// @f4 0x1405c2e30
// <lambda_989850a1c494a805c3857dcb2d6117ba>::<helper_func_cdecl>   tesnpc.cpp:6673
namespace f4m_1405c2e40 {
uint64_t BSFixedString_QString(uint64_t);
uint64_t BSstristr_f(uint64_t, uint64_t);
uint64_t NiObjectNET_RemoveExtraData(uint64_t, uint64_t);

extern unsigned char DAT_142cbb030[];
extern unsigned char BSTransformExtra_TagS[];

uint32_t lambda_989850a1(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        const uint64_t callResult231 = BSFixedString_QString((arg1 + 16));
        if (!(callResult231 == 0)) {
            const uint64_t callResult461 = BSstristr_f(callResult231, reinterpret_cast<uintptr_t>(DAT_142cbb030));
            if (!(callResult461 != callResult231)) {
                NiObjectNET_RemoveExtraData(arg1, reinterpret_cast<uintptr_t>(BSTransformExtra_TagS));
            }
        }
    }
    return 0;
}
}   // namespace f4m_1405c2e40

// @f4 0x1405c2ed0
// <lambda_e90c382f61bdf9ddc6f590bd7b4fb35f>::operator()   tesnpc.cpp:6744
namespace f4m_1405c2ee0 {
uint64_t BSFixedString_QString(uint64_t);
uint64_t BSstristr_f(uint64_t, uint64_t);
uint64_t TESNPC_MorphFaceBone(uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_142cbb030[];

uint32_t lambda_e90c382f_op_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t callResult301 = BSFixedString_QString(arg2 + 0x10);
        if (!(callResult301 == 0)) {
            const uint64_t callResult531 = BSstristr_f(callResult301, reinterpret_cast<uintptr_t>(DAT_142cbb030));
            if (!(callResult531 != callResult301)) {
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
                const uint64_t value671 = *reinterpret_cast<const uint64_t*>(arg1);
                const uint8_t value731 = *reinterpret_cast<const uint8_t*>(value631);
                TESNPC_MorphFaceBone(value671, arg2, static_cast<uint32_t>(value731));
            }
        }
    }
    return 0;
}
}   // namespace f4m_1405c2ee0

// @f4 0x1405c2f80
// <lambda_5c4cb3bfb1833c1417258b122f933d67>::operator()   tesnpc.cpp:6782
namespace f4m_1405c2f90 {
bool TESRace_CalcFacialBoneTransform(void* source, void* delta, void* key, int32_t eventType, void* eventData, float scale);
void BGSCharacterMorph_Transform_op_add(void* accumulator, void* delta);

// Holds the source, the transform delta and the running totals for one
// transform event being dispatched.
struct TransformEventSink {
    void** sourceList;      // 0x00
    void* delta;            // 0x08
    void* key;              // 0x10
    float* scale;           // 0x18
    int32_t* appliedCount;  // 0x20
    void* accumulator;      // 0x28
};

// src: reasoned name
int32_t lambda_5c4cb3bf_op_call(TransformEventSink* sink, int32_t eventType, void* eventData)
{
    if (TESRace_CalcFacialBoneTransform(*sink->sourceList, sink->delta, sink->key, eventType, eventData, *sink->scale)) {
        ++*sink->appliedCount;
        BGSCharacterMorph_Transform_op_add(sink->accumulator, sink->delta);
    }
    return 1;
}
}   // namespace f4m_1405c2f90

// @f4 0x1405c3010
// <lambda_0ff3e5d8c1eb181ec3521a0ade3cda81>::operator()   tesnpc.cpp:7176
namespace f4m_1405c3020 {
// src: PC_PDB_2019 0x1405c3020

struct TreeNode_1405c3020 {
    uint64_t key[6];                  
    TreeNode_1405c3020* child[7];     
    uint32_t count;                   
};

struct Holder_1405c3020 {
    uint64_t unk00;                   
    uint64_t unk08;                   
    TreeNode_1405c3020* root;         
};

struct NPC_1405c3020 {
};

struct Context_1405c3020 {
    void** root;                      
    uint32_t* valuePtr;               
    uint64_t unk10;                   
    Holder_1405c3020* holder18;       
    NPC_1405c3020* npc20;             
};

struct LookupResult_1405c3020 {
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint32_t unk18;                   
    uint32_t field1c;                 
};

LookupResult_1405c3020* TESRace_GetMorphPreset(void* root, uint32_t id, uint32_t type, bool* out);
uint64_t TESRace_GetOwnerMorphGroupForPreset_2(void* root, uint32_t value, uint32_t subType);
void* TESRace_GetMorphSlider(void* root, uint32_t id);
void* TESRace_GetOwnerMorphGroupForSlider(void* root, uint32_t sex, uint32_t id);
void BSTBTreePolicy_SetAtImpl(Holder_1405c3020* holder, uint64_t* keyA, uint64_t* keyB);
extern "C" unsigned int TESActorBase_GetSex(void* npc);


int lambda_0ff3e5d8_op_call(Context_1405c3020* self, uint32_t id, uint32_t type, bool* out)
{
    LookupResult_1405c3020* lookup = TESRace_GetMorphPreset(*self->root, id, type, out);
    if (lookup != nullptr)
    {
        LookupResult_1405c3020* found = lookup;
        uint32_t field = found->field1c;
        uint64_t key = TESRace_GetOwnerMorphGroupForPreset_2(*self->root, *self->valuePtr, field);
        if (key == 0)
        {
            *out = true;
            return 1;
        }

        Holder_1405c3020* holder = self->holder18;
        TreeNode_1405c3020* node = holder->root;
        if (node != nullptr)
        {
            do
            {
                uint32_t count = node->count;
                uint32_t low = 0;
                uint32_t high = count;
                if (count > 0)
                {
                    while (low < high)
                    {
                        uint32_t mid = (low + high) >> 1;
                        if (key <= node->key[mid])
                            high = mid;
                        else
                            low = mid + 1;
                    }
                    if (high < count && node->key[high] == key)
                    {
                        *out = true;
                        return 1;
                    }
                }
                node = node->child[high];
            } while (node != nullptr);
        }
        BSTBTreePolicy_SetAtImpl(holder, &key, &key);
    }
    else
    {
        if (TESRace_GetMorphSlider(*self->root, id) != nullptr)
        {
            uint32_t sex = TESActorBase_GetSex(self->npc20);
            if (TESRace_GetOwnerMorphGroupForSlider(*self->root, sex, id) != nullptr)
                return 1;
            *out = true;
            return 1;
        }
        *out = true;
    }
    return 1;
}
}   // namespace f4m_1405c3020

// @f4 0x1405c3150
// <lambda_c93269ffaec65023a37b2e7da5bf9580>::operator()   tesnpc.cpp:7255
namespace f4m_1405c3160 {
struct Inner_1405c3160;

void* TESRace_GetMorphSlider(Inner_1405c3160* inner, uint32_t key);
void* TESRace_GetMorphPreset(Inner_1405c3160* inner, uint32_t key);

struct Outer_1405c3160
{
    Inner_1405c3160* inner;
};

int lambda_c93269ff_op_call(Outer_1405c3160** self, uint32_t key, void* unused, uint8_t* out)
{
    if (!TESRace_GetMorphSlider((*self)->inner, key))
    {
        if (!TESRace_GetMorphPreset((*self)->inner, key))
            *out = 1;
    }
    return 1;
}
}   // namespace f4m_1405c3160

// @f4 0x1405c31d0
// <lambda_3e80dd2d25b60428c2f064787a99b7ba>::operator()   tesnpc.cpp:7376
namespace f4m_1405c31e0 {
extern "C" void* TESActorBaseData_GetTemplateForm(void* self, uint32_t index);
extern "C" void TESActorBaseData_SetCopiedTemplate(void* self, uint32_t index);

struct Cls_1405c31e0 {
    void* unk00;
};

struct Cls_1405c31e0_rdx {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

struct Cls_1405c31e0_rdi {
    void* vtable;
};

extern "C" uint32_t lambda_3e80dd2d_op_call(Cls_1405c31e0* self, Cls_1405c31e0_rdx* arg)
{
    uint32_t ebx = 0;
    Cls_1405c31e0_rdx* rdx = arg;
    if (rdx == nullptr || rdx->unk1a != 0x2d) {
        rdx = nullptr;
    }
    Cls_1405c31e0_rdi* rdi = reinterpret_cast<Cls_1405c31e0_rdi*>(reinterpret_cast<uint8_t*>(rdx) + 0x68);
    while (ebx < 0xd) {
        void* rax = TESActorBaseData_GetTemplateForm(rdi, ebx);
        if (rax == self->unk00) {
            TESActorBaseData_SetCopiedTemplate(rdi, 0);
            void** vtbl = *reinterpret_cast<void***>(rdi);
            reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[7])(rdi, 0);
            break;
        }
        ++ebx;
    }
    return 1;
}
}   // namespace f4m_1405c31e0

// @f4 0x1405c3250
// <lambda_20415c28efd257cda1f07110c9b9b5d8>::operator()   tesnpc.cpp:7469
#pragma push_macro("VPAD")
#pragma push_macro("VPAD10")
namespace f4m_1405c3260 {
#define VPAD(n) virtual void VirtualPad##n();
#define VPAD10(t) VPAD(t##0) VPAD(t##1) VPAD(t##2) VPAD(t##3) VPAD(t##4) VPAD(t##5) VPAD(t##6) VPAD(t##7) VPAD(t##8) VPAD(t##9)

class BSGeometry;
class NiExtraData;
class BGSBodyPartData;

// Stand-ins at the PDB offsets; virtual slots from the listing.
class BSGeometrySegmentData {
public:
    unsigned int GetNumPrimitives(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const;
    char m_object[0x38];
    unsigned int uiSegToZeroMap;   // 0x38
};
class NiObjectNET {
public:
    virtual ~NiObjectNET();
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;
};
class NiAVObject : public NiObjectNET {
public:
    VPAD(1) VPAD(2) VPAD(3) VPAD(4) VPAD(5) VPAD(6) VPAD(7)
    virtual BSGeometry* IsGeometry();   // slot 8 (+0x40)
    unsigned int m_uiRefCount;
    BSFixedString m_name;      // 0x10
    char m_objectNET[0x28 - 0x18];
    NiAVObject* m_pkParent;    // 0x28
};
class BSGeometry : public NiAVObject {
public:
    VPAD(9) VPAD10(1) VPAD10(2) VPAD10(3) VPAD10(4) VPAD(50) VPAD(51) VPAD(52) VPAD(53) VPAD(54) VPAD(55) VPAD(56) VPAD(57) VPAD(58)
    virtual BSGeometrySegmentData* GetSegmentData();   // slot 59 (+0x1d8); the facts do not name it
};
class NiExtraData {
public:
    char m_extraData[0x20];
    NiAVObject* pNode;   // 0x20: the node the segment data belongs to (the facts do not name the class)
};
class BGSBodyPart {
public:
    BSFixedString NodeName;   // 0x0
    char partHead[0x80 + 0xa0 - 0x8];
    unsigned char cGeometrySegmentIndex;   // 0x120: Data.cGeometrySegmentIndex
};
class BGSBodyPartData {
public:
    char formHead[0x58];
    BGSBodyPart* pPartArray[26];   // 0x58
};
class TESRace {
public:
    BGSBodyPartData* GetBodyPartData() const;
};
extern BSFixedString BSConnectPoint_ChildOrigin_TagS;

namespace BSVisit {
enum BSVisitControl { kContinue = 1 };
}

// The nested lambda's captures (the race by reference, isegment by reference); its body is the out-of-line
// CheckUpSceneGraph<lambda_9a560339...> instance, called by address.
struct SegmentFinder {
    TESRace* const* ppRace;
    int* pisegment;
};
extern const NiAVObject* CheckUpSceneGraph_f(const NiAVObject* apObject, const SegmentFinder& arFunctor);

// The lambda's captures: the race by reference.
struct SegmentVisitor {
    TESRace* const* ppRace;
};

// External functions (bound by address via FUN_ names)
extern unsigned int BSGeometrySegmentData_GetNumPrimitives(BSGeometrySegmentData const* self, unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex);
extern NiExtraData* NiObjectNET_GetExtraData(NiObjectNET const* self, const BSFixedString& kKey);
extern BGSBodyPartData* TESRace_GetBodyPartData(TESRace const* self);

// src: PC_PDB_2019 0x1405c3260 (<lambda_20415c28efd257cda1f07110c9b9b5d8>::operator(), written as a plain function)
BSVisit::BSVisitControl lambda_20415c28_op_call(const SegmentVisitor* self, NiAVObject* apChild)
{
    if (apChild) {
        BSGeometry* pGeometry = apChild->IsGeometry();
        if (pGeometry) {
            BSGeometrySegmentData* pSegmentData = pGeometry->GetSegmentData();
            if (pSegmentData && BSGeometrySegmentData_GetNumPrimitives(pSegmentData, 0, 0xff)) {
                NiExtraData* pExtra = NiObjectNET_GetExtraData(pGeometry, BSConnectPoint_ChildOrigin_TagS);
                if (pExtra) {
                    int isegment = -1;
                    SegmentFinder finder = { self->ppRace, &isegment };
                    NiAVObject* pNode = pExtra->pNode;
                    if (pNode) {
                        bool isBodyPartRoot = true;
                        BGSBodyPartData* pBodyPartData = TESRace_GetBodyPartData(*self->ppRace);
                        bool bContinue = isBodyPartRoot;
                        for (unsigned int i = 0; i < 26 && bContinue; ++i) {
                            if (pBodyPartData->pPartArray[i]) {
                                isBodyPartRoot = pBodyPartData->pPartArray[i]->NodeName.pData != pNode->m_name.pData;
                                if (!isBodyPartRoot)
                                    isegment = pBodyPartData->pPartArray[i]->cGeometrySegmentIndex;
                                bContinue = isBodyPartRoot;
                            }
                        }
                        if (isBodyPartRoot)
                            CheckUpSceneGraph_f(pNode->m_pkParent, finder);
                        if (isegment >= 0)
                            pSegmentData->uiSegToZeroMap = isegment > 0 ? isegment : 0;
                    }
                }
            }
        }
    }
    return BSVisit::kContinue;
}
}   // namespace f4m_1405c3260
#pragma pop_macro("VPAD")
#pragma pop_macro("VPAD10")

// @f4 0x1405c33e0
// <lambda_9a560339be7abcfb1a84e68362dfad4d>::operator()   tesnpc.cpp:7487
namespace f4m_1405c33f0 {
// src: PDB 1.10.155 (BGSHeadPart::GetHeadPartForRace)
class BGSBodyPartData;

class TESRace {
public:
    BGSBodyPartData* GetBodyPartData() const;
};

struct BGSBodyPart {
    uint64_t name;
    uint8_t pad[0x118];
    uint8_t type;
};

class BGSBodyPartData {
public:
    uint8_t pad[0x58];
    BGSBodyPart* parts[0x1a];

    template <class Func>
    void ForEachPart(Func fn) const {
        bool cont = true;
        for (uint32_t i = 0; i < 0x1a && cont; ++i) {
            if (parts[i] != nullptr)
                cont = fn(parts[i]);
        }
    }
};

struct HeadPartContext {
    uint64_t pad0;
    uint64_t pad1;
    uint64_t name;
};

struct BodyPartOwner {
    TESRace** race;
    uint32_t* valueOut;
};

bool lambda_9a560339_op_call(BodyPartOwner* owner, HeadPartContext* context) {
    bool result = true;
    uint32_t* valueOut = owner->valueOut;
    BGSBodyPartData* list = owner->race[0]->GetBodyPartData();
    list->ForEachPart([&](BGSBodyPart* data) -> bool {
        result = data->name != context->name;
        if (!result)
            *valueOut = data->type;
        return result;
    });
    return result;
}
}   // namespace f4m_1405c33f0

// @f4 0x1405c34d0
// <lambda_9048c3904a9624575c92860fe242c264>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405c34e0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_9048c390_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1405c34e0

// @f4 0x1405c3550
// <lambda_a2aed6b5fb52365c4541d3e223e82d53>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405c3560 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_a2aed6b5_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405c3560

// @f4 0x1405c35d0
// <lambda_d9cfe4d595192ad3a89d09c956657d6b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405c35e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d08a0;
void BSResource_Streamer_RescheduleEntry_4(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_d9cfe4d5_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_4(&DAT_1458d08a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405c35e0

// @f4 0x1405c3650
// <lambda_703fb4a3a175cd18d2946839278ca7cc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405c3660 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_703fb4a3_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405c3660

// @f4 0x1405c36d0
// <lambda_af4f023f1ad7ed42f72eb38d5980f1a4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405c36e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_5(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_af4f023f_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_5(&DAT_1458d0800->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405c36e0

// @f4 0x1405c3750
// <lambda_1e85a525fe585cbf5ec6ec496a633ae6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1405c3760 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_6(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_1e85a525_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_6(&DAT_1458cf070->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405c3760

// @f4 0x1405c37e0
// <lambda_01f69bba7cc5169aed886d9a9ba391a1>::operator()   bgsmod_bridge.h:107
namespace f4m_1405c37f0 {
struct ContainerSlot_1405c37f0 {
    void* value;                        
};

struct HandlerContainer_1405c37f0 {
    ContainerSlot_1405c37f0* first;     
    ContainerSlot_1405c37f0* second;    
};

struct StatusObject_1405c37f0 {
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
    uint64_t unk58;    
    uint64_t unk60;    
    uint64_t unk68;    
    uint64_t unk70;    
    uint64_t unk78;    
    uint64_t unk80;    
    uint64_t unk88;    
    uint64_t unk90;    
    uint64_t unk98;    
    uint64_t unkA0;    
    uint64_t unkA8;    
    uint64_t unkB0;    
    uint64_t unkB8;    
    uint16_t unkC0;    
    uint8_t unkC2;     
};

struct IndexObject_1405c37f0 {
    uint64_t unk00;    
    uint32_t index;    
    uint32_t unk0c;    
};

typedef void (*HandlerFunc_1405c37f0)(void* first, IndexObject_1405c37f0* context, void* second);
typedef void (*HandlerCallFunc_1405c37f0)(void* first, IndexObject_1405c37f0* context, void* second, void* extra);

extern HandlerFunc_1405c37f0 Property_Bridge_PropertyA[];

int lambda_01f69bba_op_call(HandlerContainer_1405c37f0* container, StatusObject_1405c37f0* status, IndexObject_1405c37f0* context, void* extra)
{
    if (status != 0) {
        uint8_t flag = status->unkC2;
        if (flag != 0 && flag != 0x2d)
            return 1;
    }

    uint32_t index = context->index & 0x7ff;
    if (index >= 6)
        return 1;

    HandlerFunc_1405c37f0 handler = Property_Bridge_PropertyA[(uint64_t)index * 6];
    if (handler == 0)
        return 1;

    ((HandlerCallFunc_1405c37f0)handler)(container->first->value, context, container->second->value, extra);
    return 1;
}
}   // namespace f4m_1405c37f0

// @f4 0x1405c3870
// <lambda_1d7565dcc9741c594d69f0db67f4c925>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405c3880 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_1d7565dc_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1405c3880

// @f4 0x1405c3890
// <lambda_1d7565dcc9741c594d69f0db67f4c925>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1405c38a0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_1d7565dc(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1405c38a0

// @f4 0x1405c38e0
// <lambda_5ae331fdf1ba173c0b74b3585c822be0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405c38f0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_5ae331fd_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405c38f0

// @f4 0x1405c3930
// <lambda_5ae331fdf1ba173c0b74b3585c822be0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1405c3940 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5ae331fd(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1405c3940

// @f4 0x1405c39d0
// <lambda_ccff83c5bcd5e3369320f54ab20f1022>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405c39e0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458d08a0;

void BSResource_EntryDBBase_ForceLoadEntry_3(DispatchSink* sink, Record* record);

bool lambda_ccff83c5_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405c39e0

// @f4 0x1405c3a20
// <lambda_ccff83c5bcd5e3369320f54ab20f1022>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1405c3a30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void BSResource_EntryDBBase_ForceLoadEntry_3(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ccff83c5(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_3(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1405c3a30

// @f4 0x1405c3ae0
// <lambda_c47771f78f08c21c150c6901326b480e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405c3af0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_c47771f7_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405c3af0

// @f4 0x1405c3b30
// <lambda_c47771f78f08c21c150c6901326b480e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1405c3b40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c47771f7(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1405c3b40

// @f4 0x1405c3b90
// <lambda_47654ae875b8f0621584c6c7986aa736>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405c3ba0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_47654ae8_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1405c3ba0

// @f4 0x1405c3bb0
// <lambda_47654ae875b8f0621584c6c7986aa736>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1405c3bc0 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force_2(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_47654ae8(void* object) {
    BSResource_EntryDB_Force_2(DAT_1458d0800, object);
    return true;
}
}   // namespace f4m_1405c3bc0

// @f4 0x1405c3be0
// <lambda_f76362ca4475707df77bf65044f8812e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1405c3bf0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_f76362ca_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_1405c3bf0

// @f4 0x1405c3c00
// <lambda_f76362ca4475707df77bf65044f8812e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1405c3c10 {
extern void* DAT_1458cf070;
void BSResource_EntryDB_Force_3(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_f76362ca(void* object) {
    BSResource_EntryDB_Force_3(DAT_1458cf070, object);
    return true;
}
}   // namespace f4m_1405c3c10

// @f4 0x1405c3ca0
// <lambda_ed01a8b5d030d7d8f8b11ea385af7b11>::operator()   aiprocess.h:1441
namespace f4m_1405c3cb0 {
class TESForm;
class FormEntryArray;

struct FormEntry1405c3cb0 {
    TESForm* form;
};

struct FormTypeCollector1405c3cb0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry1405c3cb0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1405c3cb0(FormTypeCollector1405c3cb0* collector, const FormEntry1405c3cb0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1405c3cb0

// @f4 0x1405c3ce0
// <lambda_161bbcd6533951caef1865154bf11481>::operator()   aiprocess.h:1453
namespace f4m_1405c3cf0 {
void BSTArray_Add_2(void* apArg1);

int lambda_161bbcd6_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1405c3cf0

// @f4 0x1405c3d20
// <lambda_2b5e59b9dfda8b6259692be148a6044b>::operator()   actorvalue.h:345
namespace f4m_1405c3d30 {
// src: PC_PDB_2019 0x1405c3d30 (declaration types; members are read and written at byte offsets)

void BGSPropertySheet_SetPropertyValue(uint8_t*, uint8_t*, float);

uint32_t lambda_2b5e59b9_op_call(uint8_t* a0, uint8_t* a1)
{
    uint32_t t0;
    uint64_t t1;
    uint64_t t2;
    if (((uint64_t)a1 != (uint64_t)0)) {
        if ((*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0)) != 0xa)) {
            if ((*(uint32_t*)(a1 + 0x170) == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0)))) {
                if (((uint8_t)((uint8_t)(*(uint32_t*)(a1 + 0x16c) >> (uint8_t)0x1) & (uint8_t)0x1) == (uint8_t)0x0)) {
                    BGSPropertySheet_SetPropertyValue((uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0x8)) + (uint64_t)0x1a0), a1, 0.0f);
                }
            }
        } else {
            t0 = *(uint32_t*)(a1 + 0x16c);
            if (((uint8_t)((uint8_t)(t0 >> (uint8_t)0x1) & (uint8_t)0x1) == (uint8_t)0x0)) {
                t1 = *(uint64_t*)(a0 + 0x8);
                t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1);
                BGSPropertySheet_SetPropertyValue((uint8_t*)(t2 + (uint64_t)0x1a0), a1, 0.0f);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1405c3d30

// @f4 0x1405c3d90
// <lambda_42c641d777ae479d9c8e004964f58649>::operator()   actorvalue.h:345
namespace f4m_1405c3da0 {
class ActorValueInfo {
public:
    uint8_t unk000[0x16c];
    uint32_t uiFlags;           // 0x16c
    uint32_t eSkillType;        // 0x170

    bool IsHidden() const { return ((uiFlags >> 1) & 1) != 0; }
};

class BGSPropertySheet {
public:
    void SetPropertyValue(const ActorValueInfo& arInfo, float afValue);
};

struct NPCSkillData {
    uint8_t unk00[0x12];
    uint8_t ucSkillValues[1];   // 0x12
};

class TESNPC {
public:
    uint8_t unk000[0x1a0];
    BGSPropertySheet PropertySheet; // 0x1a0
};

// The values the skill loader walks through.
struct SkillLoadState {
    TESNPC* pNPC;               // 0x00
    NPCSkillData* pData;        // 0x08
    uint32_t* pIndex;           // 0x10
};

enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};

// Closure of the per-actor-value lambda in the NPC skill loader.
struct LoadSkillFunctor {
    const uint32_t* pSkillType;     // 0x00
    SkillLoadState* pState;         // 0x08

    ForEachResult lambda_42c641d7_op_call(ActorValueInfo* apForm);
};

// Sets one skill value from the loaded data for each matching actor value.
ForEachResult LoadSkillFunctor::lambda_42c641d7_op_call(ActorValueInfo* apForm)
{
    if (apForm) {
        uint32_t skillType = *pSkillType;
        if ((skillType == 10 || apForm->eSkillType == skillType) && !apForm->IsHidden()) {
            SkillLoadState* state = pState;
            float value = state->pData->ucSkillValues[(*state->pIndex)++];
            state->pNPC->PropertySheet.SetPropertyValue(*apForm, value);
        }
    }
    return FOR_EACH_CONTINUE;
}
}   // namespace f4m_1405c3da0

// @f4 0x1405c3e10
// <lambda_0af681fba83d21ca20b9c4177bc906e5>::operator()   tesobjectrefr.h:1072
namespace f4m_1405c3e20 {
extern "C" bool BGSInventoryItem_IsEquipped(void*, int);
extern "C" int lambda_f273d939_op_call(void*, void*);
int lambda_0af681fb_op_call(void** self, void* arg2) {
    if (BGSInventoryItem_IsEquipped(arg2, 0)) {
        return lambda_f273d939_op_call(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_1405c3e20

// @f4 0x1405c3e90
// <lambda_fee5c5e4fe4fe3bd9e8ef68caaa590fb>::operator()   bgsobjectinstanceextra.h:212
namespace f4m_1405c3ea0 {
// src: reasoned. A lambda body from TESNPC.cpp, written as a plain function over its by-reference captures:
// for each entry it notes which of the two entry kinds it has seen, and for entries of the wanted kind
// (3 = any) it runs the handler registered for the entry's type, unless the form is of the wrong kind.

class TESForm;

// One entry: the low 11 bits of the packed word are its type, the next two bits its kind.
struct PackedEntry
{
    enum
    {
        kTypeMask = 0x7FF,
        kKindShift = 11,
        kKindMask = 3,
        kKindAny = 3
    };

    unsigned int GetType() const { return uiPacked & kTypeMask; }
    unsigned int GetKind() const { return (uiPacked >> kKindShift) & kKindMask; }

    void* pData;            // 00
    unsigned int uiPacked;  // 08
};

// The handler table, one 0x30-byte record per entry type.
typedef void (*EntryHandler)(void* apTarget, PackedEntry* apEntry, void* apSource, bool abFlag);
struct EntryHandlerRecord
{
    EntryHandler pHandler;  // 00
    void* pUnused[5];
};
extern EntryHandlerRecord Property_Bridge_PropertyA[6];

// The form whose kind byte (+0xc2) filters the handlers.
class TESForm
{
public:
    char unk00[0xc2];
    unsigned char ucKind;   // c2
};

// The captures of the enclosing lambda that this one reaches through.
struct OuterCaptures
{
    void** ppTarget;    // 00
    void** ppSource;    // 08
};

struct Captures
{
    unsigned int* puiWantedKind;    // 00
    bool* pbSawKind1;               // 08
    bool* pbSawKind2;               // 10
    OuterCaptures* pOuter;          // 18
    TESForm** ppForm;               // 20
    bool* pbFlag;                   // 28
};

int lambda_fee5c5e4_op_call(Captures* apCaptures, PackedEntry* apEntry)
{
    if (*apCaptures->puiWantedKind != PackedEntry::kKindAny)
    {
        unsigned int uiKind = apEntry->GetKind();
        if (uiKind == 1)
            *apCaptures->pbSawKind1 = true;
        else if (uiKind == 2)
            *apCaptures->pbSawKind2 = true;
    }

    unsigned int uiWanted = *apCaptures->puiWantedKind;
    if (uiWanted == PackedEntry::kKindAny || apEntry->GetKind() == uiWanted)
    {
        bool bFlag = *apCaptures->pbFlag;
        TESForm* pForm = *apCaptures->ppForm;
        OuterCaptures* pOuter = apCaptures->pOuter;
        if (!pForm || !pForm->ucKind || pForm->ucKind == 0x2d)
        {
            unsigned int uiType = apEntry->GetType();
            if (uiType < 6)
            {
                EntryHandler pHandler = Property_Bridge_PropertyA[uiType].pHandler;
                if (pHandler)
                    pHandler(*pOuter->ppTarget, apEntry, *pOuter->ppSource, bFlag);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1405c3ea0

// @f4 0x1405c4030
// <lambda_3fd26022e3de0d59daefde10e342e3f3>::operator()   bgsobjectinstanceextra.h:289
namespace f4m_1405c4040 {
struct VisitContext;

// Visited item; its list lives at 0x88 and its category at 0xc5.
struct VisitedItem
{
    uint8_t headerData[0x88];
    uint8_t list[0x3d];  // 0x88
    uint8_t category;    // 0xc5
};

// Captured state of the visitor: an optional category filter plus the slots it reports through.
struct CategoryVisitor
{
    const bool* filterEnabled;
    const uint8_t* category;      // 0x08
    VisitedItem** current;        // 0x10
    bool* currentFlag;            // 0x18
    VisitContext* context;        // 0x20
};

void BGSMod_Container_ForEachPropertyMod(void* list, VisitContext* context);

// Visits one item: when it passes the filter, publishes it, processes its list, then clears the current item.
uint32_t lambda_3fd26022_op_call(CategoryVisitor* visitor, VisitedItem* item, uint32_t index, bool flag)
{
    if (!*visitor->filterEnabled || item->category == *visitor->category)
    {
        *visitor->current = item;
        *visitor->currentFlag = flag;
        BGSMod_Container_ForEachPropertyMod(item->list, visitor->context);
        *visitor->current = 0;
        *visitor->currentFlag = true;
    }
    return 1;
}
}   // namespace f4m_1405c4040

// @f4 0x1405c4100
// <lambda_caa849f6cb2aac058a66df5de67077e7>::operator()   aiprocess.h:1441
namespace f4m_1405c4110 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_caa849f6_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1405c4110

// @f4 0x1405c41c0
// <lambda_31775d251262e81180d9bf1434d5d535>::operator()   bgsobjectinstanceextra.h:190
namespace f4m_1405c41d0 {
struct WorkItem;

// Pointers to the fields a worker writes its progress into.
struct WorkState
{
    bool* inUse;            // 0x00
    uint8_t* ownerId;       // 0x08
    WorkItem** current;     // 0x10
    uint8_t* state;         // 0x18
    void* context;          // 0x20
};

// The caller's view of the worker that owns the state.
struct WorkerContext
{
    bool* active;           // 0x00
    WorkState* state;       // 0x08
};

// The part of a work item that is handed to the worker.
struct WorkSection
{
    uint8_t unknown[0x3D];
};

struct WorkItem
{
    uint8_t unknown00[0x10];
    uint32_t flags;         // 0x10
    uint8_t unknown14[0x74];
    WorkSection section;    // 0x88
    uint8_t ownerId;        // 0xC5
};

// The request that describes the work to perform.
struct WorkRequest
{
    uint8_t unknown0[5];
    uint8_t priority;       // 0x05
    bool skip;              // 0x06
};

extern void BGSMod_Container_ForEachPropertyMod(WorkSection* section, void* context);

int lambda_31775d25_op_call(WorkerContext* context, WorkItem* item, WorkRequest* request)
{
    if (request->skip)
        return 1;

    if (*context->active)
    {
        const bool selected = ((item->flags >> 7) & 1) != 0;
        if (selected)
            return 1;
    }

    uint8_t priority = request->priority;
    WorkState* state = context->state;
    if (*state->inUse && item->ownerId != *state->ownerId)
        return 1;

    *state->current = item;
    *state->state = priority;
    BGSMod_Container_ForEachPropertyMod(&item->section, state->context);
    *state->current = 0;
    *state->state = 1;
    return 1;
}
}   // namespace f4m_1405c41d0

// @f4 0x1405c4260
// <lambda_b05b8bcfe11e5d9c32009618dd538718>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_1405c4270 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t lambda_14c9fea1_op_call(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = lambda_14c9fea1_op_call(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t lambda_b05b8bcf_op_call(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::lambda_b05b8bcf_op_call(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1405c4270

// @f4 0x1405c42e0
// <lambda_2a6cbed1ddb31c9cc1dbe1c63cae995c>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_1405c42f0 {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t value);
int lambda_31775d25_op_call(void* object, void* found, uint32_t* source);

int lambda_2a6cbed1_op_call(void** object, uint32_t* source)
{
    void* found = BGSObjectInstanceExtra_GetModFromID(*source);
    if (found != NULL)
        return lambda_31775d25_op_call(*object, found, source);
    return 1;
}
}   // namespace f4m_1405c42f0

// @f4 0x1405c4330
// BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator<<<NiPoint3>   bsbasicstreamer.h:141
namespace f4m_1405c4340 {
struct FUN_1405c4340_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* unk10;
};

extern "C" FUN_1405c4340_Struct* BSStreamer_BaseT_op_shift_left(FUN_1405c4340_Struct* self, const uint8_t* src)
{
    const uint8_t* p = src + 2;
    uint64_t count = 2;
    do
    {
        self->unk10[0] = p[-2];
        ++self->unk10;
        self->unk10[0] = p[-1];
        ++self->unk10;
        self->unk10[0] = p[0];
        ++self->unk10;
        self->unk10[0] = p[1];
        ++self->unk10;
        self->unk10[0] = p[2];
        ++self->unk10;
        self->unk10[0] = p[3];
        ++self->unk10;
        p += 6;
        --count;
    } while (count != 0);
    return self;
}
}   // namespace f4m_1405c4340

// @f4 0x1405c43b0
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>::Add<NiPointer<NiAVObject> >   bstobjectarena.h:195
namespace f4m_1405c43c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x38];
    int m38; // +0x38
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


Object2* BSTObjectArena_Reserve(void*, void*);

int BSTObjectArena_Add(Object3* aP0, Object* apArg1)
{
    Object2* result = (Object2*)(BSTObjectArena_Reserve(aP0, apArg1));
    if (0 != result)
    {
        result->m0 = apArg1->m0;
    }
    int value5 = aP0->m38 - 1;
    if (apArg1->m0 != 0)
    {
        int value2 = aP0->m38 - 1;
        Object4* value3 = apArg1->m0;
        long count0 = _InterlockedDecrement((long*)&apArg1->m0->m8);
        if (count0 == 0)
        {
            value3->vf1();
            value5 = value2;
        }
    }
    return value5;
}
}   // namespace f4m_1405c43c0

// @f4 0x1405c4400
// AddUnique<BGSHeadPart *,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_1405c4410 {
class ScrapHeap;

struct BSScrapArrayOfPointers_1405c4410 {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void** Items() { return static_cast<void**>(allocator.data); }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (Items()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    uint32_t Push(void* const& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF) {
            new (&Items()[index]) void*(item);
        }
        return index;
    }

    uint32_t AddUnique(void* const& item);
};

// Returns the index of the item, appending it when the array does not hold it yet.
uint32_t BSScrapArrayOfPointers_1405c4410::AddUnique(void* const& item)
{
    uint32_t index = Find(item);
    if (index == 0xFFFFFFFF) {
        index = Push(item);
    }
    return index;
}
}   // namespace f4m_1405c4410

// @f4 0x1405c44b0
// AddUnique<BGSRelationship *,BSTArrayHeapAllocator>   bstarrayalg.h:351
namespace f4m_1405c44c0 {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t AddUnique_f(ElementArray* array, Element* const& element)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(array->allocator.data)[i] == element) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t slot = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(array->allocator.data)[slot];
            if (entry) {
                *entry = element;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace f4m_1405c44c0

// @f4 0x1405c4560
// BGSMod::Property::Mod::Apply<short>   bgsmod_property.h:176
namespace f4m_1405c4570 {
struct Arg2;
struct Arg1;

struct Arg2
{
	short u0;
};

struct Arg1
{
	short u0;
};

unsigned short Property_Mod_StepValue(unsigned __int64, unsigned int, unsigned int);

void Property_Mod_Apply(unsigned __int64 auiArg0, Arg1* apArg1, Arg2* apArg2)
{
	unsigned short r0 = Property_Mod_StepValue(auiArg0, apArg1->u0, apArg2->u0);
	unsigned __int64 v0 = r0;
	apArg1->u0 = (unsigned short)v0;
}
}   // namespace f4m_1405c4570

// @f4 0x1405c4580
// ArrayPartitionRecursive<TESNPC *,int __cdecl(TESNPC * const &,TESNPC * const &),BSScrapArrayAllocator>   bstarrayalg.inl:49
namespace f4m_1405c4590 {
struct SortItem_1405c4590;

typedef int (*ItemCompare_1405c4590)(SortItem_1405c4590* const* a, SortItem_1405c4590* const* b);

struct SortArray_1405c4590
{
    void* allocator;            // 0x00
    SortItem_1405c4590** data;  // 0x08
};

static inline void SwapItems_1405c4590(SortItem_1405c4590** a, SortItem_1405c4590** b)
{
    SortItem_1405c4590* temp = *b;
    *b = *a;
    *a = temp;
}

uint32_t ArrayPartitionRecursive_f(SortArray_1405c4590* self, ItemCompare_1405c4590 compare, uint32_t low, uint32_t high)
{
    SortItem_1405c4590** pivot = &self->data[low];
    uint32_t i = low;
    uint32_t j = high;
    while (i < j)
    {
        while (i < j)
        {
            SortItem_1405c4590** items = self->data;
            if (compare(&items[j], pivot) <= 0)
                break;
            --j;
        }
        while (i < j)
        {
            SortItem_1405c4590** items = self->data;
            if (compare(&items[i], pivot) > 0)
                break;
            ++i;
        }
        if (i < j)
            SwapItems_1405c4590(&self->data[j], &self->data[i]);
    }
    SwapItems_1405c4590(&self->data[j], &self->data[low]);
    return j;
}
}   // namespace f4m_1405c4590

// @f4 0x1405c4650
// ArrayQuickSortRecursive<TESNPC *,int __cdecl(TESNPC * const &,TESNPC * const &),BSScrapArrayAllocator>   bstarrayalg.inl:75
namespace f4m_1405c4660 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_f(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_1405c4660

// @f4 0x1405c4700
// `anonymous namespace'::CheckUpSceneGraph<<lambda_9a560339be7abcfb1a84e68362dfad4d> >   tesnpc.cpp:7434
namespace f4m_1405c4710 {
struct SceneObject
{
    void* vtable;
    uint32_t referenceCount;
    const char* name;
    void* controller;
    void* extraData;
    SceneObject* parent;
};

struct NodeSearch;

bool lambda_9a560339_op_call(NodeSearch* search, const SceneObject* node);

SceneObject* CheckUpSceneGraph_f(SceneObject* node, NodeSearch* search)
{
    SceneObject* result = 0;
    if (node)
    {
        result = lambda_9a560339_op_call(search, node) ? CheckUpSceneGraph_f(node->parent, search) : node;
    }
    return result;
}
}   // namespace f4m_1405c4710

// @f4 0x1405c4760
// BSTBTreePolicy<BGSCharacterMorph::Group const *,BGSCharacterMorph::Group const *,BSTScrapSet<BGSCharacterMorph::Group const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearEachImpl<BSTBTreePolicy<BGSC   bstbtree.h:359
namespace f4m_1405c4770 {
// A node in the managed list; its successor link sits at offset 0x30.
struct ListNode {
    char pad[0x30];
    ListNode* next;
};

// The owning container: a lock word, a held block, and the list head.
struct Owner {
    char pad0[8];
    uint32_t field8;
    uint32_t padC;
    void* field10;
    ListNode* head;
};

void BSTBTreePolicy_ClearNode(Owner* self, void* block, void* arg, bool flag);
void BSTObjectArenaScrapAlloc_Deallocate(Owner* self, ListNode* node);

void BSTBTreePolicy_ClearEachImpl(Owner* self, void* arg, bool flag) {
    BSTBTreePolicy_ClearNode(self, &self->field10, arg, flag);
    if (flag) {
        ListNode* node = self->head;
        while (node) {
            ListNode* old = node;
            node = node->next;
            BSTObjectArenaScrapAlloc_Deallocate(self, old);
        }
    }
    self->field8 = 0;
}
}   // namespace f4m_1405c4770

// @f4 0x1405c47c0
// BSTBTreePolicy<BGSCharacterMorph::Group const *,BGSCharacterMorph::Group const *,BSTScrapSet<BGSCharacterMorph::Group const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearNode<BSTBTreePolicy<BGSChara   bstbtree.h:1145
namespace f4m_1405c47d0 {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode(owner, child, context, release);
        }
        if (release) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace f4m_1405c47d0

// @f4 0x1405c48c0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:606
namespace f4m_1405c48d0 {
struct ScatterEntry_1405c48d0
{
    unsigned int key;
    float value;
    ScatterEntry_1405c48d0* next;
};

struct ExtractValueFunctor_1405c48d0
{
    float* pValue;
    bool operator()(const float& v) { *pValue = v; return true; }
};

struct ScatterKernel_1405c48d0
{
    unsigned int pad00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry_1405c48d0* pTerminator;

    bool BSTScatterTableKernel_ConditionalRemoveAt(ScatterEntry_1405c48d0* apTable, unsigned int auiHashValue,
                       const unsigned int& arKey, ExtractValueFunctor_1405c48d0& arFunctor);
};

// addr: 0x1405c48d0
// src: PC_PDB_2019 0x1405c48d0
// src: public symbol name, PC_PDB_2019 0x1405c48d0
bool ScatterKernel_1405c48d0::BSTScatterTableKernel_ConditionalRemoveAt(ScatterEntry_1405c48d0* apTable, unsigned int auiHashValue,
                                            const unsigned int& arKey, ExtractValueFunctor_1405c48d0& arFunctor)
{
    bool bRemoved = false;
    if (apTable) {
        ScatterEntry_1405c48d0* pEntry = &apTable[auiHashValue & (uiSize - 1)];
        if (pEntry->next) {
            ScatterEntry_1405c48d0* pPrev = 0;
            do {
                if (pEntry->key == arKey) {
                    bRemoved = arFunctor(pEntry->value);
                    if (bRemoved) {
                        ScatterEntry_1405c48d0* pNext = pEntry->next;
                        if (pNext == pTerminator) {
                            if (pPrev)
                                pPrev->next = pTerminator;
                            pEntry->next = 0;
                        } else {
                            pEntry->next = 0;
                            memcpy_s(pEntry, sizeof(*pEntry), pNext, sizeof(*pNext));
                            pNext->next = 0;
                        }
                        ++uiFree;
                    }
                } else {
                    pPrev = pEntry;
                    pEntry = pEntry->next;
                }
            } while (!bRemoved && pEntry != pTerminator);
        }
    }
    return bRemoved;
}
}   // namespace f4m_1405c48d0

// @f4 0x1405c49a0
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTa   bstscattertable.h:606
namespace f4m_1405c49b0 {
struct ScatterTableEntry1405c49b0
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry1405c49b0* next;
};

struct ScatterTable1405c49b0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1405c49b0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_1405c49b0(ScatterTable1405c49b0* table, ScatterTableEntry1405c49b0* entries, uint32_t hash, const uint64_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1405c49b0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1405c49b0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry1405c49b0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1405c49b0

// @f4 0x1405c4a80
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,Actor *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TE   bstscattertable.h:606
namespace f4m_1405c4a90 {
struct ScatterTableEntry1405c4a90
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry1405c4a90* next;
};

struct ScatterTable1405c4a90
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1405c4a90* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_1405c4a90(ScatterTable1405c4a90* table, ScatterTableEntry1405c4a90* entries, uint32_t hash, const uint64_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1405c4a90* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1405c4a90* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry1405c4a90* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1405c4a90

// @f4 0x1405c4b60
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Transform,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:606
namespace f4m_1405c4b70 {
struct ScatterEntry_1405c4b70 {
    uint32_t key;
    uint32_t val;
    uint8_t padVal[32];
    ScatterEntry_1405c4b70* next;
};

struct OutFunctor_1405c4b70 {
    uint32_t* outVal;
};

struct ScatterTable_1405c4b70 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterEntry_1405c4b70* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_1405c4b70* entries, uint32_t hash, const uint32_t& key, OutFunctor_1405c4b70& out);
};

// Removes a matching key from a scatter table bucket chain.
// src: PC_PDB_2019 0x1405c4b70
bool ScatterTable_1405c4b70::ConditionalRemoveAt(ScatterEntry_1405c4b70* entries, uint32_t hash, const uint32_t& key, OutFunctor_1405c4b70& out) {
    bool removed = false;
    if (entries) {
        ScatterEntry_1405c4b70* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint32_t k = key;
            ScatterEntry_1405c4b70* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    (void)out;
                    ScatterEntry_1405c4b70* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->next = 0;
                    } else {
                        cur->next = 0;
                        memcpy_s(cur, sizeof(ScatterEntry_1405c4b70), next, sizeof(ScatterEntry_1405c4b70));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1405c4b70

// @f4 0x1405c4c30
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESN   bstscattertable.h:606
namespace f4m_1405c4c40 {
struct ScatterEntry {
    const void* key;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable {
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ScatterEntry* chainEnd;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash,
                   const void* const& key)
{
    bool removed = false;
    if (entries) {
        ScatterEntry* entry = &entries[size_t(table->capacity - 1) & size_t(hash)];
        if (entry->next) {
            const void* wanted = key;
            ScatterEntry* previous = 0;
            do {
                if (entry->key == wanted) {
                    ScatterEntry* successor = entry->next;
                    removed = true;
                    if (successor == table->chainEnd) {
                        if (previous)
                            previous->next = table->chainEnd;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), successor, sizeof(*entry));
                        successor->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->chainEnd);
        }
    }
    return removed;
}
}   // namespace f4m_1405c4c40

// @f4 0x1405c4d00
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1181
namespace f4m_1405c4d10 {
extern "C" {
    int __fastcall lambda_0ff3e5d8_op_call(void* ctx, uint32_t key, float val, bool* removeFlag);
    void __fastcall BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct Entry_1405c4d10 {
    uint32_t key;
    float val;
    Entry_1405c4d10* next;
};

struct Table_1405c4d10 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_1405c4d10* sentinel;
    uint64_t pad18;
    Entry_1405c4d10* entries;
    void ForEachRemovable(void* ctx);
};

// Iterates scatter-table float entries with a visitor callback and erases flagged items.
// src: PC_PDB_2019 0x1405c4d10
void Table_1405c4d10::ForEachRemovable(void* ctx) {
    Entry_1405c4d10* cur = 0;
    Entry_1405c4d10* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_1405c4d10* end2 = entries ? entries + capacity : 0;
    int cont = 1;
    while (cur != end2 && cont == 1) {
        bool removeItem = false;
        cont = lambda_0ff3e5d8_op_call(ctx, cur->key, cur->val, &removeItem);
        if (removeItem) {
            Entry_1405c4d10* next = cur->next;
            if (next) {
                Entry_1405c4d10* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    BSCRC32_GenerateCRC_2(&h, cur->key, 0);
                    Entry_1405c4d10* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->key = next->key;
                    cur->val = next->val;
                    cur->next = next->next;
                    if (next < cur) {
                        ++cur;
                    }
                    toFree = next;
                }
                toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) {
                    go2 = false;
                } else {
                    ++cur;
                }
            }
        } else {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
}
}   // namespace f4m_1405c4d10

// @f4 0x1405c4e70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1181
namespace f4m_1405c4e80 {
extern "C" {
void* __fastcall TESRace_GetMorphSlider(void* owner, uint32_t key);
void* __fastcall TESRace_GetMorphPreset(void* owner, uint32_t key);
void __fastcall BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct IterEntry {
    uint32_t key;
    uint32_t val;
    IterEntry* next;
};
struct IterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry* sentinel;
    uint64_t pad18;
    IterEntry* entries;
    // src: PC_PDB_2019 0x1405c4e80
    void PruneMissingMorphs(void*** ctx);
};
void IterTable::PruneMissingMorphs(void*** ctx) {
    IterEntry* cur = 0;
    IterEntry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) { go = false; } else { ++cur; }
        }
    }
    IterEntry* end2 = entries ? entries + capacity : 0;
    while (cur != end2) {
        uint32_t k = cur->key;
        if (!TESRace_GetMorphSlider(**ctx, k) && !TESRace_GetMorphPreset(**ctx, k)) {
            IterEntry* next = cur->next;
            if (next) {
                IterEntry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    BSCRC32_GenerateCRC_2(&h, cur->key, 0);
                    IterEntry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) { bucket = bucket->next; }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->key = next->key;
                    cur->val = next->val;
                    cur->next = next->next;
                    if (next < cur) { ++cur; }
                    toFree = next;
                }
                toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) { go2 = false; } else { ++cur; }
            }
        } else {
            do { ++cur; } while (cur < end && !cur->next);
        }
    }
}
}   // namespace f4m_1405c4e80

// @f4 0x1405c5100
// BSTArray<float,BSTArrayHeapAllocator>::CopyTo<float,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_1405c5110 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1405c5110Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown1405c5110Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in the array.
class Unknown1405c5110Iterator {
public:
    explicit Unknown1405c5110Iterator(float* item) : item(item) {}
    float& operator*() const { return *item; }
    Unknown1405c5110Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1405c5110Iterator& other) const { return item != other.item; }

    float* item;
};

class Unknown1405c5110Array;

// FloatArray::SetSize.  src: f4decomp_symbols.json
bool BSTArray_SetSize(Unknown1405c5110Array* array, uint32_t size);

// A BSTArray<float> on the heap allocator.
class Unknown1405c5110Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1405c5110Iterator begin()
    {
        float* first = nullptr;
        if (size) {
            first = static_cast<float*>(data);
        }
        return Unknown1405c5110Iterator(first);
    }
    Unknown1405c5110Iterator end()
    {
        float* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<float*>(data) + size;
        }
        return Unknown1405c5110Iterator(last);
    }

    float& operator[](uint32_t index) { return static_cast<float*>(data)[index]; }

    // Copies every value of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_CopyTo(Unknown1405c5110Array& arDestArray);
};

bool Unknown1405c5110Array::BSTArray_CopyTo(Unknown1405c5110Array& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        BSTArray_SetSize(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown1405c5110Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, size, sizeof(float))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown1405c5110Functor functor;
                functor.vtable = DAT_142c4a948;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(float));
                functor.vtable = DAT_142c496c8;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) float(item);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1405c5110

// @f4 0x1405c5280
// BSTArray<TESBoundObject *,BSTArrayHeapAllocator>::CopyTo<TESBoundObject *,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_1405c5290 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1405c5290Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown1405c5290Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown1405c5290Iterator {
public:
    explicit Unknown1405c5290Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown1405c5290Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown1405c5290Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown1405c5290Item;

// A BSTArray of pointers on the heap allocator.
class Unknown1405c5290Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown1405c5290Item* T;

    Unknown1405c5290Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown1405c5290Iterator<const T>(first);
    }
    Unknown1405c5290Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown1405c5290Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown1405c5290Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown1405c5290Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        return BSTArrayBase_SetAllocSize(this, functor, capacity, count, sizeof(T));
    }

    void BSTArray_SetSize_2(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool BSTArray_CopyTo_2(const Unknown1405c5290Array* source, Unknown1405c5290Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->BSTArray_SetSize_2(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_1405c5290

// @f4 0x1405c5410
// BSTHashMapBase<BSTHashMapTraits<unsigned int,float,BSTDefaultScatterTable<unsigned int,float> > >::CopyTo<BSTHashMapTraits<unsigned int,float,BSTDefaultScatterTable<unsigned int,float> > >   bsthashmap.inl:35
namespace f4m_1405c5420 {
// The 16-byte element walked by the clear loop.
struct Entry {
    uint32_t field00;
    uint32_t field04;
    void*    field08;
};

// The array that the loop clears: size at +4, two range fields after it and
// the element block at +0x20.
struct Inner {
    uint32_t unk00;
    uint32_t count;      // +0x04
    uint32_t count10;    // +0x08
    uint32_t count14;    // +0x0c
    uint8_t  unk18[0x10];
    Entry*   data;       // +0x20
};

struct Container {
    uint8_t vtablePad[8];
    Inner   inner;       // +0x08
};

extern void BSTScatterTableKernel_NoOpFunctor_3(void* object, void* field);
extern void BSTScatterTableBase_ForEachImpl_5(Inner* inner, Container** source);

void BSTHashMapBase_CopyTo(Container* self, Container* source)
{
    if (self == source)
        return;

    Entry* entry = source->inner.data;
    if (entry != 0) {
        uint32_t count = source->inner.count;
        while (count != 0) {
            --count;
            if (entry->field08 != 0) {
                BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->field04);
                entry->field08 = 0;
            }
            ++entry;
        }
    } else {
        source->inner.count = 0;
    }

    uint32_t count = source->inner.count;
    source->inner.count10 = count;
    source->inner.count14 = count;
    Container* temp = source;
    BSTScatterTableBase_ForEachImpl_5(&self->inner, &temp);
}
}   // namespace f4m_1405c5420

// @f4 0x1405c54b0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BGSCharacterMorph::Transform,BSTDefaultScatterTable<unsigned int,BGSCharacterMorph::Transform> > >::CopyTo<BSTHashMapTraits<unsigned int,BGSCharacterMorph:   bsthashmap.inl:35
namespace f4m_1405c54c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc];
    int mc;
    int m10;
    int m14;
    uint8_t pad18[0x10];
    void* m28;
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28;
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct StackObj40
{
    void* m0;
};

void BSTScatterTableKernel_NoOpFunctor(void*, void*);
void BSTScatterTableBase_ForEachImpl_6(void*, void*);

void BSTHashMapBase_CopyTo_2(Object3* arRhs, Object* apArg1)
{
    StackObj40 tmp;
    if ((void*)arRhs != (void*)apArg1)
    {
        if (apArg1->m28 != 0)
        {
            if (apArg1->mc != 0)
            {
                Object2* cur = (Object2*)apArg1->m28;
                int i = apArg1->mc;
                do
                {
                    --i;
                    if (cur->m28 != 0)
                    {
                        BSTScatterTableKernel_NoOpFunctor(cur, (uint8_t*)cur + 4);
                        cur->m28 = 0;
                    }
                    cur = (Object2*)((uint8_t*)cur + 0x30);
                } while (i != 0);
            }
        }
        else
        {
            apArg1->mc = 0;
        }
        apArg1->m10 = apArg1->mc;
        apArg1->m14 = apArg1->mc;
        tmp.m0 = apArg1;
        BSTScatterTableBase_ForEachImpl_6((uint8_t*)arRhs + 8, &tmp);
    }
}
}   // namespace f4m_1405c54c0

// @f4 0x1405c5550
// Find<BSTEventSink<MenuOpenCloseEvent> *,ArrayEqualFunctor<BSTEventSink<MenuOpenCloseEvent> *,BSTEventSink<MenuOpenCloseEvent> *>,BSTArrayHeapAllocator,BSTEventSink<MenuOpenCloseEvent> *>   bstarrayalg.h:197
namespace f4m_1405c5560 {
struct Object;

struct ObjectArray
{
    Object** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

int32_t Find_f(const ObjectArray* array, Object* const& object, uint32_t first)
{
    const uint32_t count = array->count;
    int32_t found = -1;
    for (uint32_t index = first; index < count && found == -1; ++index)
    {
        if (array->entries[index] == object)
            found = static_cast<int32_t>(index);
    }
    return found;
}
}   // namespace f4m_1405c5560

// @f4 0x1405c55a0
// Find<BSTEventSink<MenuOpenCloseEvent> *,BSTArrayHeapAllocator,BSTEventSink<MenuOpenCloseEvent> *>   bstarrayalg.h:220
namespace f4m_1405c55b0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405c55b0

// @f4 0x1405c55f0
// Find<BGSHeadPart *,ArrayEqualFunctor<BGSHeadPart *,BGSHeadPart *>,BSScrapArrayAllocator,BGSHeadPart *>   bstarrayalg.h:197
namespace f4m_1405c5600 {
int32_t Find_3(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_1405c5600

// @f4 0x1405c5640
// Find<BGSHeadPart *,ArrayEqualFunctor<BGSHeadPart *,BGSHeadPart *>,BSTArrayHeapAllocator,BGSHeadPart *>   bstarrayalg.h:197
namespace f4m_1405c5650 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_4(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405c5650

// @f4 0x1405c5690
// Find<BGSHeadPart *,BSScrapArrayAllocator,BGSHeadPart *>   bstarrayalg.h:220
namespace f4m_1405c56a0 {
struct Entry;

struct EntryList
{
    const void* dispatchTable;
    Entry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

uint32_t Find_5(const EntryList* list, Entry* const& key)
{
    const uint32_t count = list->count;
    uint32_t found = uint32_t(-1);
    uint32_t index = 0;
    if (count)
    {
        size_t offset = 0;
        do
        {
            if (found != uint32_t(-1))
                break;
            Entry* const* entry = reinterpret_cast<Entry* const*>(
                reinterpret_cast<const uint8_t*>(list->entries) + offset);
            if (*entry == key)
                found = index;
            ++index;
            offset += sizeof(Entry*);
        } while (index < count);
    }
    return found;
}
}   // namespace f4m_1405c56a0

// @f4 0x1405c56e0
// Find<BGSHeadPart *,BSScrapArrayAllocator,BGSHeadPart *>   bstarrayalg.h:215
namespace f4m_1405c56f0 {
int32_t Find_6(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_1405c56f0

// @f4 0x1405c5730
// Find<BGSHeadPart *,BSTArrayHeapAllocator,BGSHeadPart *>   bstarrayalg.h:215
namespace f4m_1405c5740 {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    uint32_t Find_7(void* const& value, uint32_t first) const;
};

uint32_t PointerArray::Find_7(void* const& value, uint32_t first) const
{
    uint32_t found = uint32_t(-1);
    for (uint32_t index = first; index < count && found == uint32_t(-1); ++index)
    {
        if (entries[index] == value)
            found = index;
    }
    return found;
}
}   // namespace f4m_1405c5740

// @f4 0x1405c5780
// Find<BGSRelationship *,ArrayEqualFunctor<BGSRelationship *,BGSRelationship *>,BSTArrayHeapAllocator,BGSRelationship *>   bstarrayalg.h:197
namespace f4m_1405c5790 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_8(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405c5790

// @f4 0x1405c57d0
// Find<BGSRelationship *,BSTArrayHeapAllocator,BGSRelationship *>   bstarrayalg.h:220
namespace f4m_1405c57e0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_9(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405c57e0

// @f4 0x1405c5820
// Find<NiAVObject *,ArrayEqualFunctor<NiAVObject *,BSGeometry *>,BSTObjectArenaScrapAlloc,BSGeometry *,6>   bstarrayalg.h:226
namespace f4m_1405c5830 {
// Segmented array: blocks of 6 elements, the next block's address stored right after the last slot.
// src: reasoned layout (block walk, cursors at +0x28/+0x30)
struct Block1405c5830 {
    void* items[6];
    Block1405c5830* next;
};

struct SegmentIterator1405c5830 {
    void** current;
    Block1405c5830* block;

    SegmentIterator1405c5830(void** position, Block1405c5830* owner) : current(position), block(owner) {}
    SegmentIterator1405c5830(const SegmentIterator1405c5830& other) : current(other.current), block(other.block) {}
};

struct SegmentedArray1405c5830 {
    void* unk00;
    Block1405c5830* readBlock;
    void* unk10;
    Block1405c5830* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        Block1405c5830* block = lastBlock;
        if (block && position >= block->items + 6) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator1405c5830 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator1405c5830(Normalize(writeCursor), 0)
                                         : SegmentIterator1405c5830(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element matching *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_1405c5830(SegmentedArray1405c5830* array, const void** value)
{
    int index = 0;
    SegmentIterator1405c5830 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    Block1405c5830* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 6) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_1405c5830

// @f4 0x1405c58f0
// Find<NiAVObject *,ArrayEqualFunctor<NiAVObject *,NiNode *>,BSTObjectArenaScrapAlloc,NiNode *,6>   bstarrayalg.h:226
namespace f4m_1405c5900 {
// Segmented array: blocks of 6 elements, the next block's address stored right after the last slot.
// src: reasoned layout (block walk, cursors at +0x28/+0x30)
struct Block1405c5900 {
    void* items[6];
    Block1405c5900* next;
};

struct SegmentIterator1405c5900 {
    void** current;
    Block1405c5900* block;

    SegmentIterator1405c5900(void** position, Block1405c5900* owner) : current(position), block(owner) {}
    SegmentIterator1405c5900(const SegmentIterator1405c5900& other) : current(other.current), block(other.block) {}
};

struct SegmentedArray1405c5900 {
    void* unk00;
    Block1405c5900* readBlock;
    void* unk10;
    Block1405c5900* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        Block1405c5900* block = lastBlock;
        if (block && position >= block->items + 6) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator1405c5900 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator1405c5900(Normalize(writeCursor), 0)
                                         : SegmentIterator1405c5900(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element matching *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_1405c5900(SegmentedArray1405c5900* array, const void** value)
{
    int index = 0;
    SegmentIterator1405c5900 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    Block1405c5900* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 6) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_1405c5900

// @f4 0x1405c59e0
// Find<TESBoundObject *,ArrayEqualFunctor<TESBoundObject *,TESBoundObject *>,BSTArrayHeapAllocator,TESBoundObject *>   bstarrayalg.h:197
namespace f4m_1405c59f0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_10(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405c59f0

// @f4 0x1405c5b30
// BSTArray<BGSRelationship *,BSTArrayHeapAllocator>::ForEach<FindMinMaxRelationships>   bstarray.h:676
namespace f4m_1405c5b40 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 (class and member names)
class BGSRelationship {
public:
    enum RELATIONSHIP_LEVEL {
        RELATIONSHIP_LEVEL_LOVER = 0
    };

    RELATIONSHIP_LEVEL GetRelationshipLevel() const;
    static int GetRelationshipValue(RELATIONSHIP_LEVEL aeLevel);
};

// src: PC_PDB_2019 (class and field names)
struct FindMinMaxRelationships {
    BSContainer::ForEachResult operator()(BGSRelationship* apRelationship)
    {
        if (apRelationship) {
            const int iValue = BGSRelationship::GetRelationshipValue(apRelationship->GetRelationshipLevel());
            if (iValue > iBest) {
                iBest = iValue;
                pBest = apRelationship;
            }
            if (iValue < iWorst) {
                iWorst = iValue;
                pWorst = apRelationship;
            }
        }
        return BSContainer::Continue;
    }

    const BGSRelationship* pBest;
    int iBest;
    const BGSRelationship* pWorst;
    int iWorst;
};

// src: PC_PDB_2019 0x1405c5b40
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSRelationship*, BSTArrayHeapAllocator>::ForEach(FindMinMaxRelationships&);
}   // namespace f4m_1405c5b40

// @f4 0x1405c5bc0
// BSTArray<BGSRelationship *,BSTArrayHeapAllocator>::ForEach<MakeFriendanEnemyofPlayerfunctor>   bstarray.h:676
namespace f4m_1405c5bd0 {
namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESNPC;

class BGSRelationship
{
public:
    enum RELATIONSHIP_LEVEL { kLevel6 = 6 };
    RELATIONSHIP_LEVEL GetRelationshipLevel() const;
    static BGSRelationship* SetRelationshipLevel(TESNPC* apNPC1, TESNPC* apNPC2, RELATIONSHIP_LEVEL aeLevel);

    char pad[0x28];
    TESNPC* pNPC;   // 0x28
};

class Actor
{
public:
    TESNPC* GetNPC() const;
};

extern Actor* pPlayer;

struct MakeFriendanEnemyofPlayerfunctor
{
    BSContainer::ForEachResult operator()(BGSRelationship* apRelationship)
    {
        if (apRelationship && apRelationship->GetRelationshipLevel() <= 3)
        {
            TESNPC* pNPC = apRelationship->pNPC;
            BGSRelationship::SetRelationshipLevel(pNPC, pPlayer->GetNPC(), (BGSRelationship::RELATIONSHIP_LEVEL)6);
        }
        return BSContainer::kContinue;
    }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : (T*)data; }
    T* end() { return size == 0 ? 0 : (T*)data + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 0x1405c5bd0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSRelationship*, BSTArrayHeapAllocator>::ForEach<MakeFriendanEnemyofPlayerfunctor>(MakeFriendanEnemyofPlayerfunctor& functor)
{
    BGSRelationship** it = begin();
    BGSRelationship** last = end();
    for (; it != last; ++it)
    {
        if (functor(*it) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1405c5bd0

// @f4 0x1405c5c50
// BSTArray<BGSHeadPart *,BSScrapArrayAllocator>::ForEach<TESNPCHelper::MergeHeadPartsFunctor>   bstarray.h:676
namespace f4m_1405c5c60 {
class Item;

class ItemVisitor
{
public:
    uint32_t TESNPCHelper_MergeHeadPartsFunctor_op_call(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->TESNPCHelper_MergeHeadPartsFunctor_op_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1405c5c60

// @f4 0x1405c5cc0
// BSTArray<BGSHeadPart *,BSTArrayHeapAllocator>::ForEach<TESNPCHelper::MergeHeadPartsFunctor>   bstarray.h:700
namespace f4m_1405c5cd0 {
struct Item;
struct Context;

uint32_t TESNPCHelper_MergeHeadPartsFunctor_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_2(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = TESNPCHelper_MergeHeadPartsFunctor_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_1405c5cd0

// @f4 0x1405c5d30
// BSTArray<BGSHeadPart *,BSScrapArrayAllocator>::ForEach<`anonymous namespace'::RemovePartsFromList>   bstarray.h:676
namespace f4m_1405c5d40 {
class Item;

class ItemVisitor
{
public:
    uint32_t RemovePartsFromList_op_call(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach_3(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_3(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->RemovePartsFromList_op_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1405c5d40

// @f4 0x1405c5da0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_0af681fba83d21ca20b9c4177bc906e5> >   bstarray.h:712
namespace f4m_1405c5db0 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool BGSInventoryItem_IsEquipped(Element* element, int flags);
extern int lambda_f273d939_op_call(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (BGSInventoryItem_IsEquipped(element, 0)) {
        return lambda_f273d939_op_call(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int BSTArray_ForEach_4(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1405c5db0

// @f4 0x1405c5e30
// BGSInventoryList::ForEach<<lambda_0af681fba83d21ca20b9c4177bc906e5> >   bgsinventorylist.h:151
namespace f4m_1405c5e40 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1405c5e40 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock1405c5e40* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock1405c5e40* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1405c5e40 {
    explicit ReadLockGuard1405c5e40(ReadWriteLock1405c5e40* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1405c5e40() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock1405c5e40* lock;
};

struct Collection1405c5e40 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1405c5e40 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_4(void* items, void* argument) throw();

// Run BSTArray_ForEach_4 on the items under the read lock.
void Collection1405c5e40::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard1405c5e40 guard(&lock);
    BSTArray_ForEach_4(items, argument);
}
}   // namespace f4m_1405c5e40

// @f4 0x1405c5f40
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_978094a805ea60b8be27b087ccc0b6db> >   bstarray.h:712
namespace f4m_1405c5f50 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_ForEach_5(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1405c5f50

// @f4 0x1405c5fc0
// BSTArray<BGSHeadPart *,BSTArrayHeapAllocator>::ForEach<<lambda_b294399e6d5785bb3dc59f92c6c1edb0> >   bstarray.h:700
namespace f4m_1405c5fd0 {
class Node;

extern "C" void TESNPC_RemoveHeadPart(void* object, Node* element, uint8_t flag);

class NodeArray
{
public:
    uint32_t BSTArray_ForEach_6(NodeArray* target);

    Node** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t NodeArray::BSTArray_ForEach_6(NodeArray* target)
{
    Node** current = count == 0 ? 0 : items;
    Node** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
        TESNPC_RemoveHeadPart(*(void**)target, *current, 1);
    return 1;
}
}   // namespace f4m_1405c5fd0

// @f4 0x1405c6030
// BSTArray<BGSHeadPart *,BSTArrayHeapAllocator>::ForEach<<lambda_fdc2ba580b2a2dd3ed3ec7bd8b4c6bd3> >   bstarray.h:700
namespace f4m_1405c6040 {
struct Form;
struct FormVisitor;

struct FormArray
{
    Form** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    Form** Iterator(uint32_t index) const
    {
        Form** iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }
};

struct FormVisitorRef
{
    FormVisitor* visitor;
};

void TESNPC_AddHeadPart(FormVisitor* visitor, Form* form, bool includeChildren,
                    uint32_t depth, bool includeDisabled);

uint32_t BSTArray_ForEach_7(const FormArray* forms, const FormVisitorRef* visitor)
{
    Form** current = forms->Iterator(0);
    Form** end = forms->Iterator(forms->count);
    for (; current != end; ++current)
        TESNPC_AddHeadPart(visitor->visitor, *current, true, 0, true);

    return 1;
}
}   // namespace f4m_1405c6040

// @f4 0x1405c60a0
// ActorValue::ForEachActorValue<<lambda_52269e97c076955c498720647ab1a299> >   actorvalue.h:330
namespace f4m_1405c60b0 {
class TESForm {}; // Partial base declaration.
class ActorValueInfo;

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        iterator(const iterator& aRhs) : pEntry(aRhs.pEntry) {}
        bool operator!=(const iterator& aRhs) const { return pEntry != aRhs.pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    enum AVType { kType5 = 5, kAllTypes = 10 };
    template <class F> static void ForEachActorValue(const F& arFunctor, AVType aeType);

    // Partial layout: one ActorValueInfo* per named actor value, then unnamed fields up to the array.
    ActorValueInfo* pABSORB_CHANCE;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* pAGGRESSION;
    ActorValueInfo* pAGILITY;
    ActorValueInfo* pAIM_STABILITY;
    ActorValueInfo* pALCHEMY;
    ActorValueInfo* pANIMATION_MULT;
    ActorValueInfo* pARMOR_PERKS;
    ActorValueInfo* pASSISTANCE;
    ActorValueInfo* pATTACK_DAMAGE_MULT;
    ActorValueInfo* pBLINDNESS;
    ActorValueInfo* pBLOCK;
    ActorValueInfo* pBLOODY_MESS;
    ActorValueInfo* pBOW_SPEED_BONUS;
    ActorValueInfo* pBOW_STAGGER_BONUS;
    ActorValueInfo* pBRAIN_CONDITION;
    ActorValueInfo* pCARRY_WEIGHT;
    ActorValueInfo* pCHARISMA;
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
    ActorValueInfo* pCONFIDENCE;
    ActorValueInfo* pCRITICAL_CHANCE;
    ActorValueInfo* pDAMAGE_RESISTANCE;
    ActorValueInfo* pDEAFNESS;
    ActorValueInfo* pENCHANTING;
    ActorValueInfo* pENDURANCE;
    ActorValueInfo* pENDURANCE_CONDITION;
    ActorValueInfo* pEXPERIENCE;
    ActorValueInfo* pHEALTH;
    ActorValueInfo* pHEAL_RATE_MULT;
    ActorValueInfo* pIDLE_CHATTER_TIME_MIN;
    ActorValueInfo* pIDLE_CHATTER_TIME_MAX;
    ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
    ActorValueInfo* pINTELLIGENCE;
    ActorValueInfo* pINVISIBILITY;
    ActorValueInfo* pKARMA;
    ActorValueInfo* pLEFT_ATTACK_CONDITION;
    ActorValueInfo* pLEFT_ITEM_CHARGE;
    ActorValueInfo* pLEFT_MOBILITY_CONDITION;
    ActorValueInfo* pLEFT_WEAPON_SPEED_MULT;
    ActorValueInfo* pLOCKPICKING;
    ActorValueInfo* pLUCK;
    ActorValueInfo* pMASS;
    ActorValueInfo* pMELEE_DAMAGE;
    ActorValueInfo* pMORALITY;
    ActorValueInfo* pMOVEMENT_NOISE_MULT;
    ActorValueInfo* pNIGHT_EYE_BONUS;
    ActorValueInfo* pPERCEPTION;
    ActorValueInfo* pPERCEPTION_CONDITION;
    ActorValueInfo* pPICKPOCKET;
    ActorValueInfo* pPOISON_RESISTANCE;
    ActorValueInfo* pPOWER_ARMOR_BATTERY;
    ActorValueInfo* pPOWER_ARMOR_HEAD_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_TORSO_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_LEG_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_LEG_CONDITION;
    ActorValueInfo* pRAD_HEALTH_MAX;
    ActorValueInfo* pRADS;
    ActorValueInfo* pFATIGUE_AP_MAX;
    ActorValueInfo* pFATIGUE;
    ActorValueInfo* pREFLECT_DAMAGE;
    ActorValueInfo* pRESTORE_CONDITION_RATE;
    ActorValueInfo* pRIGHT_ATTACK_CONDITION;
    ActorValueInfo* pRIGHT_ITEM_CHARGE;
    ActorValueInfo* pRIGHT_MOBILITY_CONDITION;
    ActorValueInfo* pROTATION_SPEED_CONDITION;
    ActorValueInfo* pSHIELD_PERKS;
    ActorValueInfo* pSHOUT_RECOVERY_MULT;
    ActorValueInfo* pSNEAK;
    ActorValueInfo* pSPEECHCRAFT;
    ActorValueInfo* pSPEED_MULT;
    ActorValueInfo* pSTAMINA;
    ActorValueInfo* pSTRENGTH;
    ActorValueInfo* pSUSPICIOUS;
    ActorValueInfo* pTELEKINESIS;
    ActorValueInfo* pUNARMED_DAMAGE;
    ActorValueInfo* pVANS_PERK;
    ActorValueInfo* pWARD_POWER;
    ActorValueInfo* pWAITING_FOR_PLAYER;
    ActorValueInfo* pWATER_BREATHING;
    ActorValueInfo* pWATER_WALKING;
    ActorValueInfo* pWEAPON_SPEED_MULT;
    ActorValueInfo* pWEAP_RELOAD_SPEED_MULT;
    ActorValueInfo* pRESTORE_HEALTH_RATE;
    ActorValueInfo* pRESTORE_AP_RATE;
    ActorValueInfo* pAP_RATE_MULT;
    ActorValueInfo* pRESTORE_RADS_RATE;
    ActorValueInfo* pRADS_RATE_MULT;
    ActorValueInfo* pRESTORE_FATIGUE_RATE;
    ActorValueInfo* pFATIGUE_RATE_MULT;
    ActorValueInfo* pCONDITION_RATE_MULT;
    ActorValueInfo* pFIRE_RESISTANCE;
    ActorValueInfo* pELECTRICAL_RESISTANCE;
    ActorValueInfo* pFROST_RESISTANCE;
    ActorValueInfo* pMAGIC_RESISTANCE;
    ActorValueInfo* pRAD_INGESTION_RESISTANCE;
    ActorValueInfo* pRAD_EXPOSURE_RESISTANCE;
    ActorValueInfo* pENERGY;
    ActorValueInfo* pENERGY_RESISTANCE;
    ActorValueInfo* pPARALYSIS;
    ActorValueInfo* pATTACK_CONDITION_ALT1;
    ActorValueInfo* pATTACK_CONDITION_ALT2;
    ActorValueInfo* pATTACK_CONDITION_ALT3;
    ActorValueInfo* pPOWER_GENERATED;
    ActorValueInfo* pPOWER_RADIATION;
    ActorValueInfo* pPOWER_REQUIRED;
    ActorValueInfo* pRESOURCE_FOOD;
    ActorValueInfo* pRESOURCE_WATER;
    ActorValueInfo* pRESOURCE_SAFETY;
    ActorValueInfo* pRESOURCE_BED;
    ActorValueInfo* pRESOURCE_HAPPINESS;
    ActorValueInfo* pRESOURCE_ARTILLERY;
    ActorValueInfo* pWORKSHOP_ITEM_OVERLAP;
    ActorValueInfo* pWORKSHOP_ITEM_CLAMP_DIRECTION;
    ActorValueInfo* pWORKSHOP_ITEM_Z_OFFSET;
    ActorValueInfo* pWORKSHOP_PLAYER_OWNED;
    ActorValueInfo* pWORKSHOP_ACTOR_WOUNDED;
    ActorValueInfo* pWORKSHOP_STACKABLE_ITEM;
    ActorValueInfo* pWORKSHOP_SNAP_POINT_RADIUS;
    uint64_t uiUnknown3C0; // meaning unknown
    uint64_t uiUnknown3C8; // meaning unknown
    uint64_t uiUnknown3D0; // meaning unknown
    uint64_t uiUnknown3D8; // meaning unknown
    uint64_t uiUnknown3E0; // meaning unknown
    uint64_t uiUnknown3E8; // meaning unknown
    uint64_t uiUnknown3F0; // meaning unknown
    uint64_t uiUnknown3F8; // meaning unknown
    uint64_t uiUnknown400; // meaning unknown
    uint64_t uiUnknown408; // meaning unknown
    uint64_t uiUnknown410; // meaning unknown
    uint64_t uiUnknown418; // meaning unknown
    uint64_t uiUnknown420; // meaning unknown
    uint64_t uiUnknown428; // meaning unknown
    uint64_t uiUnknown430; // meaning unknown
    BSTArray<ActorValueInfo*> type5Values; // name guessed
};

class ActorValueInfo : public TESForm
{
public:
    bool HasFlag(unsigned int bit) const { return ((uFlags >> bit) & 1) != 0; } // name guessed
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint64_t uiUnknown30; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    uint64_t uiUnknown50; // meaning unknown
    uint64_t uiUnknown58; // meaning unknown
    uint64_t uiUnknown60; // meaning unknown
    uint64_t uiUnknown68; // meaning unknown
    uint64_t uiUnknown70; // meaning unknown
    uint64_t uiUnknown78; // meaning unknown
    uint64_t uiUnknown80; // meaning unknown
    uint64_t uiUnknown88; // meaning unknown
    uint64_t uiUnknown90; // meaning unknown
    uint64_t uiUnknown98; // meaning unknown
    uint64_t uiUnknownA0; // meaning unknown
    uint64_t uiUnknownA8; // meaning unknown
    uint64_t uiUnknownB0; // meaning unknown
    uint64_t uiUnknownB8; // meaning unknown
    uint64_t uiUnknownC0; // meaning unknown
    uint64_t uiUnknownC8; // meaning unknown
    uint64_t uiUnknownD0; // meaning unknown
    uint64_t uiUnknownD8; // meaning unknown
    uint64_t uiUnknownE0; // meaning unknown
    uint64_t uiUnknownE8; // meaning unknown
    uint64_t uiUnknownF0; // meaning unknown
    uint64_t uiUnknownF8; // meaning unknown
    uint64_t uiUnknown100; // meaning unknown
    uint64_t uiUnknown108; // meaning unknown
    uint64_t uiUnknown110; // meaning unknown
    uint64_t uiUnknown118; // meaning unknown
    uint64_t uiUnknown120; // meaning unknown
    uint64_t uiUnknown128; // meaning unknown
    uint64_t uiUnknown130; // meaning unknown
    uint64_t uiUnknown138; // meaning unknown
    uint64_t uiUnknown140; // meaning unknown
    uint64_t uiUnknown148; // meaning unknown
    uint64_t uiUnknown150; // meaning unknown
    uint64_t uiUnknown158; // meaning unknown
    uint64_t uiUnknown160; // meaning unknown
    uint32_t uiUnknown168; // meaning unknown
    uint32_t uFlags;
    ActorValue::AVType eAVType;
};

class TESDataHandler
{
public:
    // Partial layout: one array per form type, starting at +0x68 in the full class.
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint64_t uiUnknown30; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    uint64_t uiUnknown50; // meaning unknown
    uint64_t uiUnknown58; // meaning unknown
    uint64_t uiUnknown60; // meaning unknown
    BSTArray<TESForm*> formArrays[159];
};

extern TESDataHandler* DAT_1458cf080; // pinstanceS

class BGSPropertySheet
{
public:
    void SetPropertyValue(const ActorValueInfo&, float);
};

// Partial layout: the property sheet sub-object is at +0x1A0 in the full class.
class TESNPC
{
public:
    uint64_t uiUnknown000; // meaning unknown
    uint64_t uiUnknown008; // meaning unknown
    uint64_t uiUnknown010; // meaning unknown
    uint64_t uiUnknown018; // meaning unknown
    uint64_t uiUnknown020; // meaning unknown
    uint64_t uiUnknown028; // meaning unknown
    uint64_t uiUnknown030; // meaning unknown
    uint64_t uiUnknown038; // meaning unknown
    uint64_t uiUnknown040; // meaning unknown
    uint64_t uiUnknown048; // meaning unknown
    uint64_t uiUnknown050; // meaning unknown
    uint64_t uiUnknown058; // meaning unknown
    uint64_t uiUnknown060; // meaning unknown
    uint64_t uiUnknown068; // meaning unknown
    uint64_t uiUnknown070; // meaning unknown
    uint64_t uiUnknown078; // meaning unknown
    uint64_t uiUnknown080; // meaning unknown
    uint64_t uiUnknown088; // meaning unknown
    uint64_t uiUnknown090; // meaning unknown
    uint64_t uiUnknown098; // meaning unknown
    uint64_t uiUnknown0A0; // meaning unknown
    uint64_t uiUnknown0A8; // meaning unknown
    uint64_t uiUnknown0B0; // meaning unknown
    uint64_t uiUnknown0B8; // meaning unknown
    uint64_t uiUnknown0C0; // meaning unknown
    uint64_t uiUnknown0C8; // meaning unknown
    uint64_t uiUnknown0D0; // meaning unknown
    uint64_t uiUnknown0D8; // meaning unknown
    uint64_t uiUnknown0E0; // meaning unknown
    uint64_t uiUnknown0E8; // meaning unknown
    uint64_t uiUnknown0F0; // meaning unknown
    uint64_t uiUnknown0F8; // meaning unknown
    uint64_t uiUnknown100; // meaning unknown
    uint64_t uiUnknown108; // meaning unknown
    uint64_t uiUnknown110; // meaning unknown
    uint64_t uiUnknown118; // meaning unknown
    uint64_t uiUnknown120; // meaning unknown
    uint64_t uiUnknown128; // meaning unknown
    uint64_t uiUnknown130; // meaning unknown
    uint64_t uiUnknown138; // meaning unknown
    uint64_t uiUnknown140; // meaning unknown
    uint64_t uiUnknown148; // meaning unknown
    uint64_t uiUnknown150; // meaning unknown
    uint64_t uiUnknown158; // meaning unknown
    uint64_t uiUnknown160; // meaning unknown
    uint64_t uiUnknown168; // meaning unknown
    uint64_t uiUnknown170; // meaning unknown
    uint64_t uiUnknown178; // meaning unknown
    uint64_t uiUnknown180; // meaning unknown
    uint64_t uiUnknown188; // meaning unknown
    uint64_t uiUnknown190; // meaning unknown
    uint64_t uiUnknown198; // meaning unknown
    BGSPropertySheet kPropertySheet;
};

// The lambda in TESNPC.cpp that clears one property; it captures the TESNPC (this).
class lambda_52269e97c076955c498720647ab1a299
{
public:
    void operator()(const ActorValueInfo& arInfo) const
    {
        pThis->kPropertySheet.SetPropertyValue(arInfo, 0.0f);
    }

    TESNPC* pThis;
};

// src: PC_PDB_2019 0x1405c60b0
template <>
void ActorValue::ForEachActorValue<lambda_52269e97c076955c498720647ab1a299>(const lambda_52269e97c076955c498720647ab1a299& arFunctor, AVType aeType)
{
    if (aeType == kType5)
    {
        auto& values = QInstance().type5Values;
        for (auto it = values.begin(), end = values.end(); it != end; ++it)
        {
            if (*it)
                arFunctor(**it);
        }
    }
    else
    {
        const unsigned int actorValueInfoFormType = 98;
        auto& forms = DAT_1458cf080->formArrays[actorValueInfoFormType];
        for (auto it = forms.begin(), end = forms.end(); it != end; ++it)
        {
            ActorValueInfo* info = static_cast<ActorValueInfo*>(*it);
            if (info && (aeType == kAllTypes || info->eAVType == aeType) &&
                !info->HasFlag(1))
                arFunctor(*info);
        }
    }
}
}   // namespace f4m_1405c60b0

// @f4 0x1405c61a0
// ActorValue::ForEachActorValue<<lambda_6cba09bc86df42690efc53febe05f70e> >   actorvalue.h:330
namespace f4m_1405c61b0 {
template <class T>
struct Array {
    struct It {
        __forceinline It() : position(0) {}
        __forceinline bool operator!=(const It& other) const {
            return position != other.position;
        }
        __forceinline It& operator++() {
            ++position;
            return *this;
        }
        __forceinline T& operator*() const {
            return *position;
        }
        T* position;
    };
    __forceinline It begin() const {
        It it;
        if (size) {
            it.position = data;
        }
        return it;
    }
    __forceinline It end() const {
        It it;
        if (size) {
            it.position = data + size;
        }
        return it;
    }
    T* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

struct Item;

struct Settings {
    uint8_t unk000[0x438];
    Array<Item*> items;
};
Settings* BSTSingletonImplicit_QInstance_2();

struct Graph {
    uint8_t unk000[0x1a0];
    uint8_t values[8];
};
void BGSPropertySheet_SetPropertyValue(void* values, Item* item, float weight);

struct ByteBuffer {
    uint8_t unk00[0x12];
    uint8_t bytes[1];
};

struct Loader;
struct LoadCallback {
    int32_t* type;
    Loader* loader;
};
struct Queue;
extern Queue* DAT_1458cf080;
void TESDataHandler_ForEachFormOfType_2(Queue* queue, int32_t id, LoadCallback* callback);

struct Loader {
    void ActorValue_ForEachActorValue(int32_t type);

    Graph* graph;
    ByteBuffer* buffer;
    uint32_t* cursor;
};

// Reads one weight per item, or defers to the queue.
void Loader::ActorValue_ForEachActorValue(int32_t type) {
    if (type == 5) {
        Settings* settings = BSTSingletonImplicit_QInstance_2();
        for (Array<Item*>::It it = settings->items.begin(), last = settings->items.end(); it != last; ++it) {
            Item* item = *it;
            if (item) {
                float weight = buffer->bytes[(*cursor)++];
                BGSPropertySheet_SetPropertyValue(graph->values, item, weight);
            }
        }
    } else {
        LoadCallback callback = { &type, this };
        TESDataHandler_ForEachFormOfType_2(DAT_1458cf080, 0x62, &callback);
    }
}
}   // namespace f4m_1405c61b0

// @f4 0x1405c6260
// BGSObjectInstanceExtra::ForEachAttachmentAndIndex<<lambda_14c9fea10ba85ed10fe62add9fadd934> >   bgsobjectinstanceextra.h:175
namespace f4m_1405c6270 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData(object, &holderPtr);
}
}   // namespace f4m_1405c6270

// @f4 0x1405c6290
// BGSObjectInstanceExtra::ForEachAttachmentIndexAndRank<<lambda_3fd26022e3de0d59daefde10e342e3f3> >   bgsobjectinstanceextra.h:188
namespace f4m_1405c62a0 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_2(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_2(object, &holderPtr);
}
}   // namespace f4m_1405c62a0

// @f4 0x1405c62c0
// BGSEquipSlot::ForEachBaseSlot<<lambda_fb4f32e8d4ffcc9d83018183e67480d6>,<lambda_af8432db93b77db15b12c161b22b9cb3> >   bgsequipslot.h:126
namespace f4m_1405c62d0 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_1405c62d0

// @f4 0x1405c6440
// NiNode::ForEachChild<<lambda_20415c28efd257cda1f07110c9b9b5d8> >   ninode.inl:64
namespace f4m_1405c6450 {
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

class NiAVObject;
class NiNode;
class BSGeometry;
class BSGeometrySegmentData;
class BGSBodyPartData;

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiObject : public NiRefObject
{
public:
    virtual const void* GetRTTI() const;
    virtual const NiNode* IsNode() const;
    virtual NiNode* IsNode();
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

class NiObjectNET : public NiObject
{
public:
    const BSFixedString& GetName() const { return m_kName; }
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;

    BSFixedString m_kName;
    void* m_spControllers;
    void* m_pExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* GetParent() const { return m_pkParent; }

    NiNode* m_pkParent;
};

class NiNode : public NiAVObject
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachChild(const T& aFunctor) const
    {
        for (unsigned int i = 0; i < m_kChildren.GetSize(); ++i)
        {
            NiAVObject* pChild = m_kChildren.GetAt(i);
            if (pChild && aFunctor(pChild) == BSContainer::FER_STOP)
                return BSContainer::FER_STOP;
        }
        return BSContainer::FER_CONTINUE;
    }

    unsigned char m_aucAVObjectData[0x120 - 0x30];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class BSGeometrySegmentData
{
public:
    unsigned int GetNumPrimitives(unsigned int uiStart, unsigned int uiCount) const;
    void SetSegToZeroMap(unsigned int uiSegment) { uiSegToZeroMap = uiSegment; }

    unsigned char m_aucData[0x38];
    unsigned int uiSegToZeroMap;
};

class BSGeometry : public NiAVObject
{
public:
    virtual void VirtualSlot09();
    virtual void VirtualSlot0A();
    virtual void VirtualSlot0B();
    virtual void VirtualSlot0C();
    virtual void VirtualSlot0D();
    virtual void VirtualSlot0E();
    virtual void VirtualSlot0F();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot1A();
    virtual void VirtualSlot1B();
    virtual void VirtualSlot1C();
    virtual void VirtualSlot1D();
    virtual void VirtualSlot1E();
    virtual void VirtualSlot1F();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot2A();
    virtual void VirtualSlot2B();
    virtual void VirtualSlot2C();
    virtual void VirtualSlot2D();
    virtual void VirtualSlot2E();
    virtual void VirtualSlot2F();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot3A();
    virtual BSGeometrySegmentData* GetSegmentData() const;
};

class BGSBodyPart
{
public:
    BSFixedString NodeName;
    unsigned char m_aucData[0x120 - 8];
    unsigned char cGeometrySegmentIndex;
};

class BGSBodyPartData
{
public:
    template <class T>
    void ForEachPart(T& aFunctor) const
    {
        bool bContinue = true;
        for (unsigned int i = 0; i < 26 && bContinue; ++i)
        {
            if (pPartArray[i])
                bContinue = aFunctor(pPartArray[i]);
        }
    }

    unsigned char m_aucFormData[0x58];
    BGSBodyPart* pPartArray[26];
};

class TESRace
{
public:
    BGSBodyPartData* GetBodyPartData() const;
};

class BoneExtraData : public NiExtraData
{
public:
    void* m_pOwner;
    NiAVObject* m_pBone;
};

extern BSFixedString BSConnectPoint_ChildOrigin_TagS;

struct FindSegmentForBone
{
    TESRace*& rpRace;
    int& riSegment;

    bool operator()(const NiAVObject* apObject) const
    {
        int& iSegment = riSegment;
        bool bNotFound = true;
        const BSFixedString& kBoneName = apObject->GetName();
        rpRace->GetBodyPartData()->ForEachPart([&](BGSBodyPart* apPart) -> bool
        {
            bNotFound = apPart->NodeName.pData != kBoneName.pData;
            if (!bNotFound)
                iSegment = apPart->cGeometrySegmentIndex;
            return bNotFound;
        });
        return bNotFound;
    }
};

// CheckUpSceneGraph: walks up from apObject while the functor asks to keep going
const NiAVObject* CheckUpSceneGraph_f(const NiAVObject* apObject, const FindSegmentForBone& TFunc)
{
    if (!apObject)
        return 0;
    if (TFunc(apObject))
        return CheckUpSceneGraph_f(apObject->GetParent(), TFunc);
    return apObject;
}

struct SetSegmentFromBodyPart
{
    TESRace*& rpRace;

    BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        BSGeometry* pGeometry = apChild->IsGeometry();
        if (pGeometry)
        {
            BSGeometrySegmentData* pSegmentData = pGeometry->GetSegmentData();
            if (pSegmentData && pSegmentData->GetNumPrimitives(0, 0xff))
            {
                BoneExtraData* pExtraData = (BoneExtraData*)pGeometry->GetExtraData(BSConnectPoint_ChildOrigin_TagS);
                if (pExtraData)
                {
                    int iSegment = -1;
                    FindSegmentForBone kFindSegment = { rpRace, iSegment };
                    CheckUpSceneGraph_f(pExtraData->m_pBone, kFindSegment);
                    if (iSegment >= 0)
                        pSegmentData->SetSegToZeroMap(iSegment > 0 ? iSegment : 0);
                }
            }
        }
        return BSContainer::FER_CONTINUE;
    }
};

// NiNode::ForEachChild over the TESNPC body-part segment lambda
BSContainer::ForEachResult NiNode_ForEachChild(const NiNode* apNode, const SetSegmentFromBodyPart& aFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    for (unsigned int i = 0; eResult == BSContainer::FER_CONTINUE && i < apNode->m_kChildren.GetSize(); ++i)
    {
        NiAVObject* pChild = apNode->m_kChildren.GetAt(i);
        if (pChild)
            eResult = aFunctor(pChild);
    }
    return eResult;
}
}   // namespace f4m_1405c6450

// @f4 0x1405c65a0
// NiNode::ForEachChild<<lambda_3566300ad7e65a34460ec788c255b07d> >   ninode.inl:64
namespace f4m_1405c65b0 {
struct Item_1405c65b0
{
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
    virtual Item_1405c65b0* unk50();
    uint64_t unk08Data;              
    void* key;                       
    uint8_t unk018[0x14C];           
    uint16_t typeId;                 
};

struct Container_1405c65b0
{
    uint8_t unk000[0x128];           
    Item_1405c65b0** entries;        
    uint8_t unk130[0x2];             
    uint16_t count;                  
};

struct Target_1405c65b0
{
    uint8_t unk000[0x10];            
    void* key;                       
    uint8_t unk018[0x14C];           
    uint16_t typeId;                 
};

struct Wrapper_1405c65b0
{
    Target_1405c65b0* target;        
};

struct Context_1405c65b0
{
    Wrapper_1405c65b0* wrapper;      
    Item_1405c65b0** out;            
};

uint32_t NiNode_ForEachChild_3(Container_1405c65b0* container, Context_1405c65b0* context)
{
    uint32_t index = 0;
    uint32_t result = 1;
    do
    {
        if (index >= container->count)
            break;
        Item_1405c65b0* item = container->entries[index];
        if (item != 0)
        {
            if (item->key == context->wrapper->target->key)
            {
                Item_1405c65b0* match = item->unk50();
                if (match != 0)
                {
                    if (match->typeId == context->wrapper->target->typeId)
                        *context->out = match;
                }
            }
            result = (*context->out == 0);
        }
        ++index;
    } while (result == 1);
    return result;
}
}   // namespace f4m_1405c65b0

// @f4 0x1405c67d0
// TESObjectREFR::ForEachEquippedItem<<lambda_f273d9393c62cfeb8aec4c4c05211a96> >   tesobjectrefr.h:1068
namespace f4m_1405c67e0 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock1405c67e0 {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock1405c67e0* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock1405c67e0* lock) throw();

struct ReadLockGuard1405c67e0 {
    EntryLock1405c67e0* lock;
    ReadLockGuard1405c67e0(EntryLock1405c67e0* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1405c67e0()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry1405c67e0 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList1405c67e0 {
    uint8_t unk00[0x58];
    Entry1405c67e0* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock1405c67e0 lock;

    inline Entry1405c67e0* Begin() { return !count ? 0 : entries; }
    inline Entry1405c67e0* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner1405c67e0 {
    uint8_t unk00[0xf8];
    EntryList1405c67e0* list;
};

struct EntryVisitor1405c67e0;

bool BGSInventoryItem_IsEquipped(Entry1405c67e0* entry, void* filter) throw();
uint32_t lambda_f273d939_op_call(EntryVisitor1405c67e0* visitor, Entry1405c67e0* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_1405c67e0(EntryOwner1405c67e0* owner, EntryVisitor1405c67e0* visitor)
{
    EntryList1405c67e0* list = owner->list;
    if (!list)
        return;
    ReadLockGuard1405c67e0 guard(&list->lock);
    struct { Entry1405c67e0* p; } it;
    it.p = list->Begin();
    Entry1405c67e0* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped(it.p, 0)) {
            if (lambda_f273d939_op_call(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_1405c67e0

// @f4 0x1405c6890
// BGSHeadPart::ForEachExtraHeadPart<<lambda_b294399e6d5785bb3dc59f92c6c1edb0> >   bgsheadpart.h:140
namespace f4m_1405c68a0 {
class BGSHeadPart;

class TESNPC
{
public:
    void RemoveHeadPart(BGSHeadPart* part, bool remove);
};

class HeadPartList
{
public:
    uint8_t unknown000[0x78];
    BGSHeadPart** parts;
    uint8_t unknown080[0x8];
    uint32_t count;
};

void BGSHeadPart_ForEachExtraHeadPart(HeadPartList* object, TESNPC* const& character)
{
    BGSHeadPart** current = object->count == 0 ? 0 : object->parts;
    BGSHeadPart** end = object->count == 0 ? 0 : object->parts + object->count;
    for (; current != end; ++current)
        character->RemoveHeadPart(*current, true);
}
}   // namespace f4m_1405c68a0

// @f4 0x1405c6900
// BGSHeadPart::ForEachExtraHeadPart<<lambda_fdc2ba580b2a2dd3ed3ec7bd8b4c6bd3> >   bgsheadpart.h:140
namespace f4m_1405c6910 {
struct TESForm;

struct FormProcessor {
    void TESNPC_AddHeadPart(TESForm* form, bool a, uint32_t b, bool c);
};

struct FormIterator {
    __forceinline FormIterator() : position(0) {}
    __forceinline bool operator!=(const FormIterator& other) const {
        return position != other.position;
    }
    __forceinline FormIterator& operator++() {
        ++position;
        return *this;
    }
    __forceinline TESForm*& operator*() const {
        return *position;
    }

    TESForm** position;
};

struct FormList {
    __forceinline FormIterator begin() {
        FormIterator it;
        if (count) {
            it.position = forms;
        }
        return it;
    }
    __forceinline FormIterator end() {
        FormIterator it;
        if (count) {
            it.position = forms + count;
        }
        return it;
    }

    void BGSHeadPart_ForEachExtraHeadPart_2(FormProcessor** processor);

    uint8_t unk00[0x78];
    TESForm** forms;
    uint64_t capacity;
    uint32_t count;
};

// Processes every form in the list.
void FormList::BGSHeadPart_ForEachExtraHeadPart_2(FormProcessor** processor) {
    for (TESForm* form : *this) {
        (*processor)->TESNPC_AddHeadPart(form, true, 0, true);
    }
}
}   // namespace f4m_1405c6910

// @f4 0x1405c6970
// TESDataHandler::ForEachFormOfType<`anonymous namespace'::AddNpcsToListFunctor>   tesdatahandler.h:384
namespace f4m_1405c6980 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int AddNpcsToListFunctor_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_3(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && AddNpcsToListFunctor_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_1405c6980

// @f4 0x1405c69e0
// TESDataHandler::ForEachFormOfType<<lambda_2b5e59b9dfda8b6259692be148a6044b> >   tesdatahandler.h:413
namespace f4m_1405c69f0 {
struct UpdateState;

struct SceneEntry
{
    unsigned char sceneState[0x16c];
    uint32_t flags;
    int32_t category;

    bool IsExcluded() const { return (flags >> 1) & 1; }
};

struct SceneObject
{
    unsigned char objectState[0x1a0];

    UpdateState* GetUpdateState()
    {
        return reinterpret_cast<UpdateState*>(this + 1);
    }
};

struct CategoryFilter
{
    int32_t category;
};

struct ApplyUpdate
{
    const CategoryFilter* filter;
    SceneObject* const* object;

    void Visit(SceneEntry* entry) const;
};
void BGSPropertySheet_SetPropertyValue(UpdateState* state, SceneEntry* entry, float weight);

inline void ApplyUpdate::Visit(SceneEntry* entry) const
{
    const int32_t anyCategory = 10;
    if (entry && (filter->category == anyCategory || entry->category == filter->category)
        && !entry->IsExcluded())
        BGSPropertySheet_SetPropertyValue((*object)->GetUpdateState(), entry, 0.0f);
}

struct SceneEntryArray
{
    SceneEntry** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    SceneEntry** IteratorAt(uint32_t index) const
    {
        SceneEntry** result = 0;
        if (count)
            result = entries + index;
        return result;
    }
};

struct SceneEntryGroups
{
    unsigned char groupState[0x68];
    SceneEntryArray groups[1];

    void TESDataHandler_ForEachFormOfType_4(int32_t group, const ApplyUpdate& update);
};

void SceneEntryGroups::TESDataHandler_ForEachFormOfType_4(int32_t group, const ApplyUpdate& update)
{
    const SceneEntryArray& entries = groups[group];
    SceneEntry** current = entries.IteratorAt(0);
    SceneEntry** end = entries.IteratorAt(entries.count);
    while (current != end)
    {
        update.Visit(*current);
        ++current;
    }
}
}   // namespace f4m_1405c69f0

// @f4 0x1405c6a80
// TESDataHandler::ForEachFormOfType<<lambda_3e80dd2d25b60428c2f064787a99b7ba> >   tesdatahandler.h:413
namespace f4m_1405c6a90 {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct iterator {
        T* ptr;

        iterator(T* p) : ptr(p) {}
        T& operator*() const { return *ptr; }
        iterator& operator++() {
            ++ptr;
            return *this;
        }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };

    iterator begin() { return iterator(size == 0 ? nullptr : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? nullptr : static_cast<T*>(data) + size); }
};

struct TESForm {
    uint64_t vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
    uint8_t pad1B[5];
};

struct TESActorBaseData {
    virtual void vfunc00();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void CopyFromTemplateForms(bool a_arg);
};

struct TESNPC : TESForm {
    uint64_t unk20[9];
    TESActorBaseData actorBaseData;
};

TESForm* TESActorBaseData_GetTemplateForm(TESActorBaseData* actorBaseData, int32_t templateFlag);
void TESActorBaseData_SetCopiedTemplate(TESActorBaseData* actorBaseData, bool flag);

class TESDataHandler {
public:
    uint64_t unk00[13];
    BSTArray<TESForm*> formArrays[159];

    // src: reasoned
    void ResetNPCTemplateForms(int32_t formType, TESForm** target);
};

// src: reasoned
void TESDataHandler::ResetNPCTemplateForms(int32_t formType, TESForm** target) {
    for (TESForm* form : formArrays[formType]) {
        if (form) {
            TESNPC* npc = (form->formType == 0x2d) ? static_cast<TESNPC*>(form) : nullptr;
            for (uint32_t i = 0; i < 13; ++i) {
                if (TESActorBaseData_GetTemplateForm(&npc->actorBaseData, i) == *target) {
                    TESActorBaseData_SetCopiedTemplate(&npc->actorBaseData, false);
                    npc->actorBaseData.CopyFromTemplateForms(false);
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_1405c6a90

// @f4 0x1405c6b50
// TESDataHandler::ForEachFormOfType<<lambda_42c641d777ae479d9c8e004964f58649> >   tesdatahandler.h:413
namespace f4m_1405c6b60 {
struct Item {
    uint8_t pad[0x16c];
    uint32_t flags;
    int32_t type;
};

struct InnerCtx {
    uint8_t* target;
    uint8_t* table;
    uint32_t* index;
};

struct Context {
    int32_t* filter;
    InnerCtx* inner;
};

class ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Item** begin() const { return empty() ? 0 : static_cast<Item**>(data); }
    Item** end() const { return empty() ? 0 : static_cast<Item**>(data) + size; }
};

class Holder {
public:
    void Run(int idx, Context* ctx);

    uint8_t pad[0x68];
    ItemArray arrays[1];
};

void BGSPropertySheet_SetPropertyValue(void* a, Item* b, float c);

void Holder::Run(int idx, Context* ctx)
{
    for (Item* item : arrays[idx]) {
        if (item) {
            int32_t f = *ctx->filter;
            if (f == 10 || item->type == f) {
                bool bit = (item->flags >> 1) & 1;
                if (!bit) {
                    InnerCtx* inner = ctx->inner;
                    float val = (inner->table + 0x12)[(*inner->index)++];
                    BGSPropertySheet_SetPropertyValue(inner->target + 0x1a0, item, val);
                }
            }
        }
    }
}
}   // namespace f4m_1405c6b60

// @f4 0x1405c6c10
// TESNPC::ForEachHeadPart<TESNPCHelper::MergeHeadPartsFunctor>   tesnpc.h:507
namespace f4m_1405c6c20 {
struct Container {
    uint8_t pad0[0x2d0];
    void** items;
    uint8_t pad2d8[0x10];
    uint8_t smallCount;
};

bool TESNPC_QUsingAlternateHeadPartList(Container* c);
void** TESNPC_GetAlternateHeadPartList(Container* c);
uint32_t TESNPC_GetAlternateHeadPartListSize(Container* c);
uint32_t TESNPCHelper_MergeHeadPartsFunctor_op_call(void* target, void* item);

void TESNPC_ForEachHeadPart(Container* c, void* target)
{
    void** items = c->items;
    uint32_t count = c->smallCount;
    if (TESNPC_QUsingAlternateHeadPartList(c))
    {
        items = TESNPC_GetAlternateHeadPartList(c);
        count = TESNPC_GetAlternateHeadPartListSize(c);
    }
    uint32_t ok = 1;
    uint32_t i = 0;
    while (count != 0 && ok == 1)
    {
        ok = TESNPCHelper_MergeHeadPartsFunctor_op_call(target, *items);
        ++i;
        ++items;
        if (!(i < count))
            break;
    }
}
}   // namespace f4m_1405c6c20

// @f4 0x1405c6cb0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1505
namespace f4m_1405c6cc0 {
extern "C" {
    void BSCRC32_GenerateCRC_2(void* outHash, uint32_t key, int seed);
    bool BSTScatterTableKernel_SetAt_2(void* tbl, void* entries, uint32_t hash, const uint32_t* keyPtr, const uint32_t* valPtr, void* outCreated);
    void BSTScatterTableBase_Rehash_2(void* tbl);
}

struct Entry_1405c6cc0 {
    uint32_t key;
    uint32_t val;
    Entry_1405c6cc0* next;
};

struct Table_1405c6cc0 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_1405c6cc0* entries;

    void InsertOrGrow(const uint32_t& k, const uint32_t& v)
    {
        uint32_t h;
        bool created;
        BSCRC32_GenerateCRC_2(&h, k, 0);
        uint32_t hh = h;
        if (!BSTScatterTableKernel_SetAt_2(this, entries, hh, &k, &v, &created)) {
            do {
                BSTScatterTableBase_Rehash_2(this);
            } while (!BSTScatterTableKernel_SetAt_2(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer_1405c6cc0 {
    uint64_t pad0;
    Table_1405c6cc0 tbl;
};

struct DstWrap_1405c6cc0 {
    Outer_1405c6cc0* inner;
};


struct SrcTable_1405c6cc0 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_1405c6cc0* entries;

    // src: reasoned name
    void ScatterTable_CopyTo_1405c6cc0(DstWrap_1405c6cc0* dst);
};


// Copies all occupied 16-byte scatter-table entries into a destination wrapper table.
void SrcTable_1405c6cc0::ScatterTable_CopyTo_1405c6cc0(DstWrap_1405c6cc0* dst)
{
    Entry_1405c6cc0* cur = NULL;
    Entry_1405c6cc0* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_1405c6cc0* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        dst->inner->tbl.InsertOrGrow(cur->key, cur->val);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_1405c6cc0

// @f4 0x1405c6dd0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Transform,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1505
namespace f4m_1405c6de0 {
extern "C" {
    void BSCRC32_GenerateCRC_2(void* outHash, uint32_t key, int seed);
    bool BSTScatterTableKernel_SetAt_4(void* tbl, void* entries, uint32_t hash, const uint32_t* keyPtr, const void* valPtr, void* outCreated);
    void BSTScatterTableBase_Rehash_4(void* tbl);
}

struct Val_1405c6de0 {
    uint8_t data[36];
};

struct Entry_1405c6de0 {
    uint32_t key;
    Val_1405c6de0 val;
    Entry_1405c6de0* next;
};

struct Table_1405c6de0 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_1405c6de0* entries;

    void InsertOrGrow(const uint32_t& k, const Val_1405c6de0& v)
    {
        uint32_t h;
        bool created;
        BSCRC32_GenerateCRC_2(&h, k, 0);
        uint32_t hh = h;
        if (!BSTScatterTableKernel_SetAt_4(this, entries, hh, &k, &v, &created)) {
            do {
                BSTScatterTableBase_Rehash_4(this);
            } while (!BSTScatterTableKernel_SetAt_4(this, entries, hh, &k, &v, &created));
        }
    }
};

struct Outer_1405c6de0 {
    uint64_t pad0;
    Table_1405c6de0 tbl;
};

struct DstWrap_1405c6de0 {
    Outer_1405c6de0* inner;
};

struct SrcTable_1405c6de0 {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry_1405c6de0* entries;

    // Copies all occupied scatter-table entries into a destination wrapper table.
    // src: PC_PDB_2019 0x1405c6de0
    void ForEachImpl_1405c6de0(DstWrap_1405c6de0* dst);
};

void SrcTable_1405c6de0::ForEachImpl_1405c6de0(DstWrap_1405c6de0* dst)
{
    Entry_1405c6de0* cur = NULL;
    Entry_1405c6de0* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_1405c6de0* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        dst->inner->tbl.InsertOrGrow(cur->key, cur->val);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_1405c6de0

// @f4 0x1405c6ef0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1505
namespace f4m_1405c6f00 {
struct ByteBufferWriter {
    uint64_t pad00;
    uint64_t pad08;
    uint8_t* pCurrent;

    template <class T>
    void Write(const T& arValue) {
        T copy = arValue;
        const uint8_t* pBytes = reinterpret_cast<const uint8_t*>(&copy);
        for (size_t i = 0; i < sizeof(T); ++i) {
            *pCurrent = pBytes[i];
            ++pCurrent;
        }
    }
};

struct WriteEntryFunctor {
    ByteBufferWriter* pWriter;

    void operator()(uint32_t auiKey, float afValue) const {
        pWriter->Write(auiKey);
        pWriter->Write(afValue);
    }
};

struct ScatterTableEntry {
    uint32_t key;
    float value;
    ScatterTableEntry* pNext;
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t uiCapacity;
    uint64_t pad08;
    uint64_t pad10;
    uint64_t pad18;
    ScatterTableEntry* pEntries;

    struct const_iterator {
        const ScatterTableEntry* pCur;
        const ScatterTableEntry* pEnd;

        const_iterator() : pCur(0), pEnd(0) {}

        const_iterator(const ScatterTableEntry* apCur, const ScatterTableEntry* apEnd)
            : pCur(apCur), pEnd(apEnd) {}

        void Start(const ScatterTableEntry* apFirst, const ScatterTableEntry* apLast) {
            pCur = apFirst;
            pEnd = apLast;
            bool bFound = false;
            while (!bFound && pCur < pEnd) {
                if (pCur->pNext) {
                    bFound = true;
                } else {
                    ++pCur;
                }
            }
        }

        const_iterator& operator++() {
            do {
                ++pCur;
            } while (pCur < pEnd && pCur->pNext == 0);
            return *this;
        }

        bool operator!=(const const_iterator& arOther) const {
            return pCur != arOther.pCur;
        }
    };

    const_iterator begin() const {
        const_iterator it;
        if (pEntries) {
            it.Start(pEntries, pEntries + uiCapacity);
        }
        return it;
    }

    const_iterator end() const {
        const ScatterTableEntry* pEnd = pEntries ? pEntries + uiCapacity : 0;
        return const_iterator(pEnd, pEnd);
    }

    void BSTScatterTableBase_ForEachImpl_3(const WriteEntryFunctor& aFunctor) const;
};

void ScatterTable::BSTScatterTableBase_ForEachImpl_3(const WriteEntryFunctor& aFunctor) const {
    const_iterator it = begin();
    const_iterator itEnd = end();
    for (; it != itEnd; ++it) {
        aFunctor(it.pCur->key, it.pCur->value);
    }
}
}   // namespace f4m_1405c6f00

// @f4 0x1405c6ff0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1505
namespace f4m_1405c7000 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A hash table: ids to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FloatTable {
public:
    struct Entry {
        uint32_t key;
        float value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_33965105ef21ca454555009f7c8a115d_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_7(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_33965105ef21ca454555009f7c8a115d_: the work done on each entry (its type has no name in C++).
struct Work33965105 {
    // _lambda_33965105ef21ca454555009f7c8a115d_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult lambda_33965105_op_call(uint32_t key, float value);

    BSContainer::ForEachResult operator()(uint32_t& key, float& value) { return lambda_33965105_op_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void FloatTable::BSTScatterTableBase_ForEachImpl_7<Work33965105>(Work33965105& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1405c7000

// @f4 0x1405c7090
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Transform,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1505
namespace f4m_1405c70a0 {
namespace BGSCharacterMorph
{

struct Transform
{
    Transform(const Transform& other)
    {
        Position.x = other.Position.x;
        Position.y = other.Position.y;
        Position.z = other.Position.z;
        Rotation.x = other.Rotation.x;
        Rotation.y = other.Rotation.y;
        Rotation.z = other.Rotation.z;
        Scale.x = other.Scale.x;
        Scale.y = other.Scale.y;
        Scale.z = other.Scale.z;
    }

    NiPoint3 Position;
    NiPoint3 Rotation;
    NiPoint3 Scale;
};

}

class BGSSaveGameBuffer
{
public:
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiUnused);

    void SaveData(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta)
    {
        if (auiSize == 4) {
            unsigned int uiValue = *reinterpret_cast<const unsigned int*>(apData);
            unsigned int uiNewPos = uiBufferPosition + 4;
            if (uiNewPos > uiSize)
                ExpandBuffer(uiNewPos);
            *reinterpret_cast<unsigned int*>(pBuffer + uiBufferPosition) = uiValue;
            uiBufferPosition = uiNewPos;
        } else {
            SaveDataEndian(apData, auiSize, auiType, auiMeta);
        }
    }

    void* pVftable;
    uint8_t* pBuffer;
    unsigned int uiSize;
    unsigned int uiBufferPosition;

protected:
    void ExpandBuffer(unsigned int auiNewSize);
};

struct MorphEntry
{
    unsigned int key;
    BGSCharacterMorph::Transform value;
    MorphEntry* pNext;
};

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

struct MorphTable
{
    struct iterator
    {
        MorphEntry* pCur;
        MorphEntry* pEnd;
        iterator(MorphEntry* apEntries, unsigned int auiCapacity) : pCur(0), pEnd(0)
        {
            if (apEntries) {
                pCur = apEntries;
                pEnd = apEntries + auiCapacity;
                while (IsEmptySlot())
                    ++pCur;
            }
        }
        bool IsEmptySlot() const { return pCur < pEnd && !pCur->pNext; }
        iterator& operator++()
        {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
        bool operator!=(const iterator& other) const
        {
            return pCur != other.pCur;
        }
    };
    iterator begin() const
    {
        return iterator(pTable, uiSize);
    }
    MorphEntry* end() const
    {
        return pTable ? pTable + uiSize : 0;
    }
    uint32_t f00;
    uint32_t uiSize;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    MorphEntry* pTable;
};

// The closure of the save lambda: it captures the save buffer by reference.
struct SaveMorphFunctor
{
    BGSSaveGameBuffer** ppBuf;
    void operator()(unsigned int auiKey, BGSCharacterMorph::Transform aTransform) const
    {
        (*ppBuf)->SaveData(&auiKey, sizeof(auiKey), 1, 0);
        (*ppBuf)->SaveData(&aTransform, sizeof(aTransform), 1, 0);
    }
};

// src: PC_PDB_2019 0x1405c70a0
void BSTScatterTableBase_ForEachImpl_8(const MorphTable* apTable, const SaveMorphFunctor* apFunctor)
{
    MorphTable::iterator iter = apTable->begin();
    MorphEntry* end = apTable->end();
    while (iter.pCur != end) {
        (*apFunctor)(iter.pCur->key, iter.pCur->value);
        ++iter;
    }
}
}   // namespace f4m_1405c70a0

// @f4 0x1405c7210
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1505
namespace f4m_1405c7220 {
// BSTScatterTableBase_ForEachImpl
// src: PC_PDB_2019 0x1405c7220


namespace BGSCharacterMorph {
    struct Preset;
    struct Group;
}

class TESRace {
public:
    BGSCharacterMorph::Preset* GetMorphPreset(uint32_t key) const;
    const BGSCharacterMorph::Group* GetOwnerMorphGroupForPreset(uint32_t key) const;
};

struct MorphRaceOwner {
    uint8_t pad00[0x1b8];
    TESRace* race;

    TESRace* GetRace() const {
        return race;
    }
};

struct MorphParam {
    MorphRaceOwner* owner;
    const BGSCharacterMorph::Group** groupRef;
    bool* out;
};

struct MorphIterEntry {
    uint32_t key;
    uint32_t pad04;
    MorphIterEntry* next;
};

struct MorphIter {
    MorphIterEntry* cur;
    MorphIterEntry* end;

    __forceinline MorphIter(MorphIterEntry* e, uint32_t cap) : cur(0), end(0) {
        if (e) {
            cur = e;
            end = e + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    __forceinline void Advance() {
        ++cur;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
};

struct MorphIterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    MorphIterEntry* entries;

    void ForEachMorph(MorphParam* p);
};

void MorphIterTable::ForEachMorph(MorphParam* p) {
    MorphIter it(entries, capacity);
    MorphIterEntry* endPtr = entries ? entries + capacity : 0;
    int32_t cont = 1;

    while (it.cur != endPtr && cont == 1) {
        uint32_t key = it.cur->key;
        if (p->owner->GetRace()->GetMorphPreset(key)) {
            if (p->owner->GetRace()->GetOwnerMorphGroupForPreset(key) == *p->groupRef) {
                *p->out = false;
            }
        }

        cont = (*p->out != false) ? 1 : 0;
        it.Advance();
    }
}
}   // namespace f4m_1405c7220

// @f4 0x1405c7300
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1505
namespace f4m_1405c7310 {
// BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>  // src: PDB 1.10.155
struct ScatterEntry
{
    unsigned int key;
    float value;
    ScatterEntry* next;
};

// BSTScatterTableBase<...>  // src: PDB 1.10.155
struct ScatterTable
{
    int pad00;
    unsigned int uiSize;
    __int64 pad08;
    __int64 pad10;
    __int64 pad18;
    ScatterEntry* pTable;
};

// TESNPC::SaveGame lambda functor  // src: PDB 1.10.155
struct SaveGameFunctor
{
    void* apSaveGameBuffer;
};

// <lambda_5638f28cd1535fecfc4581d5c19b9dc0>::operator()  // src: PDB 1.10.155
int lambda_5638f28c_op_call(void** saveGameBuffer, unsigned int key, float value);

// BSTScatterTableBase::ForEachImpl  // src: PDB 1.10.155
void BSTScatterTableBase_ForEachImpl_9(ScatterTable* table, SaveGameFunctor* functor)
{
    ScatterEntry* end = nullptr;
    ScatterEntry* entries = table->pTable;
    ScatterEntry* current = nullptr;
    ScatterEntry* scanEnd = nullptr;

    if (entries != nullptr)
    {
        current = entries;
        scanEnd = &entries[table->uiSize];
        while (current < scanEnd ? current->next == end : false)
            ++current;
    }
    if (table->pTable != nullptr)
    {
        end = &table->pTable[table->uiSize];
    }

    int result = 1;
    while (current != end)
    {
        if (result != 1)
            break;
        result = lambda_5638f28c_op_call(&functor->apSaveGameBuffer, current->key, current->value);
        do
            ++current;
        while (current < scanEnd && current->next == nullptr);
    }
}
}   // namespace f4m_1405c7310

// @f4 0x1405c73a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Transform,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1505
namespace f4m_1405c73b0 {
struct BSFixedString;   // src: PDB 1.10.155
struct TESRace;         // src: PDB 1.10.155

// BGSCharacterMorph::Transform  // src: PDB 1.10.155
struct Transform
{
    float positionX;
    float positionY;
    float positionZ;
    float rotationX;
    float rotationY;
    float rotationZ;
    float scaleX;
    float scaleY;
    float scaleZ;
};

// BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Transform>  // src: PDB 1.10.155
struct ScatterEntry
{
    unsigned int key;
    Transform value;
    ScatterEntry* next;
};

// BSTScatterTableBase<...>  // src: PDB 1.10.155
struct ScatterTable
{
    int pad00;
    unsigned int uiSize;
    __int64 pad08;
    __int64 pad10;
    __int64 pad18;
    ScatterEntry* pTable;
};

// TESNPC::CalcFacialBoneTransform lambda  // src: PDB 1.10.155
struct MorphFunctor
{
    TESRace** race;
    Transform* regionTransform;
    const BSFixedString* bone;
    float* intensity;
    unsigned int* regionCount;
    Transform* accumulatedTransform;
};

// TESRace::CalcFacialBoneTransform  // src: PDB 1.10.155
bool TESRace_CalcFacialBoneTransform(TESRace* race, Transform* regionTransform, const BSFixedString* bone,
                   unsigned int key, const Transform& weights, float intensity);

// BGSCharacterMorph::Transform::operator+=  // src: PDB 1.10.155
void BGSCharacterMorph_Transform_op_add(Transform* accumulated, const Transform* region);

// BSTScatterTableBase::ForEachImpl  // src: PDB 1.10.155
void BSTScatterTableBase_ForEachImpl_2(ScatterTable* table, const MorphFunctor* functor)
{
    ScatterEntry* end = nullptr;
    ScatterEntry* entries = table->pTable;
    ScatterEntry* current = nullptr;
    ScatterEntry* scanEnd = nullptr;

    if (entries != nullptr)
    {
        current = entries;
        scanEnd = &entries[table->uiSize];
        while (current < scanEnd ? current->next == end : false)
            ++current;
    }
    if (table->pTable != nullptr)
    {
        end = &table->pTable[table->uiSize];
    }

    while (current != end)
    {
        Transform weights;
        weights.positionX = current->value.positionX;
        weights.positionY = current->value.positionY;
        weights.positionZ = current->value.positionZ;
        weights.rotationX = current->value.rotationX;
        weights.rotationY = current->value.rotationY;
        weights.rotationZ = current->value.rotationZ;
        weights.scaleX = current->value.scaleX;
        weights.scaleY = current->value.scaleY;
        weights.scaleZ = current->value.scaleZ;

        if (TESRace_CalcFacialBoneTransform(*functor->race, functor->regionTransform, functor->bone,
                          current->key, weights, *functor->intensity))
        {
            ++*functor->regionCount;
            BGSCharacterMorph_Transform_op_add(functor->accumulatedTransform, functor->regionTransform);
        }
        do
            ++current;
        while (current < scanEnd && current->next == nullptr);
    }
}
}   // namespace f4m_1405c73b0

// @f4 0x1405c7500
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1505
namespace f4m_1405c7510 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A hash table: ids to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FloatTable {
public:
    struct Entry {
        uint32_t key;
        float value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_7372973e9a441d4153c85177c9482501_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_10(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_7372973e9a441d4153c85177c9482501_: the work done on each entry (its type has no name in C++).
struct Work7372973e {
    // _lambda_7372973e9a441d4153c85177c9482501_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult lambda_7372973e_op_call(uint32_t key, float value);

    BSContainer::ForEachResult operator()(uint32_t& key, float& value) { return lambda_7372973e_op_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void FloatTable::BSTScatterTableBase_ForEachImpl_10<Work7372973e>(Work7372973e& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1405c7510

// @f4 0x1405c75a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Transform,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1505
namespace f4m_1405c75b0 {
// BGSCharacterMorph::Transform  // src: PDB 1.10.155
struct Transform
{
    float positionX;
    float positionY;
    float positionZ;
    float rotationX;
    float rotationY;
    float rotationZ;
    float scaleX;
    float scaleY;
    float scaleZ;
};

// BSTScatterTableEntry<unsigned int, BGSCharacterMorph::Transform, BSTScatterTableDefaultKVStorage>  // src: PDB 1.10.155
struct ScatterEntry
{
    unsigned int key;
    Transform value;
    ScatterEntry* next;
};

// BSTScatterTableBase<...>  // src: PDB 1.10.155
struct ScatterTable
{
    int pad00;
    unsigned int uiSize;
    __int64 pad08;
    __int64 pad10;
    __int64 pad18;
    ScatterEntry* pTable;
};

// BSStreamer::BGSFormStreamer::Streamer  // src: PDB 1.10.155
struct SaveStream
{
    __int64 pad00;
    __int64 pad08;
    unsigned char* pLoc;
};

// TESNPC::SaveSharedPlayerData lambda  // src: PDB 1.10.155
struct SaveFunctor
{
    SaveStream* arStreamer;
};

// BGSCharacterMorph::Transform::SaveTo  // src: PDB 1.10.155
extern "C" void BGSCharacterMorph_Transform_SaveTo(const Transform* transform, SaveStream* stream);


// BSTScatterTableBase::ForEachImpl  // src: PDB 1.10.155
// src: PC_PDB_2019 0x1405c75b0
void BSTScatterTableBase_ForEachImpl_4(ScatterTable* table, const SaveFunctor* functor)
{
    ScatterEntry* end = nullptr;
    ScatterEntry* entries = table->pTable;
    ScatterEntry* current = nullptr;
    ScatterEntry* scanEnd = nullptr;

    if (entries != nullptr)
    {
        current = entries;
        scanEnd = &entries[table->uiSize];
        while (current < scanEnd ? current->next == end : false)
            ++current;
    }
    if (table->pTable != nullptr)
        end = &table->pTable[table->uiSize];

    while (current != end)
    {
        const unsigned int key = current->key;
        SaveStream* stream = functor->arStreamer;
        Transform transform;
        const Transform& src = current->value;
        transform.positionX = src.positionX;
        transform.positionY = src.positionY;
        transform.positionZ = src.positionZ;
        transform.rotationX = src.rotationX;
        transform.rotationY = src.rotationY;
        transform.rotationZ = src.rotationZ;
        transform.scaleX = src.scaleX;
        transform.scaleY = src.scaleY;
        transform.scaleZ = src.scaleZ;
        const unsigned char* const keyBytes = reinterpret_cast<const unsigned char*>(&key);
        *stream->pLoc++ = keyBytes[0];
        *stream->pLoc++ = keyBytes[1];
        *stream->pLoc++ = keyBytes[2];
        *stream->pLoc++ = keyBytes[3];
        BGSCharacterMorph_Transform_SaveTo(&transform, functor->arStreamer);

        do
            ++current;
        while (current < scanEnd && current->next == nullptr);
    }
}
}   // namespace f4m_1405c75b0

// @f4 0x1405c76f0
// BGSListForm::ForEachInList<`anonymous namespace'::FindPackageFunctor>   bgslistform.h:64
namespace f4m_1405c7700 {
struct Entry_FUN_14071dca0 {
    uint8_t unk00[8];
};
bool TESPackage_QualifyAsCurrentPackage(Entry_FUN_14071dca0* entry, void* key);

struct Query_FUN_1405c7700 {
    Entry_FUN_14071dca0* result;  // +0x00
    void* key;                    // +0x08
};

struct EntryArray_FUN_1405c7700 {
    Entry_FUN_14071dca0** begin() { return size == 0 ? 0 : data; }
    Entry_FUN_14071dca0** end() { return size == 0 ? 0 : data + size; }

    Entry_FUN_14071dca0** data;  // +0x00
    uint64_t capacity;
    uint32_t size;               // +0x10
};

struct List_FUN_1405c7700 {
    uint8_t unk00[0x20];
    EntryArray_FUN_1405c7700 array;  // +0x20

    void FindMatch(Query_FUN_1405c7700* query);
};

void List_FUN_1405c7700::FindMatch(Query_FUN_1405c7700* query)
{
    Entry_FUN_14071dca0** it = array.begin();
    Entry_FUN_14071dca0** last = array.end();
    for (; it != last; ++it) {
        Entry_FUN_14071dca0* entry = *it;
        if (entry && TESPackage_QualifyAsCurrentPackage(entry, query->key)) {
            query->result = entry;
            break;
        }
    }
}
}   // namespace f4m_1405c7700

// @f4 0x1405c7770
// BGSTypedKeywordValueArray<2>::ForEachKeyword<<lambda_3816f56683d65b977e4b910705f65dde> >   bgskeyword.h:463
namespace f4m_1405c7780 {
struct Source
{
    uint16_t* values;
    uint32_t count;
};

struct TargetData
{
    uint8_t unknown000[0x228];
    uint8_t unknown228;
};

struct Target
{
    TargetData* unknown000;
};

uint64_t BGSKeyword_GetTypedKeywordByIndex(uint32_t mode, uint16_t value);
void BGSTypedKeywordValueArray_RemoveKeyword(void* destination, uint64_t value);

void BGSTypedKeywordValueArray_ForEachKeyword(Source* source, Target* target)
{
    for (uint32_t index = 0; index < source->count; ++index)
    {
        uint64_t value = BGSKeyword_GetTypedKeywordByIndex(2, source->values[index]);
        BGSTypedKeywordValueArray_RemoveKeyword(&target->unknown000->unknown228, value);
    }
}
}   // namespace f4m_1405c7780

// @f4 0x1405c77d0
// BGSTypedKeywordValueArray<2>::ForEachKeyword<<lambda_82f0185dd8dfe618c6375559f2c99c42> >   bgskeyword.h:463
namespace f4m_1405c77e0 {
struct Source
{
    uint16_t* values;
    uint32_t count;
};

struct TargetData
{
    uint8_t unknown000[0x228];
    uint8_t unknown228;
};

struct Target
{
    TargetData* unknown000;
};

uint64_t BGSKeyword_GetTypedKeywordByIndex(uint32_t mode, uint16_t value);
void BGSTypedKeywordValueArray_AddKeyword(void* destination, uint64_t value);

void BGSTypedKeywordValueArray_ForEachKeyword_2(Source* source, Target* target)
{
    for (uint32_t index = 0; index < source->count; ++index)
    {
        uint64_t value = BGSKeyword_GetTypedKeywordByIndex(2, source->values[index]);
        BGSTypedKeywordValueArray_AddKeyword(&target->unknown000->unknown228, value);
    }
}
}   // namespace f4m_1405c77e0

// @f4 0x1405c7830
// BGSObjectInstanceExtra::ForEachMod<<lambda_31775d251262e81180d9bf1434d5d535> >   bgsobjectinstanceextra.h:162
namespace f4m_1405c7840 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_2(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_2(owner, &saved);
}
}   // namespace f4m_1405c7840

// @f4 0x1405c7850
// BGSObjectInstanceExtra::ForEachMod<<lambda_8cc97a249d7e0e1fbe1aea10f7d8fe6e> >   bgsobjectinstanceextra.h:162
namespace f4m_1405c7860 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_2(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData(owner, &saved);
}
}   // namespace f4m_1405c7860

// @f4 0x1405c7870
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_2a6cbed1ddb31c9cc1dbe1c63cae995c> >   bgsobjectinstanceextra.h:144
namespace f4m_1405c7880 {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);

struct RecordTable_1405c7880 {
    uint8_t* payload;   
    uint32_t length;    
    uint32_t unk0c;     
};

struct TableEntry_1405c7880 {
    uint32_t formId;    
    uint32_t unk04;     
};

struct TableOwner_1405c7880 {
    void* unk00;          
    void* unk08;          
    void* unk10;          
    RecordTable_1405c7880* table;   
};

int lambda_31775d25_op_call(void* context, void* record, TableEntry_1405c7880* entry);

void BGSObjectInstanceExtra_ForEachModIndexData_2(void* object, void* contextPtr)
{
    TableOwner_1405c7880* owner = (TableOwner_1405c7880*)object;
    void** context = (void**)contextPtr;
    RecordTable_1405c7880* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_1405c7880* entries = 0;
    uint32_t index;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_1405c7880*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    for (index = 0; index < count; ++index)
    {
        TableEntry_1405c7880* entry = &entries[index];
        void* record = BGSObjectInstanceExtra_GetModFromID(entry->formId);
        if (record != 0)
        {
            if (lambda_31775d25_op_call(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace f4m_1405c7880

// @f4 0x1405c7940
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_b05b8bcfe11e5d9c32009618dd538718> >   bgsobjectinstanceextra.h:144
namespace f4m_1405c7950 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Owner {
    uint8_t pad[0x18];
    Source* source;
};

extern Object* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int lambda_14c9fea1_op_call(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void BGSObjectInstanceExtra_ForEachModIndexData(Owner* self, Context** context)
{
    Source* source = self->source;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = BGSObjectInstanceExtra_GetModFromID(item->id);
        if (object) {
            Context* current = *context;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!lambda_14c9fea1_op_call(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace f4m_1405c7950

// @f4 0x1405c7f40
// BGSMod::Container::ForEachPropertyMod<<lambda_fee5c5e4fe4fe3bd9e8ef68caaa590fb> >   bgsmod_container.h:312
namespace f4m_1405c7f50 {
struct RecordTable_1405c7f50 {
    uint8_t* payload;   
    uint32_t length;    
    uint32_t unk0c;     
};

struct TableEntry_1405c7f50 {
    uint64_t unk00;     
    uint64_t unk08;     
};

int lambda_fee5c5e4_op_call(void* context, TableEntry_1405c7f50* entry);

int BGSMod_Container_ForEachPropertyMod(RecordTable_1405c7f50* table, void* context)
{
    uint32_t count = 0;
    TableEntry_1405c7f50* entries = 0;
    uint32_t index = 0;
    int result;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 2; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 1)
                {
                    count = *(uint32_t*)trailer >> 4;
                    entries = (TableEntry_1405c7f50*)(payload + offset);
                    count &= 0xfffff;
                    goto scanLoop;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }

    entries = 0;
    count = 0;

scanLoop:
    result = 1;
    do
    {
        if (index >= count)
            break;
        result = lambda_fee5c5e4_op_call(context, &entries[index]);
        ++index;
    } while (result == 1);

    return result;
}
}   // namespace f4m_1405c7f50

// @f4 0x1405c80b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BoneBaseScales *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocat   bstscattertable.h:342
namespace f4m_1405c80c0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1405c80c0

// @f4 0x1405c8120
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTa   bstscattertable.h:342
namespace f4m_1405c8130 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_2(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1405c8130

// @f4 0x1405c8190
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,Actor *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TE   bstscattertable.h:342
namespace f4m_1405c81a0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_3(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_3(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1405c81a0

// @f4 0x1405c8200
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Transform,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:342
namespace f4m_1405c8210 {
struct HashBucket_1405c8210
{
    uint32_t key;        
    uint32_t unk04;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
    HashBucket_1405c8210* next;  
};

struct HashTable_1405c8210
{
    uint32_t unk00;      
    uint32_t mask;       
    uint64_t unk08;      
    HashBucket_1405c8210* end;   
    uint64_t unk18;      
    HashBucket_1405c8210* buckets;  
};

void BGSCharacterMorph_Transform_op_assign(void* destination, void* source);

bool BSTScatterTableKernel_GetAt_4(HashTable_1405c8210* table, HashBucket_1405c8210* buckets, uint32_t hash, const uint32_t* key, void* output)
{
    HashBucket_1405c8210* found = nullptr;
    if (buckets != nullptr)
    {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashBucket_1405c8210* bucket = &buckets[index];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        BGSCharacterMorph_Transform_op_assign(output, &found->unk04);
    return any;
}
}   // namespace f4m_1405c8210

// @f4 0x1405c82e0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,enum BGSCharacterMorph::BODY_MORPH_REGION,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapA   bstscattertable.h:342
namespace f4m_1405c82f0 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_5(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_1405c82f0

// @f4 0x1405c8350
// TESFile::GetChunkDataMap<unsigned int,float>   tesfile.h:685
namespace f4m_1405c8360 {
class S8360Loader;

void MemoryManager_AutoScrapBuffer_ctor(void* buffer, size_t size, uint32_t alignment) throw();   // allocates a scrap buffer
void MemoryManager_AutoScrapBuffer_dtor(void* buffer) throw();                                    // frees a scrap buffer

// A scrap buffer that lives for a scope.
struct S8360Scrap {
    uint32_t* data;

    S8360Scrap(size_t size)
    {
        MemoryManager_AutoScrapBuffer_ctor(this, size, 8);
    }

    ~S8360Scrap()
    {
        MemoryManager_AutoScrapBuffer_dtor(this);
    }
};

// One entry of the id map (16 bytes): its key, value and chain link.
struct S8360Entry {
    uint32_t key;            // 00
    uint32_t value;          // 04
    S8360Entry* next;        // 08
};

// A map of ids to ids.
struct S8360Map {
    uint32_t unk00;          // 00
    uint32_t capacity;       // 04
    uint32_t freeCount;      // 08
    uint32_t goodCount;      // 0C
    char unk10[0x10];        // 10
    S8360Entry* entries;     // 20
};

// The owner of the map (at +0x08).
struct S8360Owner {
    void* unk00;             // 00
    S8360Map map;            // 08
};

// The loader as this code reads it: the chunk size at +0x2B8.
struct S8360LoaderData {
    char unk000[0x2B8];      // 000
    uint32_t chunkSize;      // 2B8
};

void BSTScatterTableKernel_NoOpFunctor_3(S8360Entry* entry, uint32_t* value) throw();                     // destroys an entry
bool TESFile_GetChunkData(S8360Loader* loader, void* buffer, uint32_t size) throw();      // reads chunk data
void TESFile_NextChunk(S8360Loader* loader) throw();                                   // moves to the next chunk
uint32_t TESFile_GetTESChunk(S8360Loader* loader) throw();                               // the current chunk's type
void BSTScatterTableBase_SetAtImpl(S8360Map* map, const uint32_t* key, const uint32_t* value) throw();  // files a pair

// Empties the map.
__forceinline void S8360Clear(S8360Map* map)
{
    S8360Entry* entry = map->entries;
    if (entry) {
        uint32_t remaining = map->capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->value);
                entry->next = NULL;
            }
            ++entry;
        }
    } else {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->goodCount = map->capacity;
}

// src: reasoned name (loads an id map; the real name is not known yet).
// Reads the chunk's keys, then (when the next chunk has the given type) its values, and rebuilds the map from the
// pairs. Returns whether both were read.
bool TESFile_GetChunkDataMap(S8360Loader* loader, uint32_t valueChunk, S8360Owner* owner)
{
    const uint32_t count = reinterpret_cast<S8360LoaderData*>(loader)->chunkSize >> 2;
    S8360Scrap keys(count * sizeof(uint32_t));
    S8360Scrap values(count * sizeof(uint32_t));
    uint32_t* keyData = keys.data;
    uint32_t* valueData = values.data;
    S8360Clear(&owner->map);
    bool loaded = TESFile_GetChunkData(loader, keyData, count * sizeof(uint32_t));
    if (loaded) {
        TESFile_NextChunk(loader);
        if (TESFile_GetTESChunk(loader) == valueChunk && TESFile_GetChunkData(loader, valueData, count * sizeof(uint32_t))) {
            loaded = true;
            for (uint32_t i = 0; i < count; ++i) {
                BSTScatterTableBase_SetAtImpl(&owner->map, &keyData[i], &valueData[i]);
            }
        } else {
            loaded = false;
        }
    }
    return loaded;
}
}   // namespace f4m_1405c8360

// @f4 0x1405c8510
// TESFile::GetChunkDataStructStream<FACTION_RANK>   tesfile.h:638
namespace f4m_1405c8520 {
// Stage a chunk described by its source record and pass it on to the caller's sink.
// src: reasoned name

struct ChunkSource {
    char pad0[0x2b0];
    uint16_t type;
    char pad2[6];
    uint32_t size;
};

struct ChunkStage {
    void* buffer;
    uint32_t size;
    void* extra;
    uint16_t type;
};

void BSStreamer_ScrapAllocator_Allocate(ChunkStage* stage);
void BSStreamer_ScrapAllocator_Free(ChunkStage* stage);
bool TESFile_GetChunkData(ChunkSource* source, void* buffer, uint32_t size);
void FACTION_RANK_LoadFrom(void* sink, ChunkStage* stage);

bool readChunkStage(ChunkSource* source, void* sink)
{
    ChunkStage stage;
    stage.size = source->size;
    BSStreamer_ScrapAllocator_Allocate(&stage);
    stage.extra = stage.buffer;
    stage.type = source->type;
    bool ok = TESFile_GetChunkData(source, stage.buffer, stage.size);
    if (ok) {
        FACTION_RANK_LoadFrom(sink, &stage);
    }
    BSStreamer_ScrapAllocator_Free(&stage);
    return ok;
}
}   // namespace f4m_1405c8520

// @f4 0x1405c8690
// TESFile::GetChunkFormID<TESFurniture>   tesfile.h:600
namespace f4m_1405c86a0 {
extern "C" bool TESFile_GetChunkData(void* self, uint32_t* out, uint32_t size);

extern "C" bool TESFile_GetChunkFormID(void* self, uint64_t* out)
{
    uint32_t value = 0;
    bool result = TESFile_GetChunkData(self, &value, 4);
    if (result) {
        *out = value;
    }
    return result;
}
}   // namespace f4m_1405c86a0

// @f4 0x1405c8750
// TESForm::InitItemTT<BGSHeadPart,TESForm::DefaultFormIDResolver<BGSHeadPart> >   tesform.h:1165
namespace f4m_1405c8760 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class BGSHeadPart : public TESForm
{
public:
    virtual ~BGSHeadPart();
};

TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT(BGSHeadPart** apSlot, unsigned int& aFormID, TESForm* apOwner)
{
    aFormID = *reinterpret_cast<unsigned int*>(apSlot);
    if (aFormID && apOwner) {
        TESForm::AddCompileIndex(aFormID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(aFormID);
        *apSlot = dynamic_cast<BGSHeadPart*>(pForm);
        return *apSlot ? true : false;
    }
    return true;
}
}   // namespace f4m_1405c8760

// @f4 0x1405c87d0
// TESForm::InitItemTT<TESFurniture,TESForm::DefaultFormIDResolver<TESFurniture> >   tesform.h:1165
namespace f4m_1405c87e0 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class TESFurniture : public TESForm
{
public:
    virtual ~TESFurniture();
};

TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT_2(TESFurniture** apSlot, unsigned int& aFormID, TESForm* apOwner)
{
    aFormID = *reinterpret_cast<unsigned int*>(apSlot);
    if (aFormID && apOwner) {
        TESForm::AddCompileIndex(aFormID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(aFormID);
        *apSlot = dynamic_cast<TESFurniture*>(pForm);
        return *apSlot ? true : false;
    }
    return true;
}
}   // namespace f4m_1405c87e0

// @f4 0x1405c8850
// BSTBTreePolicy<BGSCharacterMorph::Group const *,BGSCharacterMorph::Group const *,BSTScrapSet<BGSCharacterMorph::Group const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<BGSCha   bstbtree.h:531
namespace f4m_1405c8860 {
namespace BGSCharacterMorph {
struct Group;
}
namespace CharacterMorphGroupSet {
typedef const BGSCharacterMorph::Group *Key;
struct Entry {
  Key key;
  Entry() {}
  Entry(const Entry &o) : key(o.key) {}
  Entry(Key v) : key(v) {}
  operator Key() const { return key; }
};
struct TreeNode {
  Entry keys[6];
  TreeNode *children[7];
  unsigned size;
  void BSTBTreePolicy_ShiftRight(unsigned, unsigned);
  void BSTBTreePolicy_MoveToNode(unsigned, TreeNode *, unsigned, unsigned);
};
struct Promotion {
  Entry key;
  TreeNode *right;
  void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(TreeNode *, unsigned);
};
struct ExistingValue {
  void *visitor;
  unsigned countAdded;
};
struct ScrapTree {
  TreeNode *BSTBTreePolicy_NewNode();
  bool BSTBTreePolicy_InsertEntry(TreeNode *, unsigned &, Promotion &, const Entry &, void *,
                     ExistingValue &, bool);
};
bool ScrapTree::BSTBTreePolicy_InsertEntry(TreeNode *node, unsigned &split,
                              Promotion &result, const Entry &key, void *value,
                              ExistingValue &existing, bool unique) {
  unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    unsigned mid = (lo + hi) >> 1;
    if (key.key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi] == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  Promotion incoming;
  incoming.right = 0;
  TreeNode *child = node->children[hi];
  if (child) {
    bool ok =
        BSTBTreePolicy_InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.key = key;
    split = 1;
  }
  if (size < 6) {
    node->BSTBTreePolicy_ShiftRight(hi, size);
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  TreeNode *right = BSTBTreePolicy_NewNode();
  if (hi < 3) {
    result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, 2);
    unsigned n = 2 - hi;
    if (n) {
      size_t bytes = n * sizeof(Key);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = n * sizeof(TreeNode *);
      memmove_s(node->children + hi + 2, bytes, node->children + hi + 1, bytes);
    }
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, sizeof(Key) * 3, node->keys + 3, sizeof(Key) * 3);
    memcpy_s(right->children + 1, sizeof(TreeNode *) * 3, node->children + 4,
             sizeof(TreeNode *) * 3);
  } else {
    unsigned dest = 0;
    unsigned shift = hi - 3;
    if (shift) {
      result.BSTBTreePolicy_EntryAccum_AdoptNodeEntry(node, 3);
      unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode(0, node, 4, prefix);
      new (right->keys + prefix) Entry(incoming.key);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.key.key = incoming.key.key;
      result.right = incoming.right;
    }
    if (dest < 3)
      right->BSTBTreePolicy_MoveToNode(dest, node, 3 + dest, 3 - dest);
  }
  node->size = 3;
  right->size = 3;
  right->children[0] = result.right;
  result.right = right;
  return true;
}

} // namespace CharacterMorphGroupSet
}   // namespace f4m_1405c8860

// @f4 0x1405c8b30
// BSTBTreePolicy<BGSCharacterMorph::Group const *,BGSCharacterMorph::Group const *,BSTScrapSet<BGSCharacterMorph::Group const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<BGSCha   bstbtree.h:461
namespace f4m_1405c8b40 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node1405c8b40 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node1405c8b40* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls1405c8b40 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node1405c8b40* f18;   // +0x18
};

struct A1405c8b40 {
    void* f0;
    void* f8;
};

struct S1405c8b40 {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry(Cls1405c8b40*, Node1405c8b40*, int*, A1405c8b40*, void*, void*, S1405c8b40*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls1405c8b40*, int);

bool BSTBTreePolicy_InsertEntry_2(Cls1405c8b40* self, Node1405c8b40** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node1405c8b40* cur = *pp;
    A1405c8b40 a;
    a.f8 = 0;
    int status = 0;
    S1405c8b40 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node1405c8b40* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node1405c8b40*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = a.f0;
        n->f38 = a.f8;
        *pp = n;
    }
    self->f8 += s.f8;
    return ok;
}
}   // namespace f4m_1405c8b40

// @f4 0x1405c8c10
// BSTBTreePolicy<BGSCharacterMorph::Group const *,BGSCharacterMorph::Group const *,BSTScrapSet<BGSCharacterMorph::Group const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<   bstbtree.h:507
namespace f4m_1405c8c20 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_2(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_2(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_1405c8c20

// @f4 0x1405c8cb0
// IsInArray<BSTEventSink<MenuOpenCloseEvent> *,ArrayEqualFunctor<BSTEventSink<MenuOpenCloseEvent> *,BSTEventSink<MenuOpenCloseEvent> *>,BSTArrayHeapAllocator,BSTEventSink<MenuOpenCloseEvent> *>   bstarrayalg.h:305
namespace f4m_1405c8cc0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_f(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405c8cc0

// @f4 0x1405c8d10
// IsInArray<BSTEventSink<MenuOpenCloseEvent> *,BSTArrayHeapAllocator,BSTEventSink<MenuOpenCloseEvent> *>   bstarrayalg.h:310
namespace f4m_1405c8d20 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_2(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405c8d20

// @f4 0x1405c8d70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:962
namespace f4m_1405c8d80 {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *block, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void ClearEntries(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::ClearEntries(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                callback(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (freeFlag) {
            void *block = this->list;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace f4m_1405c8d80

// @f4 0x1405c8e30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Transform,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:962
namespace f4m_1405c8e40 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSTScatterTableBase_KillTable(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 0x28) != nullptr) {
                fn(table, table + 4);
                *reinterpret_cast<void**>(table + 0x28) = nullptr;
            }
            table += 0x30;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_1405c8e40

// @f4 0x1405c8ef0
// BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC   bstscattertable.h:962
namespace f4m_1405c8f00 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_2(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_1405c8f00

// @f4 0x1405c8fb0
// BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *,BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTabl   bstscattertable.h:962
namespace f4m_1405c8fc0 {
extern "C" {
extern int32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_Deallocate(void* allocator, void* block, uint32_t flags);
void MemoryManager_UpdateInitState(void* allocator, void* state);
}

// An element holds a release callback slot at +8 and a live handle at +0x10.
struct ClearableElement {
    void* unk00;
    void* unk08;
    void* unk10;
};

// Container whose array lives at +0x20, with a cached count at +4.
struct ClearableArray {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    ClearableElement* elements;
};

void BSTScatterTableBase_KillTable_3(ClearableArray* self, void (*release)(ClearableElement*, void**), bool freeStorage)
{
    ClearableElement* element = self->elements;
    if (element) {
        uint32_t remaining = self->count;
        while (remaining--) {
            if (element->unk10) {
                release(element, &element->unk08);
                element->unk10 = nullptr;
            }
            ++element;
        }
        if (freeStorage) {
            void* storage = self->elements;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, 0);
            self->count = 0;
            self->elements = nullptr;
        }
    } else {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0C = self->count;
}
}   // namespace f4m_1405c8fc0

// @f4 0x1405c9070
// BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *,Actor *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESN   bstscattertable.h:962
namespace f4m_1405c9080 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_4(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_1405c9080

// @f4 0x1405c9130
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,enum BGSCharacterMorph::BODY_MORPH_REGION,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAll   bstscattertable.h:962
namespace f4m_1405c9140 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_5(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_1405c9140

// @f4 0x1405c91f0
// BGSLoadGameBuffer::LoadFormID<BGSColorForm>   bgsloadgamebuffer.h:123
namespace f4m_1405c9200 {
// src: RTTI
class BGSColorForm : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSColorForm; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_2(Reader* reader, BGSColorForm** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSColorForm*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_1405c9200

// @f4 0x1405c9250
// BGSLoadGameBuffer::LoadFormID<BGSHeadPart>   bgsloadgamebuffer.h:123
namespace f4m_1405c9260 {
// src: RTTI
class BGSHeadPart : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSHeadPart; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_3(Reader* reader, BGSHeadPart** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSHeadPart*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_1405c9260

// @f4 0x1405c92b0
// BGSLoadGameBuffer::LoadFormID<BGSOutfit>   bgsloadgamebuffer.h:123
namespace f4m_1405c92c0 {
// src: RTTI
class BGSOutfit : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSOutfit; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_4(Reader* reader, BGSOutfit** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSOutfit*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_1405c92c0

// @f4 0x1405c9310
// BGSLoadGameBuffer::LoadFormID<BGSTextureSet>   bgsloadgamebuffer.h:123
namespace f4m_1405c9320 {
struct LoadBuffer;

// Texture set form.  src: RTTI
class BGSTextureSet : public TESForm
{
public:
};

bool BGSLoadGameBuffer_LoadFormID(LoadBuffer* buffer, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form ID from the save and resolves it to a texture set (null when it is not one); returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_5(LoadBuffer* buffer, BGSTextureSet** textureSet)
{
    uint32_t formID = 0;
    bool read = BGSLoadGameBuffer_LoadFormID(buffer, &formID);
    *textureSet = dynamic_cast<BGSTextureSet*>(TESForm_GetFormByNumericID(formID));
    return read;
}
}   // namespace f4m_1405c9320

// @f4 0x1405c9370
// BGSLoadGameBuffer::LoadFormID<TESClass>   bgsloadgamebuffer.h:123
namespace f4m_1405c9380 {
// src: RTTI
class TESClass : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESClass; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_6(Reader* reader, TESClass** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESClass*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_1405c9380

// @f4 0x1405c93d0
// BGSLoadGameBuffer::LoadFormID<TESRace>   bgsloadgamebuffer.h:123
namespace f4m_1405c93e0 {
// src: RTTI
class TESRace : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESRace; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_7(Reader* reader, TESRace** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESRace*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_1405c93e0

// @f4 0x1405c9430
// QuickSort<TESNPC *,int __cdecl(TESNPC * const &,TESNPC * const &),BSScrapArrayAllocator>   bstarrayalg.inl:99
namespace f4m_1405c9440 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_f(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_f(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_f(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_1405c9440

// @f4 0x1405c9580
// BSStreamer::BGSFormStreamer::ReadForm<BGSColorForm>   bgsformstreamer.h:85
namespace f4m_1405c9590 {
void BSStreamer_BGSFormStreamer_ReadForm(void* self, void** out);

void BSStreamer_BGSFormStreamer_ReadForm_2(void* self, void* dest)
{
    void* result = 0;
    BSStreamer_BGSFormStreamer_ReadForm(self, &result);
    *(void**)dest = result;
}
}   // namespace f4m_1405c9590

// @f4 0x1405c95b0
// BSStreamer::BGSFormStreamer::ReadForm<BGSHeadPart>   bgsformstreamer.h:85
namespace f4m_1405c95c0 {
void BSStreamer_BGSFormStreamer_ReadForm(void* self, void** out);

void BSStreamer_BGSFormStreamer_ReadForm_3(void* self, void* dest)
{
    void* result = 0;
    BSStreamer_BGSFormStreamer_ReadForm(self, &result);
    *(void**)dest = result;
}
}   // namespace f4m_1405c95c0

// @f4 0x1405c95e0
// BSStreamer::BGSFormStreamer::ReadForm<BGSTextureSet>   bgsformstreamer.h:85
namespace f4m_1405c95f0 {
void BSStreamer_BGSFormStreamer_ReadForm(void* self, void** out);

void BSStreamer_BGSFormStreamer_ReadForm_4(void* self, void* dest)
{
    void* result = 0;
    BSStreamer_BGSFormStreamer_ReadForm(self, &result);
    *(void**)dest = result;
}
}   // namespace f4m_1405c95f0

// @f4 0x1405c9700
// RemoveFirstEqual<TESBoundObject *,ArrayEqualFunctor<TESBoundObject *,TESBoundObject *>,BSTArrayHeapAllocator,TESBoundObject *>   bstarrayalg.h:409
namespace f4m_1405c9710 {
struct PointerArray_1405c9710
{
    void** data;                // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10
};

// Removes the first occurrence of the item, keeping the order; true when it was found.
bool RemoveFirstEqual_f(PointerArray_1405c9710* array, void* const* item)
{
    uint32_t count = array->base.size;
    int index = -1;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (index != -1)
            break;
        if (array->data[i] == *item)
            index = i;
    }
    if (index != -1)
    {
        if (count == 1)
        {
            if (array->data)
                array->base.size = 0;
        }
        else
        {
            array->base.MoveItems(array->data, index, index + 1, count - index - 1, sizeof(void*));
            --array->base.size;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405c9710

// @f4 0x1405c97a0
// RemoveFirstEqual<TESBoundObject *,BSTArrayHeapAllocator,TESBoundObject *>   bstarrayalg.h:417
namespace f4m_1405c97b0 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_2(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1405c97b0

// @f4 0x1405c9840
// BSTBTreePolicy<BGSCharacterMorph::Group const *,BGSCharacterMorph::Group const *,BSTScrapSet<BGSCharacterMorph::Group const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::Search<BSTBTreePolicy<BGSCharacte   bstbtree.h:966
namespace f4m_1405c9850 {
// addr: 0x140063c60
// src: reasoned from disassembly
class TESObjectREFR;

struct NoOpSearchFunctor_140063c60
{
};

// Node of the b-tree: up to 6 keys and 7 child pointers, the key count at the end.
struct BTreeSearchNode_140063c60
{
    TESObjectREFR * m_keys[6];
    BTreeSearchNode_140063c60 * m_children[7];
    unsigned int m_uiCount;
};

// Descends the tree from apNode following the key arKey refers to, binary
// searching each level; true if a key compares equal, false at a null child.
bool BSTBTreePolicy_Search(BTreeSearchNode_140063c60 const * apNode, TESObjectREFR * const & arKey, NoOpSearchFunctor_140063c60 & arFunctor)
{
    BTreeSearchNode_140063c60 const * pNode = apNode;
    bool bResult = false;
    for (;;)
    {
        unsigned int uiCount = pNode->m_uiCount;
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiCount;
        if (uiCount)
        {
            TESObjectREFR * pKey = arKey;
            while (uiLow < uiHigh)
            {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (pKey <= pNode->m_keys[uiMid])
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->m_keys[uiHigh] == pKey)
            {
                bResult = true;
                break;
            }
        }
        pNode = pNode->m_children[uiHigh];
        if (!pNode)
            break;
    }
    return bResult;
}
}   // namespace f4m_1405c9850

// @f4 0x1405c98c0
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,Actor *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TE   bstscattertable.h:438
namespace f4m_1405c98d0 {
struct ScatterEntry_1405c98d0 {
    uint64_t key;
    uint64_t value;
    ScatterEntry_1405c98d0* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterEntry_1405c98d0* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_1405c98d0;
extern ScatterEntry_1405c98d0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1405c98d0* table, ScatterEntry_1405c98d0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1405c98d0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1405c98d0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1405c98d0* entries, uint32_t hash, const uint64_t* key, const uint64_t* value, uint64_t* outOld);
};

bool ScatterTable_1405c98d0::InsertEntry(ScatterEntry_1405c98d0* entries, uint32_t hash, const uint64_t* key, const uint64_t* value, uint64_t* outOld) {
    bool result = false;
    if (entries) {
        ScatterEntry_1405c98d0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1405c98d0* cur = entry;
            do {
                if (cur->key == *key) {
                    *outOld = cur->value;
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1405c98d0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_1405c98d0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1405c98d0), entry, sizeof(ScatterEntry_1405c98d0));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1405c98d0

// @f4 0x1405c9a40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:438
namespace f4m_1405c9a50 {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1405c9a50

// @f4 0x1405c9d60
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESN   bstscattertable.h:438
namespace f4m_1405c9d70 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_3(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_5(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1405c9d70

// @f4 0x1405c9ed0
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTa   bstscattertable.h:438
namespace f4m_1405c9ee0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_4(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_6(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_6(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_4(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1405c9ee0

// @f4 0x1405ca040
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,enum BGSCharacterMorph::BODY_MORPH_REGION,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapA   bstscattertable.h:438
namespace f4m_1405ca050 {
struct FixedStr_1405ca050 {
    void* pData;
};

extern "C" {
void BSFixedString_ctor_2(FixedStr_1405ca050* dst, const FixedStr_1405ca050* src);
}

struct ScatterEntry_1405ca050;
extern "C" void BSTScatterTableKernel_ConstructEntry(ScatterEntry_1405ca050* dst, ScatterEntry_1405ca050* next, const FixedStr_1405ca050* key, const uint32_t* value);

struct ScatterEntry_1405ca050 {
    FixedStr_1405ca050 key;
    uint32_t value;
    ScatterEntry_1405ca050* next;

    ScatterEntry_1405ca050(ScatterEntry_1405ca050* nextEntry, const FixedStr_1405ca050& newKey, const uint32_t& newValue) {
        BSFixedString_ctor_2(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_1405ca050;
extern ScatterEntry_1405ca050* BSTScatterTableKernel_GetNewEntry_5(ScatterTable_1405ca050* table, ScatterEntry_1405ca050* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_1405ca050 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1405ca050* sentinel;
    bool SetAt(ScatterEntry_1405ca050* entries, uint32_t hash, const FixedStr_1405ca050* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x1405ca050
bool ScatterTable_1405ca050::SetAt(ScatterEntry_1405ca050* entries, uint32_t hash, const FixedStr_1405ca050* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1405ca050* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1405ca050(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1405ca050* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1405ca050* freeEntry = BSTScatterTableKernel_GetNewEntry_5(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1405ca050* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1405ca050), entry, sizeof(ScatterEntry_1405ca050));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1405ca050

// @f4 0x1405ca1b0
// BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *,Actor *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESN   bstscattertable.h:1058
namespace f4m_1405ca1c0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_1405ca1c0

// @f4 0x1405ca240
// BSTBTreePolicy<BGSCharacterMorph::Group const *,BGSCharacterMorph::Group const *,BSTScrapSet<BGSCharacterMorph::Group const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl<BSTBTreePolicy<BGSChara   bstbtree.h:251
namespace f4m_1405ca250 {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_2(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot(a, b, c, d, false);
}
}   // namespace f4m_1405ca250

// @f4 0x1405ca260
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1058
namespace f4m_1405ca270 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_3(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_2(object);
}
}   // namespace f4m_1405ca270

// @f4 0x1405ca2f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Transform,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1058
namespace f4m_1405ca300 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_4(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_4(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_4(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_4(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_4(object);
}
}   // namespace f4m_1405ca300

// @f4 0x1405ca380
// BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC   bstscattertable.h:1058
namespace f4m_1405ca390 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_5(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_5(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_5(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_5(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_5(table);
    }
}
}   // namespace f4m_1405ca390

// @f4 0x1405ca410
// BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *,BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTabl   bstscattertable.h:1058
namespace f4m_1405ca420 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_6(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_6(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_6(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_6(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_6(table);
    }
}
}   // namespace f4m_1405ca420

// @f4 0x1405ca4a0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,enum BGSCharacterMorph::BODY_MORPH_REGION,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAll   bstscattertable.h:1058
namespace f4m_1405ca4b0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_3(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_7(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_3(table);
    }
}
}   // namespace f4m_1405ca4b0

// @f4 0x1405ca530
// BSVisit::TraverseScenegraphGeometries<<lambda_58b78af59acd90a5181ccb7dfe7458d2> >   bsnodevisitation.h:165
namespace f4m_1405ca540 {
struct Node_1405ca540;
struct Leaf_1405ca540;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1405ca540 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1405ca540* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1405ca540* AsLeaf();
};

struct Node_1405ca540 {
    uint8_t unk00[0x128];
    Object_1405ca540** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int lambda_58b78af5_op_call(void* visitor, Leaf_1405ca540* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries(Object_1405ca540* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1405ca540* leaf = object->AsLeaf()) {
            result = lambda_58b78af5_op_call(visitor, leaf);
        } else if (Node_1405ca540* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1405ca540* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1405ca540

// @f4 0x1405ca5f0
// BSVisit::TraverseScenegraphNodes<<lambda_7ea81543200614987cce10756ce56dcb> >   bsnodevisitation.h:55
namespace f4m_1405ca600 {
// BSVisit_TraverseScenegraphNodes_2: walks a scene graph depth first. Each node is handed to lambda_989850a1_op_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t lambda_989850a1_op_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_2(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = lambda_989850a1_op_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_2(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1405ca600

// @f4 0x1405ca6b0
// BSVisit::TraverseScenegraphNodes<<lambda_989850a1c494a805c3857dcb2d6117ba> >   bsnodevisitation.h:55
namespace f4m_1405ca6c0 {
// BSVisit_TraverseScenegraphNodes_3: walks a scene graph depth first. Each node is handed to lambda_7ea81543_op_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t lambda_7ea81543_op_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_3(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = lambda_7ea81543_op_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_3(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1405ca6c0

// @f4 0x1405ca770
// BSVisit::TraverseScenegraphNodes<<lambda_e90c382f61bdf9ddc6f590bd7b4fb35f> >   bsnodevisitation.h:55
namespace f4m_1405ca780 {
// BSVisit_TraverseScenegraphNodes: walks a scene graph depth first. Each node is handed to lambda_e90c382f_op_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t lambda_e90c382f_op_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = lambda_e90c382f_op_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1405ca780

// @f4 0x1405ca8e0
// BSStreamer::BGSFormStreamer::WriteData<NiPoint3>   bgsformstreamer.h:66
namespace f4m_1405ca8f0 {
extern "C" void BSStreamer_BaseT_op_shift_left(void* self, const float* vec);

extern "C" void BSStreamer_BGSFormStreamer_WriteData(void* self, const float* vec)
{
    float tmp[3];
    tmp[0] = vec[0];
    tmp[1] = vec[1];
    tmp[2] = vec[2];
    BSStreamer_BaseT_op_shift_left(self, tmp);
}
}   // namespace f4m_1405ca8f0

// @f4 0x1405ca960
// BGSObjectInstanceT<TESObjectARMO>::BGSObjectInstanceT<TESObjectARMO>   bgsobjectinstance.h:64
namespace f4m_1405ca970 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void BGSObjectInstance_ctor(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 BGSObjectInstanceT_ctor(unsigned __int64 auiArg0, Arg1* apArg1)
{
	BGSObjectInstance_ctor(auiArg0, apArg1->u0, apArg1->u8);
	return auiArg0;
}
}   // namespace f4m_1405ca970

// @f4 0x1405ca980
// BSScrapArray<BGSHeadPart *>::BSScrapArray<BGSHeadPart *>   bsscraparray.inl:35
namespace f4m_1405ca990 {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    void* field_00;
    void* field_08;
    uint32_t field_10;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* BSScrapArray_ctor(ScrapArray* array, uint32_t capacity)
{
    array->allocator.field_00 = 0;
    array->allocator.field_08 = 0;
    array->allocator.field_10 = 0;
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, capacity, 8);
    return array;
}
}   // namespace f4m_1405ca990

// @f4 0x1405caa20
// BSTArray<float,BSTArrayHeapAllocator>::BSTArray<float,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_1405caa30 {
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* DAT_142c4a948;

struct BSTArray_1400a7ca0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
    void* allocator;
};

extern "C" BSTArray_1400a7ca0* BSTArray_ctor(BSTArray_1400a7ca0* self, uint32_t count)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->size);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &DAT_142c4a948;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(&self->size, &functor, count, 4);
    return self;
}
}   // namespace f4m_1405caa30

// @f4 0x1405caa80
// BSTArray<BGSHeadPart *,BSScrapArrayAllocator>::BSTArray<BGSHeadPart *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1405caa90 {
class BGSHeadPart;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>
class BGSHeadPartPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSHeadPartPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSHeadPartPtrScrapBSTArray* BGSHeadPartPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(BGSHeadPart*));
    return this;
}
}   // namespace f4m_1405caa90

// @f4 0x1405caaf0
// BSTArray<BGSRelationship *,BSTArrayHeapAllocator>::BSTArray<BGSRelationship *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1405cab00 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1405cab00

// @f4 0x1405cab10
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1405cab20 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1405cab20

// @f4 0x1405cab30
// BSTArray<TESBoundObject *,BSTArrayHeapAllocator>::BSTArray<TESBoundObject *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1405cab40 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1405cab40

// @f4 0x1405cab50
// BSTArray<CREATURE_SOUND,BSTArrayHeapAllocator>::BSTArray<CREATURE_SOUND,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1405cab60 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1405cab60

// @f4 0x1405cabd0
// BSTBTree<BGSCharacterMorph::Group const *,BGSCharacterMorph::Group const *,BSTScrapSet<BGSCharacterMorph::Group const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<BGSCharacterMorph::Group const   bstbtree.h:1212
namespace f4m_1405cabe0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1405cabe0

// @f4 0x1405cac20
// BSTBTreePolicy<BGSCharacterMorph::Group const *,BGSCharacterMorph::Group const *,BSTScrapSet<BGSCharacterMorph::Group const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<BGSCharacterMorph:   bstbtree.h:212
namespace f4m_1405cac30 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1405cac30

// @f4 0x1405cae40
// BSTHashMapBase<BSTHashMapTraits<BGSCharacterMorph::Group const *,BGSCharacterMorph::Group const *,BSTBTreePolicy<BGSCharacterMorph::Group const *,BGSCharacterMorph::Group const *,BSTScrapSet<BGSCharac   bsthashmap.h:151
namespace f4m_1405cae50 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1405cae50

// @f4 0x1405caf10
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>::BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>   bstobjectarena.h:145
namespace f4m_1405caf20 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1405caf20

// @f4 0x1405cb180
// BSTScatterTableDefaultKVStorage<BSFixedString,enum BGSCharacterMorph::BODY_MORPH_REGION>::BSTScatterTableDefaultKVStorage<BSFixedString,enum BGSCharacterMorph::BODY_MORPH_REGION>   bstscattertable.h:1611
namespace f4m_1405cb190 {
extern void* BSFixedString_ctor_2(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8(uint8_t* fields, const uintptr_t* name, const uint32_t* metadata) {
    BSFixedString_ctor_2(fields, name);
    *reinterpret_cast<uint32_t*>(fields + 8) = *metadata;
    return fields;
}
}   // namespace f4m_1405cb190

// @f4 0x1405cb280
// BSTScatterTableEntry<BSFixedString,enum BGSCharacterMorph::BODY_MORPH_REGION,BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry<BSFixedString,enum BGSCharacterMorph::BODY_MORPH_REGION,BSTScatterTa   bstscattertable.h:70
namespace f4m_1405cb290 {
extern void* BSFixedString_ctor_2(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8WithOwner(uint8_t* fields, const void* owner, const uintptr_t* name, const uint32_t* metadata) {
    BSFixedString_ctor_2(fields, name);
    *reinterpret_cast<uint32_t*>(fields + 8) = *metadata;
    *reinterpret_cast<const void**>(fields + 16) = owner;
    return fields;
}
}   // namespace f4m_1405cb290

// @f4 0x1405cb3e0
// BSTScrapSet<BGSCharacterMorph::Group const *>::BSTScrapSet<BGSCharacterMorph::Group const *>   bstscrapset.h:48
namespace f4m_1405cb3f0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_1405cb3f0

// @f4 0x1405cb440
// ConcreteBoundObjectFormFactory<TESNPC,45,13,0>::ConcreteBoundObjectFormFactory<TESNPC,45,13,0>   tesobject.h:147
namespace f4m_1405cb450 {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char DAT_142cbab58[];
extern unsigned char DAT_142cbabf8[];

uint64_t ConcreteBoundObjectFormFactory_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cbab58);
    IFormFactory_RegisterFormFactory(0x2d, arg1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cbabf8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg3;
    return arg1;
}
}   // namespace f4m_1405cb450

// @f4 0x1405cb490
// ConcreteFormFactory<TESNPC,45>::ConcreteFormFactory<TESNPC,45>   tesform.h:206
namespace f4m_1405cb4a0 {
class TESForm;
class TESNPC;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESNPC, 45>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(45, this);
}
}   // namespace f4m_1405cb4a0

// @f4 0x1405cb5f0
// BSTransformExtra::BSTransformExtra   bstransformextra.h:35
namespace f4m_1405cb600 {
// src: RTTI BSTransformExtra; reasoned initialization of the named extra data.
extern const char BSTransformExtra_TagS[];
extern uint8_t    DAT_142cba5f8[];  // ??_7BSTransformExtra@@6B@

void NiExtraData_ctor(void* self, const char* name);

struct BSTransformExtra
{
    uint64_t vptr;          // 0x00
    char     pad[0x54];     // 0x08 .. 0x5b
    float    defaultValue;  // 0x5c
};

BSTransformExtra* BSTransformExtra_ctor(BSTransformExtra* self)
{
    float* tail = &self->defaultValue;
    NiExtraData_ctor(self, BSTransformExtra_TagS);
    self->vptr = (uint64_t)DAT_142cba5f8;
    *tail = 1.0f;
    return self;
}
}   // namespace f4m_1405cb600

// @f4 0x1405cb660
// CreatureSounds::CreatureSounds   creaturesounds.h:46
namespace f4m_1405cb670 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned char u18;
};
void BSTArrayHeapAllocator_ctor(Object* apThis);
void BSTArrayBase_ctor(void* apThis);

Object* CreatureSounds_ctor(Object* apThis)
{
	BSTArrayHeapAllocator_ctor(apThis);
	BSTArrayBase_ctor(&apThis->k10);
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_1405cb670

// @f4 0x1405cb690
// BGSCharacterTint::Entries::Entries   bgscharactertint.h:57
namespace f4m_1405cb6a0 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

void BSTArrayHeapAllocator_ctor();
void BSTArrayBase_ctor(void*);
void BSTArray_SetSize_3(Object*, unsigned int);

Object* BGSCharacterTint_Entries_ctor(Object* apThis, unsigned int auiArg1)
{
	BSTArrayHeapAllocator_ctor();
	BSTArrayBase_ctor(&apThis->k10);
	BSTArray_SetSize_3(apThis, (unsigned int)auiArg1);
	return apThis;
}
}   // namespace f4m_1405cb6a0

// @f4 0x1405cbaa0
// BSSimpleList<TESNPC *>::~BSSimpleList<TESNPC *>   bssimplelist.inl:40
namespace f4m_1405cbab0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_dtor(node);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_1405cbab0

// @f4 0x1405cbb40
// BSTArray<BGSRelationship *,BSTArrayHeapAllocator>::~BSTArray<BGSRelationship *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1405cbb50 {
struct BGSRelationship;  // BGSRelationship
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSRelationship*, BSTArrayHeapAllocator>
struct BGSRelationshipPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSRelationshipPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1405cbb50

// @f4 0x1405cbb80
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::~BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1405cbb90 {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterTint_EntryPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1405cbb90

// @f4 0x1405cbbc0
// BSTArray<TESBoundObject *,BSTArrayHeapAllocator>::~BSTArray<TESBoundObject *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1405cbbd0 {
struct TESBoundObject;  // TESBoundObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESBoundObject*, BSTArrayHeapAllocator>
struct TESBoundObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESBoundObjectPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1405cbbd0

// @f4 0x1405cbc00
// BSTArray<CREATURE_SOUND,BSTArrayHeapAllocator>::~BSTArray<CREATURE_SOUND,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1405cbc10 {
struct CREATURE_SOUND;  // CREATURE_SOUND
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CREATURE_SOUND, BSTArrayHeapAllocator>
struct CREATURE_SOUNDArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CREATURE_SOUNDArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1405cbc10

// @f4 0x1405cbcb0
// BSTBTreePolicy<BGSCharacterMorph::Group const *,BGSCharacterMorph::Group const *,BSTScrapSet<BGSCharacterMorph::Group const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::~BSTBTreePolicy<BGSCharacterMorph   bstbtree.h:237
namespace f4m_1405cbcc0 {
struct Node_1405cbcc0 {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node_1405cbcc0* next;
    };
    uint32_t count;
};

struct Tree_1405cbcc0;
extern "C" void BSTBTreePolicy_ClearNode(Tree_1405cbcc0* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree_1405cbcc0* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree_1405cbcc0* self);

struct Tree_1405cbcc0 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_1405cbcc0* root;
    Node_1405cbcc0* freeList;

    void BSTBTreePolicy_dtor();
};

void Tree_1405cbcc0::BSTBTreePolicy_dtor() {
    Node_1405cbcc0* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_1405cbcc0* cur = freeList; cur != nullptr; ) {
        Node_1405cbcc0* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1405cbcc0

// @f4 0x1405cbeb0
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>::~BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>   bstobjectarena.h:149
namespace f4m_1405cbec0 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Page_1405cbec0 {
    uint64_t items[6];
    Page_1405cbec0* next;
};

struct ChunkQueue_1405cbec0 {
    uint64_t unk00;
    Page_1405cbec0* head;
    Page_1405cbec0** tailNext;
    Page_1405cbec0* tail;
    Page_1405cbec0* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;

    void PopFrontPage(Page_1405cbec0* cur, Page_1405cbec0* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue_1405cbec0();
};

// Drains remaining uint64 items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_1405cbec0::~ChunkQueue_1405cbec0() {
    while (count != 0) {
        Page_1405cbec0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[6]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_1405cbec0* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace f4m_1405cbec0

// @f4 0x1405cc020
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1024
namespace f4m_1405cc030 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSTScatterTableKernel_NoOpFunctor_3(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSTScatterTableBase_dtor(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_3(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace f4m_1405cc030

// @f4 0x1405cc0e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Transform,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1024
namespace f4m_1405cc0f0 {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void BSTScatterTableBase_dtor_2(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 40)) {
                BSTScatterTableKernel_NoOpFunctor(entries, entries + 4);
                *reinterpret_cast<void**>(entries + 40) = nullptr;
            }
            entries += 48;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_1405cc0f0

// @f4 0x1405cc1a0
// BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC   bstscattertable.h:1024
namespace f4m_1405cc1b0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TableEntry
{
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor_4(uint64_t* key, uint64_t* value);

struct EntryTable
{
    uint32_t growth;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;

    void BSTScatterTableBase_dtor_3();
};

void EntryTable::BSTScatterTableBase_dtor_3()
{
    TableEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_4(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        TableEntry* storage = entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
        capacity = 0;
        freeCount = 0;
        entries = 0;
        freeHint = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
        freeHint = 0;
    }
}
}   // namespace f4m_1405cc1b0

// @f4 0x1405cc260
// BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *,BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTabl   bstscattertable.h:1024
namespace f4m_1405cc270 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_5(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_4(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_5(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_1405cc270

// @f4 0x1405cc320
// BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *,Actor *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESN   bstscattertable.h:1024
namespace f4m_1405cc330 {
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

// Hash map bucket: key, value, then the chain link (null when the bucket is free).
struct MapEntry
{
    uint64_t key;
    uint64_t value;   // 0x08
    MapEntry* next;   // 0x10
};

void BSTScatterTableKernel_NoOpFunctor_6(MapEntry* keySlot, uint64_t* valueSlot);

// Hash map (BSTHashMap layout) whose entries are released and freed here.
struct OwnedMap
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint32_t freeCount;  // 0x08
    uint32_t good;       // 0x0c
    MapEntry* sentinel;  // 0x10
    uint64_t allocator;  // 0x18
    MapEntry* entries;   // 0x20

    void BSTScatterTableBase_dtor_5();
};

// Destroys every used entry, frees the entry block and resets the map to empty.
void OwnedMap::BSTScatterTableBase_dtor_5()
{
    if (entries)
    {
        MapEntry* entry = entries;
        for (uint32_t count = capacity; count != 0;)
        {
            --count;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_6(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        GameHeapFree(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
        good = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
        good = 0;
    }
}
}   // namespace f4m_1405cc330

// @f4 0x1405cc3e0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,enum BGSCharacterMorph::BODY_MORPH_REGION,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAll   bstscattertable.h:1024
namespace f4m_1405cc3f0 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_7(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_6(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_7(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_1405cc3f0

// @f4 0x1405cc620
// ConcreteFormFactory<TESNPC,45>::~ConcreteFormFactory<TESNPC,45>   tesform.h:207
namespace f4m_1405cc630 {
class TESForm;
class TESNPC;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESNPC, 45>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(45);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1405cc630

// @f4 0x1405cc6b0
// CreatureSounds::~CreatureSounds
namespace f4m_1405cc6c0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CreatureSounds_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_1405cc6c0

// @f4 0x1405cc6f0
// BGSCharacterTint::Entries::~Entries   bgscharactertint.h:58
namespace f4m_1405cc700 {
uint64_t BGSCharacterTint_Entries_Clear();
uint64_t BSTArrayBase_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_Deallocate(uint64_t);

uint64_t BGSCharacterTint_Entries_dtor(uint64_t arg1)
{
    BGSCharacterTint_Entries_Clear();
    const uint64_t value141 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value141 == 0)) {
        BSTArrayHeapAllocator_Deallocate(arg1);
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    }
    BSTArrayBase_dtor(arg1 + 0x10);
    return BSTArrayHeapAllocator_dtor(arg1);
}
}   // namespace f4m_1405cc700

// @f4 0x1405cc750
// TESNPC::InstanceData::~InstanceData   tesnpc.h:230
namespace f4m_1405cc760 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t DAT_142cb9d48[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void TBO_InstanceData_dtor(uint64_t);
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);

void TESNPC_InstanceData_dtor(uint64_t *argument1)
{
  int64_t *value1;
  uint64_t *value2;

  value1 = (int64_t *)argument1[2];
  *argument1 = reinterpret_cast<uint64_t>(DAT_142cb9d48);
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    BSTArrayBase_dtor((uint64_t)(value1 + 2));
    BSTArrayHeapAllocator_dtor((uint64_t)(value1));
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
    }
    MemoryManager_Deallocate((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
  }
  value1 = (int64_t *)argument1[3];
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    BSTArrayBase_dtor((uint64_t)(value1 + 2));
    BSTArrayHeapAllocator_dtor((uint64_t)(value1));
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
    }
    MemoryManager_Deallocate((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
  }
  value1 = (int64_t *)argument1[4];
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    BSTArrayBase_dtor((uint64_t)(value1 + 2));
    BSTArrayHeapAllocator_dtor((uint64_t)(value1));
    if (DAT_1438cce00 != 2) {
      MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
    }
    MemoryManager_Deallocate((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
  }
  value2 = (uint64_t *)argument1[5];
  if (value2 != (uint64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)*value2))((uint64_t)(value2), (uint64_t)(1));
  }
  argument1[5] = 0;
  TBO_InstanceData_dtor((uint64_t)(argument1));
  return;
}
}   // namespace f4m_1405cc760

// @f4 0x1405cc8c0
// TESActorBase::~TESActorBase
namespace f4m_1405cc8d0 {
extern "C" void BGSPropertySheet_dtor(void* self);
extern "C" void BGSPerkRankArray_dtor(void* self);
extern "C" void BGSAttackDataForm_dtor(void* self);
extern "C" void BGSKeywordForm_dtor(void* self);
extern "C" void BGSDestructibleObjectForm_dtor(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void TESAIForm_dtor(void* self);
extern "C" void TESSpellList_dtor(void* self);
extern "C" void TESContainer_dtor(void* self);
extern "C" void TESActorBaseData_dtor(void* self);
extern "C" void TESBoundAnimObject_dtor(void* self);
extern "C" uint8_t DAT_142c4bf38[];
extern "C" uint8_t DAT_142c87a38[];

struct Cls_1405cc8d0 {
    uint8_t unk00[0x68];
    uint8_t unk68[0x60];
    uint8_t unk_c8[0x08];
    uint8_t unk_d0[0x18];
    uint8_t unk_e8[0x10];
    uint8_t unk_f8[0x28];
    uint8_t unk_120[0x08];
    uint8_t unk_128[0x08];
    uint8_t unk_130[0x08];
    uint8_t unk_138[0x10];
    uint8_t unk_148[0x10];
    uint8_t unk_158[0x20];
    uint8_t unk_178[0x10];
    uint8_t unk_188[0x18];
    uint8_t unk_1a0[0x08];
};

extern "C" void TESActorBase_dtor(Cls_1405cc8d0* self)
{
    void* vftable = DAT_142c4bf38;
    BGSPropertySheet_dtor(&self->unk_1a0);
    BGSPerkRankArray_dtor(&self->unk_188);
    BGSAttackDataForm_dtor(&self->unk_178);
    BGSKeywordForm_dtor(&self->unk_158);
    *reinterpret_cast<void**>(&self->unk_148) = vftable;
    BGSDestructibleObjectForm_dtor(&self->unk_138);
    *reinterpret_cast<void**>(&self->unk_130) = DAT_142c87a38;
    BSFixedStringCS_dtor(&self->unk_128);
    *reinterpret_cast<void**>(&self->unk_120) = vftable;
    TESAIForm_dtor(&self->unk_f8);
    TESSpellList_dtor(&self->unk_e8);
    TESContainer_dtor(&self->unk_d0);
    TESActorBaseData_dtor(&self->unk68);
    TESBoundAnimObject_dtor(self);
}
}   // namespace f4m_1405cc8d0

// @f4 0x1405cc9e0
// TESNPC::InstanceData::operator=   tesnpc.h:237
namespace f4m_1405cc9f0 {
class MemoryManager;
uint8_t * TESNPC_InstanceData_op_assign(uint8_t *self,uint8_t *a1);
class MemoryManager {
    friend uint8_t * TESNPC_InstanceData_op_assign(uint8_t *self,uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
uint64_t BGSKeywordForm_ctor(uint8_t *);
bool BSTArray_CopyTo_3(uint8_t *, uint8_t *);
bool BSTArray_CopyTo_4(uint8_t *, uint8_t *);
bool BSTArray_CopyTo_2(uint8_t *, uint8_t *);

uint8_t BSTArrayBase_ctor(uint8_t *);
void BSTArrayBase_dtor(uint8_t *);
uint8_t BSTArrayHeapAllocator_ctor(uint8_t *);
void BSTArrayHeapAllocator_Deallocate(uint8_t *);
void BSTArrayHeapAllocator_dtor(uint8_t *);

uint8_t * TESNPC_InstanceData_op_assign(uint8_t *self,uint8_t *a1)
{
    uint8_t *v1;
    uint8_t *v2;
    uint8_t *this_00;
    uint8_t *v3;

    if (!((*(int64_t *)(a1 + 0x10) == 0) || ((uint32_t)*(int *)(*(int64_t *)(a1 + 0x10) + 0x10) <= 0))) {
        if (*(int64_t *)(self + 0x10) == 0) {
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            v1 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x18, 0, false)));
            if (v1 != (uint8_t *)0x0) {
                BSTArrayHeapAllocator_ctor(v1);
                BSTArrayBase_ctor((uint8_t *)(v1 + 0x10));
                v3 = v1;
            }
            else {
                v3 = (uint8_t *)0x0;
            }
            *(uint8_t **)(self + 0x10) = v3;
        }
        BSTArray_CopyTo_2 (*(uint8_t **)(a1 + 0x10), *(uint8_t **)(self + 0x10));
    }
    else {
        v3 = *(uint8_t **)(self + 0x10);
        if (v3 != (uint8_t *)0x0) {
            if (*(int64_t *)v3 != 0) {
                BSTArrayHeapAllocator_Deallocate(v3);
                *(uint32_t *)(v3 + 0x10) = 0;
            }
            BSTArrayBase_dtor((uint8_t *)(v3 + 0x10));
            BSTArrayHeapAllocator_dtor(v3);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v3), false);
        }
        *(uint64_t *)(self + 0x10) = 0;
    }
    v3 = (uint8_t *)0x0;
    if (!((*(int64_t *)(a1 + 0x18) == 0) || ((uint32_t)*(int *)(*(int64_t *)(a1 + 0x18) + 0x10) <= 0))) {
        if (*(int64_t *)(self + 0x18) == 0) {
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            v2 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x18, 0, false)));
            if (v2 != (uint8_t *)0x0) {
                BSTArrayHeapAllocator_ctor(v2);
                BSTArrayBase_ctor((uint8_t *)(v2 + 0x10));
                v1 = v2;
            }
            else {
                v1 = (uint8_t *)0x0;
            }
            *(uint8_t **)(self + 0x18) = v1;
        }
        BSTArray_CopyTo_4 (*(uint8_t **)(a1 + 0x18), *(uint8_t **)(self + 0x18));
    }
    else {
        v1 = *(uint8_t **)(self + 0x18);
        if (v1 != (uint8_t *)0x0) {
            if (*(int64_t *)v1 != 0) {
                BSTArrayHeapAllocator_Deallocate(v1);
                *(uint32_t *)(v1 + 0x10) = 0;
            }
            BSTArrayBase_dtor((uint8_t *)(v1 + 0x10));
            BSTArrayHeapAllocator_dtor(v1);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v1), false);
        }
        *(uint64_t *)(self + 0x18) = 0;
    }
    if (!((*(int64_t *)(a1 + 0x20) == 0) || ((uint32_t)*(int *)(*(int64_t *)(a1 + 0x20) + 0x10) <= 0))) {
        if (*(int64_t *)(self + 0x20) == 0) {
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            v2 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x18, 0, false)));
            if (v2 != (uint8_t *)0x0) {
                BSTArrayHeapAllocator_ctor(v2);
                BSTArrayBase_ctor((uint8_t *)(v2 + 0x10));
                v1 = v2;
            }
            else {
                v1 = (uint8_t *)0x0;
            }
            *(uint8_t **)(self + 0x20) = v1;
        }
        BSTArray_CopyTo_3 (*(uint8_t **)(a1 + 0x20), *(uint8_t **)(self + 0x20));
    }
    else {
        v1 = *(uint8_t **)(self + 0x20);
        if (v1 != (uint8_t *)0x0) {
            if (*(int64_t *)v1 != 0) {
                BSTArrayHeapAllocator_Deallocate(v1);
                *(uint32_t *)(v1 + 0x10) = 0;
            }
            BSTArrayBase_dtor((uint8_t *)(v1 + 0x10));
            BSTArrayHeapAllocator_dtor(v1);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(v1), false);
        }
        *(uint64_t *)(self + 0x20) = 0;
    }
    if (!((*(int64_t *)(a1 + 0x28) == 0) || (*(int *)(*(int64_t *)(a1 + 0x28) + 0x18) == 0))) {
        if (*(int64_t *)(self + 0x28) == 0) {
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x20, 0, false)));
            if (this_00 != (uint8_t *)0x0) {
                v3 = (uint8_t *)BGSKeywordForm_ctor(this_00);
            }
            *(uint8_t **)(self + 0x28) = v3;
        }
        (*(void (**)(int64_t *, uint64_t))(**(int64_t **)(self + 0x28) + 0x30))(*(int64_t **)(self + 0x28),*(uint64_t *)(a1 + 0x28));
    }
    else {
        (*(void (**)(uint8_t *))(*(int64_t *)self + 0x10))(self);
    }
    *(uint16_t *)(self + 0x34) = *(uint16_t *)(a1 + 0x34);
    return self;
}
}   // namespace f4m_1405cc9f0

// @f4 0x1405ccdb0
// BGSMod::Property::Bridge<TESNPC::InstanceData>::Entry::operator==   bgsmod_bridge.h:326
namespace f4m_1405ccdc0 {
extern int (__cdecl *imp_stricmp)(const char*, const char*);

struct Named_1405ccdc0
{
    char pad00[0x10];
    const char* name;       // 0x10

    uint8_t Bridge_Entry_op_equals(const char* other);
};

static inline int Equals_1405ccdc0(const char* a, const char* b)
{
    if (a && b)
        return imp_stricmp(a, b) == 0;
    return 0;
}

uint8_t Named_1405ccdc0::Bridge_Entry_op_equals(const char* other)
{
    return Equals_1405ccdc0(name, other);
}
}   // namespace f4m_1405ccdc0

// @f4 0x1405cd0c0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,float,BSTDefaultScatterTable<unsigned int,float> > >::CopyKV<BSTHashMapTraits<unsigned int,float,BSTDefaultScatterTable<unsigned int,float> > >::operator()   bsthashmap.h:435
namespace f4m_1405cd0d0 {
void BSTScatterTableBase_SetAtImpl(void*);

int BSTHashMapBase_CopyKV_op_call(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl(v1);
    return 1;
}
}   // namespace f4m_1405cd0d0

// @f4 0x1405cd0e0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BGSCharacterMorph::Transform,BSTDefaultScatterTable<unsigned int,BGSCharacterMorph::Transform> > >::CopyKV<BSTHashMapTraits<unsigned int,BGSCharacterMorph:   bsthashmap.h:435
namespace f4m_1405cd0f0 {
void BSTScatterTableBase_SetAtImpl_8(void*);

int BSTHashMapBase_CopyKV_op_call_2(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_8(v1);
    return 1;
}
}   // namespace f4m_1405cd0f0

// @f4 0x1405cd100
// TESForm::DefaultFormIDResolver<BGSHeadPart>::operator()   tesform.h:1147
namespace f4m_1405cd110 {
// src: RTTI
class BGSHeadPart : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSHeadPart.
BGSHeadPart* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSHeadPart*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1405cd110

// @f4 0x1405cd130
// TESForm::DefaultFormIDResolver<TESFurniture>::operator()   tesform.h:1147
namespace f4m_1405cd140 {
// src: RTTI
class TESFurniture : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESFurniture.
TESFurniture* TESForm_DefaultFormIDResolver_op_call_2(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESFurniture*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1405cd140

// @f4 0x1405cd160
// `anonymous namespace'::AddNpcsToListFunctor::operator()   tesnpc.cpp:1599
namespace f4m_1405cd170 {
enum SEX
{
    SEX_MALE,
    SEX_FEMALE
};

class TESNPC {
public:
    SEX GetSex();
};

class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

extern void* pPlayer;

static inline void AddItem(ScrapArray* arr, TESNPC* npc)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(arr);
    uint32_t index = arr->AddUninitialized(functor, arr->capacity, 8);
    if (index != 0xffffffff) {
        TESNPC** slot = (TESNPC**)((uint8_t*)arr->data + (uint64_t)index * 8);
        if (slot) {
            *slot = npc;
        }
    }
}

class Collector {
public:
    void* race;
    SEX sex;
    bool needFlag;
    ScrapArray* out;

    int AddNpcsToListFunctor_op_call(TESNPC* npc);
};

int Collector::AddNpcsToListFunctor_op_call(TESNPC* npc)
{
    if (*(void**)((uint8_t*)npc + 0x1b8) == race && npc->GetSex() == sex) {
        if (!needFlag || ((uint8_t)(*(uint32_t*)((uint8_t*)npc + 0x70) >> 2) & 1)) {
            if (npc != *(TESNPC**)((uint8_t*)pPlayer + 0xe0)) {
                AddItem(out, npc);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1405cd170

// @f4 0x1405cd270
// BGSMod::Property::Bridge<TESNPC::InstanceData>::Entry::operator()   bgsmod_bridge.h:298
namespace f4m_1405cd280 {
extern "C" void Bridge_Entry_op_call(void* self, void* a2, void* a3, void* a4, uint8_t a5)
{
    typedef void (*TargetFn)(void*, void*, void*, uint8_t);
    TargetFn fn = *reinterpret_cast<TargetFn*>(self);
    if (fn != nullptr) {
        fn(a2, a3, a4, a5);
    }
}
}   // namespace f4m_1405cd280

// @f4 0x1405cd310
// FindMinMaxRelationships::operator()   tesnpc.cpp:5665
namespace f4m_1405cd320 {
extern "C" int BGSRelationship_GetRelationshipLevel(void* self);
extern "C" int BGSRelationship_GetRelationshipValue(int value);

struct Cls_1405cd320 {
    void* ptr00;
    int maxValue;
    uint32_t pad0c;
    void* ptr10;
    int minValue;
};

extern "C" int FindMinMaxRelationships_op_call(Cls_1405cd320* self, void* obj)
{
    if (obj != nullptr) {
        int value = BGSRelationship_GetRelationshipValue(BGSRelationship_GetRelationshipLevel(obj));
        if (value > self->maxValue) {
            self->maxValue = value;
            self->ptr00 = obj;
        }
        if (value < self->minValue) {
            self->minValue = value;
            self->ptr10 = obj;
        }
    }
    return 1;
}
}   // namespace f4m_1405cd320

// @f4 0x1405cd360
// `anonymous namespace'::FindPackageFunctor::operator()   tesnpc.cpp:848
namespace f4m_1405cd370 {
extern "C" bool TESPackage_QualifyAsCurrentPackage(void* self, void* arg);

struct FUN_1405cd370_Struct {
    void* unk00;
    void* unk08;
};

extern "C" int FindPackageFunctor_op_call(FUN_1405cd370_Struct* self, void* ptr)
{
    if (ptr != nullptr) {
        if (TESPackage_QualifyAsCurrentPackage(ptr, self->unk08)) {
            self->unk00 = ptr;
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1405cd370

// @f4 0x1405cd3b0
// MakeFriendanEnemyofPlayerfunctor::operator()   tesnpc.cpp:5736
namespace f4m_1405cd3c0 {
extern "C" int BGSRelationship_GetRelationshipLevel(void* self);
extern "C" void* Actor_GetNPC(void* self);
extern "C" void BGSRelationship_SetRelationshipLevel(void* self, void* a, int b);
extern "C" void* pPlayer;

extern "C" int MakeFriendanEnemyofPlayerfunctor_op_call(void* self, void* obj)
{
    if (obj != nullptr) {
        if (BGSRelationship_GetRelationshipLevel(obj) <= 3) {
            void* global = pPlayer;
            void* field = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x28);
            void* result = Actor_GetNPC(global);
            BGSRelationship_SetRelationshipLevel(field, result, 6);
        }
    }
    return 1;
}
}   // namespace f4m_1405cd3c0

// @f4 0x1405cd400
// TESNPCHelper::MergeHeadPartsFunctor::operator()   tesnpc.h:836
namespace f4m_1405cd410 {
bool IsSelectedValue(int value);

class BSScrapArrayOfPointers_1405c4410
{
public:
    uint32_t AddUnique(void* const& item);
};

struct Part_1405cd410
{
    char pad00[0x74];
    int index;              // 0x74
    void** children;        // 0x78
    char pad80[8];
    uint32_t childCount;    // 0x88

    void** begin() const { return childCount == 0 ? 0 : children; }
    void** end() const { return childCount == 0 ? 0 : children + childCount; }
};

struct Collector_1405cd410
{
    BSScrapArrayOfPointers_1405c4410* array;    // 0x00
    uint32_t* usedFlags;                        // 0x08

    int TESNPCHelper_MergeHeadPartsFunctor_op_call(void* apPart);
};

int Collector_1405cd410::TESNPCHelper_MergeHeadPartsFunctor_op_call(void* apPart)
{
    Part_1405cd410* part = (Part_1405cd410*)apPart;
    if (part)
    {
        bool used = (*usedFlags & (1 << part->index)) != 0;
        bool unselected = !IsSelectedValue(part->index);
        if (!used || unselected)
        {
            array->AddUnique(apPart);
            *usedFlags |= 1 << part->index;
            Collector_1405cd410 child = *this;
            void** it = part->begin();
            void** last = part->end();
            for (; it != last; ++it)
            {
                if (child.TESNPCHelper_MergeHeadPartsFunctor_op_call(*it) != 1)
                    break;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1405cd410

// @f4 0x1405cd500
// `anonymous namespace'::RemovePartsFromList::operator()   tesnpc.cpp:4499
namespace f4m_1405cd510 {
class BGSHeadPart;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* GetData() const { return static_cast<T*>(this->data); }

    uint32_t Find(const T& aItem) const
    {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiFound == 0xFFFFFFFF; ++i)
            if (GetData()[i] == aItem) uiFound = i;
        return uiFound;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        uint32_t uiAfter = size - auiIndex - auiCount;
        uint32_t uiMove = uiAfter < auiCount ? uiAfter : auiCount;
        MoveItems(GetData(), auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }
};

namespace
{
    // Removes each visited head part from a scrap list; stops and records a failure when one is missing.
    struct RemovePartsFromList
    {
        BSTArray<BGSHeadPart*, BSScrapArrayAllocator>* pList;
        bool bFailed;

        BSContainer::ForEachResult operator()(BGSHeadPart* apPart);
    };

    // src: PC_PDB_2019 0x1405cd510
    BSContainer::ForEachResult RemovePartsFromList::operator()(BGSHeadPart* apPart)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (apPart)
        {
            uint32_t uiIndex = pList->Find(apPart);
            if (uiIndex == 0xFFFFFFFF)
            {
                bFailed = true;
                eResult = BSContainer::Stop;
            }
            else
                pList->Remove(uiIndex);
        }
        return eResult;
    }
}
}   // namespace f4m_1405cd510

// @f4 0x1405cd740
// BSSimpleList<TESNPC *>::`scalar deleting destructor'
namespace f4m_1405cd750 {
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1405cd750 {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls1405cd750* BSSimpleList_scalar_deleting_destructor(int flags);
};

Cls1405cd750* Cls1405cd750::BSSimpleList_scalar_deleting_destructor(int flags)
{
    BSSimpleList_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1405cd750

// @f4 0x1405cd7a0
// BSTArray<float,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_1405cd7b0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405cd7b0

// @f4 0x1405cd820
// BSTArray<BGSHeadPart *,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_1405cd830 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor_3(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405cd830

// @f4 0x1405cd8a0
// BSTArray<BGSRelationship *,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_1405cd8b0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor_2(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405cd8b0

// @f4 0x1405cd920
// BSTArray<TESBoundObject *,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_1405cd930 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor_4(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405cd930

// @f4 0x1405cd9a0
// BSTEventSink<MenuOpenCloseEvent>::`scalar deleting destructor'
namespace f4m_1405cd9b0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb9d28;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb9d28;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1405cd9b0

// @f4 0x1405cd9f0
// BSTHashMap<unsigned int,float,BSTDefaultScatterTable>::`scalar deleting destructor'
namespace f4m_1405cda00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor(void*, int);

void* BSTHashMap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_1405cda00

// @f4 0x1405cda50
// BSTHashMap<unsigned int,BGSCharacterMorph::Transform,BSTDefaultScatterTable>::`scalar deleting destructor'
namespace f4m_1405cda60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_2(void*, int);

void* BSTHashMap_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_2((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_1405cda60

// @f4 0x1405cdab0
// BSTScatterTableEntry<unsigned int,float,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1405cdac0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1405cdac0

// @f4 0x1405cdb00
// BSTScatterTableEntry<unsigned int,BGSCharacterMorph::Transform,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1405cdb10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    self[5] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1405cdb10

// @f4 0x1405cdb50
// BSTScatterTableEntry<TESNPC const *,float,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1405cdb60 {
struct MemoryManager;
struct Stream;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct StreamBinding
{
    virtual ~StreamBinding();
    Stream* source;
    Stream* boundStream;

    StreamBinding* BSTScatterTableEntry_scalar_deleting_destructor_3(uint32_t destructionFlags);
};

StreamBinding* StreamBinding::BSTScatterTableEntry_scalar_deleting_destructor_3(uint32_t destructionFlags)
{
    boundStream = 0;
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1405cdb60

// @f4 0x1405cdba0
// BSTScatterTableEntry<TESNPC const *,BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1405cdbb0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_4(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1405cdbb0

// @f4 0x1405cdbf0
// BSTScatterTableEntry<TESNPC const *,Actor *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1405cdc00 {
struct MemoryManager;
struct Stream;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct StreamBinding
{
    virtual ~StreamBinding();
    Stream* source;
    Stream* boundStream;

    StreamBinding* BSTScatterTableEntry_scalar_deleting_destructor_5(uint32_t destructionFlags);
};

StreamBinding* StreamBinding::BSTScatterTableEntry_scalar_deleting_destructor_5(uint32_t destructionFlags)
{
    boundStream = 0;
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1405cdc00

// @f4 0x1405cdc40
// BSTScatterTableEntry<BSFixedString,enum BGSCharacterMorph::BODY_MORPH_REGION,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_1405cdc50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_destructor_6(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace f4m_1405cdc50

// @f4 0x1405cdca0
// ConcreteBoundObjectFormFactory<TESNPC,45,13,0>::`scalar deleting destructor'
namespace f4m_1405cdcb0 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142cbab58[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteBoundObjectFormFactoryOfTESNPC; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteBoundObjectFormFactoryOfTESNPC(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cbab58;
    IFormFactory_UnregisterFormFactory(45);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405cdcb0

// @f4 0x1405cdd10
// ConcreteFormFactory<TESNPC,45>::`scalar deleting destructor'
namespace f4m_1405cdd20 {
extern const void* DAT_142cbab58[];
extern unsigned int DAT_1438cce00;
extern unsigned char DAT_1438cc980;
extern void IFormFactory_UnregisterFormFactory(unsigned char type);
extern void IFormFactory_dtor(void* factory);
extern void MemoryManager_UpdateInitState(void*, unsigned int*);
extern void MemoryManager_Deallocate(void*, void*, bool);
// src: RTTI ConcreteFormFactory<TESNPC,45>; reasoned deleting destructor name.
void* DeleteTESNPCFormFactory(void* factory, unsigned int flags)
{
    *static_cast<const void**>(factory) = DAT_142cbab58;
    IFormFactory_UnregisterFormFactory(45);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_1405cdd20

// @f4 0x1405cdd80
// ConcreteObjectFormFactory<TESNPC,45,13,0>::`scalar deleting destructor'
namespace f4m_1405cdd90 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142cbab58[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESNPC; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESNPC(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142cbab58;
    IFormFactory_UnregisterFormFactory(45);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1405cdd90

// @f4 0x1405cddf0
// BSTransformExtra::`scalar deleting destructor'
namespace f4m_1405cde00 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void NiExtraData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSTransformExtra_scalar_deleting_destructor(void* object, uint32_t flags)
{
    NiExtraData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405cde00

// @f4 0x1405cde50
// CreatureSounds::`scalar deleting destructor'
namespace f4m_1405cde60 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* CreatureSounds_scalar_deleting_destructor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405cde60

// @f4 0x1405cded0
// BGSCharacterTint::Entries::`scalar deleting destructor'
namespace f4m_1405cdee0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BGSCharacterTint_Entries_Clear(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void* BGSCharacterTint_Entries_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BGSCharacterTint_Entries_Clear(apArg1, apArg2);
    if (apArg1->m0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(apArg1);
        apArg1->m10 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m10);
    BSTArrayHeapAllocator_dtor(apArg1);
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
}   // namespace f4m_1405cdee0

// @f4 0x1405cdf50
// BSTScrapSet<BGSCharacterMorph::Group const *>::Entry::`scalar deleting destructor'
namespace f4m_1405cdf60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_1405cdf60

// @f4 0x1405cdfa0
// TESNPC::HeadRelatedData::`scalar deleting destructor'
namespace f4m_1405cdfb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TESNPC_HeadRelatedData_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_1405cdfb0

// @f4 0x1405cdff0
// TESNPC::InstanceData::`scalar deleting destructor'
namespace f4m_1405ce000 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESNPC_InstanceData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESNPC_InstanceData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESNPC_InstanceData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405ce000

// @f4 0x1405ce050
// TESActorBase::`scalar deleting destructor'
namespace f4m_1405ce060 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESActorBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESActorBase_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESActorBase_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405ce060

// @f4 0x1405ce0b0
// TESNPC::`scalar deleting destructor'
namespace f4m_1405ce0c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESNPC_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESNPC_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESNPC_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405ce0c0

// @f4 0x1405ce110
// BSTArray<BSTEventSink<MenuOpenCloseEvent> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1405ce120 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_3(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1405ce120

// @f4 0x1405ce170
// BSTArray<BGSHeadPart *,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_1405ce180 {
// src: RTTI (class key)
class BGSHeadPart;

class ScrapHeap;

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>
struct BGSHeadPartPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(BGSHeadPart*&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BGSHeadPartPtrArrayScrap::Add(BGSHeadPart*&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSHeadPart*));
    new (&static_cast<BGSHeadPart**>(data)[index]) BGSHeadPart*(static_cast<BGSHeadPart*&&>(item));
    return index;
}
}   // namespace f4m_1405ce180

// @f4 0x1405ce1d0
// BSTArray<BGSHeadPart *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1405ce1e0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add_4(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1405ce1e0

// @f4 0x1405ce230
// BSTArray<BGSRelationship *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1405ce240 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_5(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1405ce240

// @f4 0x1405ce290
// BSTArray<TESBoundObject *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1405ce2a0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_6(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1405ce2a0

// @f4 0x1405ce2f0
// BSTArray<TESNPC *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1405ce300 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_7(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_1405ce300

// @f4 0x1405ce360
// BSSimpleList<TESNPC *>::AddHead   bssimplelist.inl:93
namespace f4m_1405ce370 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_1405ce370

// @f4 0x1405ce400
// BGSTypedKeywordValueArray<2>::AddKeyword   bgskeyword.h:506
namespace f4m_1405ce410 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // allocates from the heap

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// A form index (empty is 0xFFFF), allocated on the engine heap.
struct E410Index {
    uint16_t value;   // 00

    E410Index() : value(0xFFFF) {}

    static void* operator new[](size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    static void operator delete[](void* block)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.MemoryManager_Deallocate(block, false);
    }
};

// A list of form indices.
struct E410List {
    E410Index* indices;   // 00
    uint32_t count;       // 08
};

class E410Form;

bool BGSTypedKeywordValueArray_HasKeyword(E410List* list, E410Form* form);      // whether the form is listed
uint16_t BGSKeyword_GetIndexForTypedKeyword(E410Form* form, uint32_t unk);     // the form's index

// src: reasoned name (adds a form to an index list; the real name is not known yet).
// Unless already listed: makes a list one longer, copies the indices over, appends the form's index and frees the old
// list.
void BGSTypedKeywordValueArray_AddKeyword(E410List* list, E410Form* form)
{
    if (!form || BGSTypedKeywordValueArray_HasKeyword(list, form)) {
        return;
    }
    E410Index* indices = new E410Index[list->count + 1];
    for (uint32_t i = 0; i < list->count; ++i) {
        indices[i] = list->indices[i];
    }
    E410Index* added = &indices[list->count];
    added->value = BGSKeyword_GetIndexForTypedKeyword(form, 2);
    delete[] list->indices;
    ++list->count;
    list->indices = indices;
}
}   // namespace f4m_1405ce410

// @f4 0x1405ce530
// BSTArray<BSTEventSink<MenuOpenCloseEvent> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1405ce540 {
struct BSTEventSinkMenuOpenCloseEvent;  // BSTEventSink<MenuOpenCloseEvent>

// BSTArray<BSTEventSink<MenuOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMenuOpenCloseEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMenuOpenCloseEvent*));
}
}   // namespace f4m_1405ce540

// @f4 0x1405ce570
// BSTArray<BGSHeadPart *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1405ce580 {
struct BGSHeadPart;  // BGSHeadPart
class ScrapHeap;

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>
struct BGSHeadPartPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSHeadPartPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSHeadPart*));
}
}   // namespace f4m_1405ce580

// @f4 0x1405ce5b0
// BSTArray<BGSRelationship *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1405ce5c0 {
struct BGSRelationship;  // BGSRelationship

// BSTArray<BGSRelationship*, BSTArrayHeapAllocator>
struct BGSRelationshipPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSRelationshipPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSRelationship*));
}
}   // namespace f4m_1405ce5c0

// @f4 0x1405ce5f0
// BSTArray<TESBoundObject *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1405ce600 {
struct TESBoundObject;  // TESBoundObject

// BSTArray<TESBoundObject*, BSTArrayHeapAllocator>
struct TESBoundObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESBoundObjectPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESBoundObject*));
}
}   // namespace f4m_1405ce600

// @f4 0x1405ce630
// BSTArray<TESNPC *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1405ce640 {
struct TESNPC;  // TESNPC
class ScrapHeap;

// BSTArray<TESNPC*, BSScrapArrayAllocator>
struct TESNPCPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESNPCPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESNPC*));
}
}   // namespace f4m_1405ce640

// @f4 0x1405ce670
// BSTBTreePolicy<BGSCharacterMorph::Group const *,BGSCharacterMorph::Group const *,BSTScrapSet<BGSCharacterMorph::Group const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_1405ce680 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace f4m_1405ce680

// @f4 0x1405ce6c0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,float,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1405ce6d0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1405ce6d0

// @f4 0x1405ce710
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSCharacterMorph::Transform,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1405ce720 {
extern uint8_t  DAT_1438cc980; // src: reasoned
extern uint32_t DAT_1438cce00; // src: reasoned

void  MemoryManager_UpdateInitState( void* heap, uint32_t* state );                                    // src: reasoned
void* MemoryManager_Allocate( void* heap, size_t size, uint32_t alignment, uint32_t zeroFlag ); // src: reasoned

void* BSTScatterTableHeapAllocator_Allocate_2( void*, uint32_t count ) // src: reasoned
{
    if ( DAT_1438cce00 != 2 )
    {
        MemoryManager_UpdateInitState( &DAT_1438cc980, &DAT_1438cce00 );
    }
    return MemoryManager_Allocate( &DAT_1438cc980, static_cast<size_t>( count ) * 48, 0, 0 );
}
}   // namespace f4m_1405ce720

// @f4 0x1405ce760
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *,float,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1405ce770 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1405ce770

// @f4 0x1405ce7b0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *,BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1405ce7c0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_4(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1405ce7c0

// @f4 0x1405ce800
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *,Actor *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1405ce810 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_5(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1405ce810

// @f4 0x1405ce850
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,enum BGSCharacterMorph::BODY_MORPH_REGION,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1405ce860 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_6(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1405ce860

// @f4 0x1405ce8a0
// TESSpellList::AllocateNewSpellList   tesspelllist.h:167
namespace f4m_1405ce8b0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate_1405ce8b0(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

struct Table_1405ce8b0
{
    void** slots;           // 0x00
    void* pad08;
    void* pad10;
    uint32_t capacity;      // 0x18
    uint32_t size;          // 0x1c
    uint32_t pad20;

    Table_1405ce8b0() : slots(0), pad08(0), pad10(0), capacity(0), size(0), pad20(0) {}
    static void* operator new(size_t size) { return Allocate_1405ce8b0(size); }
};

struct Owner_1405ce8b0
{
    void* pad00;
    Table_1405ce8b0* table;     // 0x08

    void TESSpellList_AllocateNewSpellList(uint32_t count);
};

void* operator new[](size_t size)
{
    return Allocate_1405ce8b0(size);
}

void Owner_1405ce8b0::TESSpellList_AllocateNewSpellList(uint32_t count)
{
    if (!table)
        table = new Table_1405ce8b0();
    if (!table->slots)
    {
        table->slots = new void*[count];
        memset(table->slots, 0, count * sizeof(void*));
        table->capacity = count;
    }
}
}   // namespace f4m_1405ce8b0

// @f4 0x1405ce9a0
// BGSMod::Property::Bridge<TESNPC::InstanceData>::ApplyMods   bgsmod_bridge.h:105
namespace f4m_1405ce9b0 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090(void* value);
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
};

extern "C" void BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank(void* context, ArgList* args, void* value, bool flag);

void Property_Bridge_ApplyMods(void* owner, Object* object, void* context, void* value)
{
    ArgList args;
    args.unknown000 = &object;
    args.unknown008 = &value;
    BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank(context, &args, value, true);
    if (object != 0)
        object->unknown090(value);
}
}   // namespace f4m_1405ce9b0

// @f4 0x1405cea00
// BGSMod::Property::Bridge<TESNPC::InstanceData>::ApplyMods   bgsmod_bridge.h:127
namespace f4m_1405cea10 {
class TESBoundObject;

namespace BGSMod
{
	namespace Property
	{
		struct Mod
		{
			unsigned __int64 Data;
			unsigned int uiTarget : 11;
			unsigned int eOp : 2;
			unsigned int eType : 3;
			short sStep;
		};

		class BridgeI
		{
		public:
			virtual ~BridgeI();
			virtual void ApplyMods(void* apData, const Mod* aModA, const TESBoundObject* apObj, unsigned int auiCount) const = 0;
		};

		template <class T> class Bridge : public BridgeI
		{
		public:
			struct TargetInfo
			{
				void (*pApply)(T* apData, const Mod* apMod, const TESBoundObject* apObj, bool abApply);
				char pad08[0x30 - 0x8];
			};

			virtual void ApplyMods(void* apData, const Mod* aModA, const TESBoundObject* apObj, unsigned int auiCount) const;
		};
	}
}

class TESNPC
{
public:
	class InstanceData
	{
	public:
		virtual void V00();
		virtual void V01();
		virtual void V02();
		virtual void V03();
		virtual void V04();
		virtual void V05();
		virtual void V06();
		virtual void V07();
		virtual void V08();
		virtual void V09();
		virtual void V10();
		virtual void V11();
		virtual void V12();
		virtual void V13();
		virtual void V14();
		virtual void V15();
		virtual void V16();
		virtual void V17();
		virtual void PostApplyMods(const TESBoundObject* apObj);
	};
};

extern BGSMod::Property::Bridge<TESNPC::InstanceData>::TargetInfo Property_Bridge_PropertyA[6]; // TESNPC::InstanceData's mod targets

// src: PC_PDB_2019 0x1405cea10 (Shared/TESForms/Character/TESNPC.cpp)
template <> void BGSMod::Property::Bridge<TESNPC::InstanceData>::ApplyMods(void* apData, const Mod* aModA,
	const TESBoundObject* apObj, unsigned int auiCount) const
{
	TESNPC::InstanceData* pData = static_cast<TESNPC::InstanceData*>(apData);
	const Mod* pMod = aModA;
	for (unsigned int i = 0; i < auiCount; ++i, ++pMod)
	{
		const unsigned int uiTarget = pMod->uiTarget;
		if (uiTarget < 6 && Property_Bridge_PropertyA[uiTarget].pApply)
			Property_Bridge_PropertyA[uiTarget].pApply(pData, pMod, apObj, true);
	}
	if (pData)
		pData->PostApplyMods(apObj);
}
}   // namespace f4m_1405cea10

// @f4 0x1405ceaa0
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>::Begin   bstobjectarena.h:554
namespace f4m_1405ceab0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary30_1405ceab0(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x30) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x30);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_1405ceab0

// @f4 0x1405cebe0
// BSTArray<BGSRelationship *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1405cebf0 {
struct BGSRelationship;  // BGSRelationship

// BSTArray<BGSRelationship*, BSTArrayHeapAllocator>
struct BGSRelationshipPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSRelationshipPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405cebf0

// @f4 0x1405cec10
// BSTArray<TESBoundObject *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1405cec20 {
struct TESBoundObject;  // TESBoundObject

// BSTArray<TESBoundObject*, BSTArrayHeapAllocator>
struct TESBoundObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESBoundObjectPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1405cec20

// @f4 0x1405ceca0
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>::Clear   bstobjectarena.h:367
namespace f4m_1405cecb0 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Page_1405cecb0 {
    uint64_t items[6];
    Page_1405cecb0* next;
};

struct ChunkQueue_1405cecb0 {
    uint64_t unk00;
    Page_1405cecb0* head;
    Page_1405cecb0** tailNext;
    Page_1405cecb0* tail;
    Page_1405cecb0* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;

    void PopFrontPage(Page_1405cecb0* cur, Page_1405cecb0* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Clears queued 64-bit entries and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_1405cecb0::Clear(bool freePages) {
    while (count != 0) {
        Page_1405cecb0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[6]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_1405cecb0* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1405cecb0

// @f4 0x1405cede0
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>::ClearFront   bstobjectarena.h:346
namespace f4m_1405cedf0 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: PC_PDB_2019 0x141b14580
    void Deallocate(void* block);
};

// The base of the scrap-heap page allocators: holds the heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase  // src: PC_PDB_2019 0x141b13890
    ~BSTObjectArenaScrapAllocBase();

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// The page allocator of an object arena: pages from the scrap heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAlloc::Deallocate  // src: PC_PDB_2019 0x141b138c0
    void Deallocate(void* block) const;
};

// src: PC_PDB_2019 (class name)
class NiAVObject;

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    typedef T value_type;

    ~BSTObjectArena();

    void ClearFront(bool freePages);
    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::ClearFront(bool freePages)
{
    front->~T();
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<T*>(link)) {
        Page* next = *link;
        if (page == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(page);
            head = next;
        } else {
            *link = this->freePages;
            this->freePages = head;
            head = next;
        }
    }
    --size;
}

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::Clear(bool freePages)
{
    while (size) {
        ClearFront(freePages);
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}

// src: PC_PDB_2019 0x1405cedf0
template <>
void BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 6>::ClearFront(bool freePages)
{
    front->~value_type();
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<value_type*>(link)) {
        Page* next = *link;
        if (page == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(page);
            head = next;
        } else {
            *link = this->freePages;
            this->freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace f4m_1405cedf0

// @f4 0x1405cee60
// BSTBTreePolicy<BGSCharacterMorph::Group const *,BGSCharacterMorph::Group const *,BSTScrapSet<BGSCharacterMorph::Group const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearImpl   bstbtree.h:401
namespace f4m_1405cee70 {
extern void BSTBTreePolicy_ClearNode(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1405cee70

// @f4 0x1405cef40
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Transform,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:209
namespace f4m_1405cef50 {
void BSTScatterTableKernel_ConstructEntry_2(uint32_t *argument1,uint64_t argument2,uint32_t *argument3,uint32_t *argument4)



{

  if (argument1 != (uint32_t *)0x0) {

    *argument1 = *argument3;

    argument1[1] = *argument4;

    argument1[2] = argument4[1];

    argument1[3] = argument4[2];

    argument1[4] = argument4[3];

    argument1[5] = argument4[4];

    argument1[6] = argument4[5];

    argument1[7] = argument4[6];

    argument1[8] = argument4[7];

    argument1[9] = argument4[8];

    *(uint64_t *)(argument1 + 10) = argument2;

  }

  return;

}
}   // namespace f4m_1405cef50

// @f4 0x1405cef90
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESN   bstscattertable.h:209
namespace f4m_1405cefa0 {
struct FUN_1405cefa0_Target
{
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c[0x04];
    uint64_t unk10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_3(FUN_1405cefa0_Target* self, uint64_t val_rdx, uint32_t* val_r8, uint32_t* val_r9)
{
    if (self != nullptr)
    {
        uint64_t r8_val = *(uint64_t*)val_r8;
        self->unk00 = r8_val;
        uint32_t r9_val = *val_r9;
        self->unk08 = r9_val;
        self->unk10 = val_rdx;
    }
}
}   // namespace f4m_1405cefa0

// @f4 0x1405cefb0
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTa   bstscattertable.h:209
namespace f4m_1405cefc0 {
void BSTScatterTableKernel_ConstructEntry_4(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        void* ptr = *(void**)apArg3;
        *(void**)apArg1 = ptr;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_1405cefc0

// @f4 0x1405cefd0
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,Actor *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TE   bstscattertable.h:209
namespace f4m_1405cefe0 {
void BSTScatterTableKernel_ConstructEntry_5(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        void* ptr = *(void**)apArg3;
        *(void**)apArg1 = ptr;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_1405cefe0

// @f4 0x1405ceff0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,enum BGSCharacterMorph::BODY_MORPH_REGION,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapA   bstscattertable.h:209
namespace f4m_1405cf000 {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString_1405cf000 {
    void* unk00;
    uint32_t unk08;
    uint32_t pad0c;
    void* unk10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry(BSFixedString_1405cf000* self, void* a2, const void* a3, uint32_t* a4)
{
    if (self == nullptr) {
        return;
    }
    BSFixedString_ctor_2(self, a3);
    uint32_t value = *a4;
    self->unk10 = a2;
    self->unk08 = value;
}
}   // namespace f4m_1405cf000

// @f4 0x1405cf0c0
// ConcreteFormFactory<TESNPC,45>::Create   tesform.h:210
namespace f4m_1405cf0d0 {
class MemoryManager;
class TESNPC;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESNPC* TESNPC_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESNPC, static_cast<ENUM_FORM_ID>(45)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESNPC* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESNPC* ConcreteFormFactory<TESNPC, static_cast<ENUM_FORM_ID>(45)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x308;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return TESNPC_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1405cf0d0

// @f4 0x1405cf110
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,float,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1405cf120 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1405cf120

// @f4 0x1405cf150
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSCharacterMorph::Transform,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1405cf160 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1405cf160

// @f4 0x1405cf190
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *,float,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1405cf1a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1405cf1a0

// @f4 0x1405cf1d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *,BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1405cf1e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1405cf1e0

// @f4 0x1405cf210
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC const *,Actor *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1405cf220 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_5(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1405cf220

// @f4 0x1405cf250
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString,enum BGSCharacterMorph::BODY_MORPH_REGION,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_1405cf260 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_6(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1405cf260

// @f4 0x1405cf290
// BSTBTreePolicy<BGSCharacterMorph::Group const *,BGSCharacterMorph::Group const *,BSTScrapSet<BGSCharacterMorph::Group const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::DeleteNode   bstbtree.h:1122
namespace f4m_1405cf2a0 {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_1405cf2a0

// @f4 0x1405cf4d0
// TESActorBase::GetAsForm   tesactorbase.h:110
namespace f4m_1405cf4e0 {
class TESActorBase;

TESActorBase* TESActorBase_GetAsForm(TESActorBase* self)
{
    return self;
}
}   // namespace f4m_1405cf4e0

// @f4 0x1405cf4e0
// BSTArray<float,BSTArrayHeapAllocator>::GetAt   bstarray.inl:481
namespace f4m_1405cf4f0 {
// Returns the address of the element at an index in an array of 32-bit values.

struct UInt32Array
{
	uint32_t* BSTArray_GetAt(uint32_t a_index);

	uint32_t* data;  // 00
};

uint32_t* UInt32Array::BSTArray_GetAt(uint32_t a_index)
{
	return &data[a_index];
}
}   // namespace f4m_1405cf4f0

// @f4 0x1405cf4f0
// BSTArray<BGSHeadPart *,BSTArrayHeapAllocator>::GetAt   bstarray.inl:481
namespace f4m_1405cf500 {
// BSTArray_GetAt_2: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1405cf500 {
    uint64_t* data;  // 00

    uint64_t* BSTArray_GetAt_2(uint32_t a_index);
};

uint64_t* Object_1405cf500::BSTArray_GetAt_2(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1405cf500

// @f4 0x1405cf500
// BSTHashMapBase<BSTHashMapTraits<unsigned int,float,BSTDefaultScatterTable<unsigned int,float> > >::GetAt   bsthashmap.h:211
namespace f4m_1405cf510 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_2(void*);

void BSTHashMapBase_GetAt(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_2(&apArg1->m8);
}
}   // namespace f4m_1405cf510

// @f4 0x1405cf510
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BGSCharacterMorph::Transform,BSTDefaultScatterTable<unsigned int,BGSCharacterMorph::Transform> > >::GetAt   bsthashmap.h:211
namespace f4m_1405cf520 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl(void*);

void BSTHashMapBase_GetAt_2(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl(&apArg1->m8);
}
}   // namespace f4m_1405cf520

// @f4 0x1405cf520
// BSTHashMapBase<BSTHashMapTraits<TESNPC const *,float,BSTDefaultScatterTable<TESNPC const *,float> > >::GetAt   bsthashmap.h:211
namespace f4m_1405cf530 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_3(void*);

void BSTHashMapBase_GetAt_3(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_3(&apArg1->m8);
}
}   // namespace f4m_1405cf530

// @f4 0x1405cf530
// BSTHashMapBase<BSTHashMapTraits<TESNPC const *,BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<TESNPC const *,BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> *> > >::GetAt   bsthashmap.h:211
namespace f4m_1405cf540 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_4(void*);

void BSTHashMapBase_GetAt_4(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_4(&apArg1->m8);
}
}   // namespace f4m_1405cf540

// @f4 0x1405cf540
// BSTHashMapBase<BSTHashMapTraits<TESNPC const *,Actor *,BSTDefaultScatterTable<TESNPC const *,Actor *> > >::GetAt   bsthashmap.h:211
namespace f4m_1405cf550 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_5(void*);

void BSTHashMapBase_GetAt_5(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_5(&apArg1->m8);
}
}   // namespace f4m_1405cf550

// @f4 0x1405cf550
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BGSCharacterMorph::BoneBaseScales *,BSTDefaultScatterTable<BSFixedString,BGSCharacterMorph::BoneBaseScales *> > >::GetAt   bsthashmap.h:211
namespace f4m_1405cf560 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_6(void*);

void BSTHashMapBase_GetAt_6(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_6(&apArg1->m8);
}
}   // namespace f4m_1405cf560

// @f4 0x1405cf560
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,NiPoint3,BSTDefaultScatterTable<BSFixedString,NiPoint3> > >::GetAt   bsthashmap.h:211
namespace f4m_1405cf570 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_7(void*);

void BSTHashMapBase_GetAt_7(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_7(&apArg1->m8);
}
}   // namespace f4m_1405cf570

// @f4 0x1405cf570
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,enum BGSCharacterMorph::BODY_MORPH_REGION,BSTDefaultScatterTable<BSFixedString,enum BGSCharacterMorph::BODY_MORPH_REGION> > >::GetAt   bsthashmap.h:211
namespace f4m_1405cf580 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_8(void*);

void BSTHashMapBase_GetAt_8(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_8(&apArg1->m8);
}
}   // namespace f4m_1405cf580

// @f4 0x1405cf580
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:301
namespace f4m_1405cf590 {
// A slot of the table: the key and the chain link (null while the slot is free).
struct TableEntry {
    uint32_t key;
    TableEntry* next;
};

// The bookkeeping of a scatter table.  src: modding community (BSTScatterTable field names)
struct ScatterTableState {
    TableEntry* BSTScatterTableKernel_GetAt_6(TableEntry* entries, uint32_t hash, const uint32_t& key) const;

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    TableEntry* sentinel;
};

// Looks the key up: starts at the slot the hash selects and follows the chain to its end. Returns the entry, or
// null when the key is not in the table.
TableEntry* ScatterTableState::BSTScatterTableKernel_GetAt_6(TableEntry* entries, uint32_t hash, const uint32_t& key) const
{
    TableEntry* found = 0;
    if (entries) {
        TableEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return found;
}
}   // namespace f4m_1405cf590

// @f4 0x1405cf5d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Transform,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:301
namespace f4m_1405cf5e0 {
struct HashEntryLarge_1405cf5e0 {
    uint32_t key;          
    uint32_t unk04;        
    uint64_t unk08;        
    uint64_t unk10;        
    uint64_t unk18;        
    uint64_t unk20;        
    HashEntryLarge_1405cf5e0* next;  
};

struct HashTableLarge_1405cf5e0 {
    uint32_t unk00;          
    uint32_t bucketCount;    
    uint64_t unk08;          
    HashEntryLarge_1405cf5e0* end;     
};

HashEntryLarge_1405cf5e0* BSTScatterTableKernel_GetAt_7(HashTableLarge_1405cf5e0* table, HashEntryLarge_1405cf5e0* buckets, uint32_t hash, const uint32_t* key)
{
    HashEntryLarge_1405cf5e0* found = 0;
    if (buckets != 0) {
        HashEntryLarge_1405cf5e0* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint32_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    return found;
}
}   // namespace f4m_1405cf5e0

// @f4 0x1405cf630
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESN   bstscattertable.h:301
namespace f4m_1405cf640 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_8(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1405cf640

// @f4 0x1405cf690
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTa   bstscattertable.h:301
namespace f4m_1405cf6a0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_9(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1405cf6a0

// @f4 0x1405cf6f0
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,Actor *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TE   bstscattertable.h:301
namespace f4m_1405cf700 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_10(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1405cf700

// @f4 0x1405cf750
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BoneBaseScales *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocat   bstscattertable.h:301
namespace f4m_1405cf760 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_11(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1405cf760

// @f4 0x1405cf800
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,enum BGSCharacterMorph::BODY_MORPH_REGION,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapA   bstscattertable.h:301
namespace f4m_1405cf810 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_12(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1405cf810

// @f4 0x1405cf870
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1133
namespace f4m_1405cf880 {
// src: PC_PDB_2019 0x1405cf880

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aResult, unsigned int aValue, unsigned int aSeed);
}

struct BSTScatterTableEntry
{
    unsigned int key;           // +0x00
    float value;                // +0x04
    BSTScatterTableEntry* next; // +0x08
};

class BSTScatterTableBase
{
public:
    bool GetAtImpl(unsigned int const& aKey, float& aValue) const;

    const BSTScatterTableEntry* GetAt(const BSTScatterTableEntry* apTable, unsigned int aHashValue, unsigned int const& aKey) const
    {
        const BSTScatterTableEntry* pResult = nullptr;
        const BSTScatterTableEntry* pEntry = apTable ? &apTable[aHashValue & (size_t)(m_uiMask - 1)] : nullptr;
        if (pEntry && pEntry->next)
        {
            do
            {
                if (pEntry->key == aKey)
                {
                    pResult = pEntry;
                    break;
                }
                pEntry = pEntry->next;
            } while (pEntry && pEntry != m_pSentinel);
        }
        return pResult;
    }

private:
    uint32_t m_unk00;                        // +0x00
    uint32_t m_uiMask;                       // +0x04
    uint32_t m_unk08;                        // +0x08
    uint32_t m_unk0C;                        // +0x0C
    const BSTScatterTableEntry* m_pSentinel; // +0x10
    uint64_t m_unk18;                        // +0x18
    const BSTScatterTableEntry* m_pTable;    // +0x20
};

bool BSTScatterTableBase::GetAtImpl(unsigned int const& aKey, float& aValue) const
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, aKey, 0);

    const BSTScatterTableEntry* pEntry = GetAt(m_pTable, hash, aKey);
    bool result = pEntry != nullptr;
    if (result)
        aValue = pEntry->value;
    return result;
}
}   // namespace f4m_1405cf880

// @f4 0x1405cf900
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Transform,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1133
namespace f4m_1405cf910 {
void BSCRC32_GenerateCRC_2(uint32_t *hash, uint32_t key, uint32_t unk);
void BGSCharacterMorph_Transform_op_assign(void*,void*);

struct HashEntry_1405cf910 {
    uint32_t key;       
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    HashEntry_1405cf910 *next;    
};

struct HashTable_1405cf910 {
    uint32_t unk000;      
    uint32_t mask;        
    uint32_t unk008;      
    uint32_t unk00c;      
    HashEntry_1405cf910 *end;       
    uint64_t unk018;      
    HashEntry_1405cf910 *buckets;   
};

bool BSTScatterTableBase_GetAtImpl(HashTable_1405cf910 *table, const uint32_t *key, void *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    HashEntry_1405cf910 *found = 0;
    HashEntry_1405cf910 *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry_1405cf910 *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        BGSCharacterMorph_Transform_op_assign(out, (void*)((const uint8_t *)found + 4));

    return result;
}
}   // namespace f4m_1405cf910

// @f4 0x1405cf9a0
// BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC   bstscattertable.h:1133
namespace f4m_1405cf9b0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t data, uint32_t start) throw();   // BSCRC32::GenerateCRC

struct Entry_1405cf9b0
{
    uint64_t key;                     // 0x00
    float value;                      // 0x08
    Entry_1405cf9b0* next;            // 0x10: null when the slot is empty
};

struct Table_1405cf9b0
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    Entry_1405cf9b0* sentinel;        // 0x10
    char pad18[0x8];
    Entry_1405cf9b0* entries;         // 0x20

    bool BSTScatterTableBase_GetAtImpl_3(const uint64_t& aKey, float& aValue) const;
};

// src: PC_PDB_2019 0x1405cf9b0 (BSTScatterTableBase<...TESNPC const*,float...>::GetAtImpl)
bool Table_1405cf9b0::BSTScatterTableBase_GetAtImpl_3(const uint64_t& aKey, float& aValue) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, aKey, 0);
    Entry_1405cf9b0* result = 0;
    if (entries)
    {
        Entry_1405cf9b0* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace f4m_1405cf9b0

// @f4 0x1405cfa40
// BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *,BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTabl   bstscattertable.h:1133
namespace f4m_1405cfa50 {
void BSCRC32_GenerateCRC(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_4(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_1405cfa50

// @f4 0x1405cfae0
// BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *,Actor *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESN   bstscattertable.h:1133
namespace f4m_1405cfaf0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1405cfaf0
{
    uint64_t key;
    uint64_t value;
    HashEntry_1405cfaf0* next;
};

struct HashMap_1405cfaf0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1405cfaf0* sentinel;
    uint64_t unk18;
    HashEntry_1405cfaf0* entries;
};

bool BSTScatterTableBase_GetAtImpl_5(HashMap_1405cfaf0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_1405cfaf0* found = nullptr;
    if (map->entries) {
        HashEntry_1405cfaf0* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_1405cfaf0

// @f4 0x1405cfb80
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BGSCharacterMorph::BoneBaseScales *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator   bstscattertable.h:1133
namespace f4m_1405cfb90 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1405cfb90
{
    uint64_t key;
    uint64_t value;
    HashEntry_1405cfb90* next;
};

struct HashMap_1405cfb90
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1405cfb90* sentinel;
    uint64_t unk18;
    HashEntry_1405cfb90* entries;
};

bool BSTScatterTableBase_GetAtImpl_6(HashMap_1405cfb90* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    HashEntry_1405cfb90* found = nullptr;
    if (map->entries) {
        HashEntry_1405cfb90* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_1405cfb90

// @f4 0x1405cfc20
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,NiPoint3,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFix   bstscattertable.h:1133
namespace f4m_1405cfc30 {
struct Key1405cfc30 { void* pData; };
struct Point1405cfc30
{
    float x;
    float y;
    float z;
    Point1405cfc30& operator=(Point1405cfc30 const& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct Entry1405cfc30
{
    Key1405cfc30 key;
    Point1405cfc30 value;
    uint8_t pad14[4];
    Entry1405cfc30* pNext;
};
struct Table1405cfc30
{
    uint8_t pad00[4];
    uint32_t uiSize;
    uint8_t pad08[8];
    Entry1405cfc30* pTerminator;
    uint8_t pad18[8];
    Entry1405cfc30* pTable;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

// src: PC_PDB_2019 0x1405cfc30
bool BSTScatterTableBase_GetAtImpl_7(Table1405cfc30 const* table, Key1405cfc30 const& aKey, Point1405cfc30& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, (uint64_t)aKey.pData, 0);

    Entry1405cfc30* found = nullptr;
    Entry1405cfc30* entries = table->pTable;
    if (entries)
    {
        Entry1405cfc30* entry = &entries[hash & (table->uiSize - 1)];
        if (entry && entry->pNext)
        {
            void* const keyData = aKey.pData;
            do
            {
                if (entry->key.pData == keyData)
                {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }

    bool result = found != nullptr;
    if (result)
    {
        aValue = found->value;
    }
    return result;
}
}   // namespace f4m_1405cfc30

// @f4 0x1405cfcc0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,enum BGSCharacterMorph::BODY_MORPH_REGION,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAll   bstscattertable.h:1133
namespace f4m_1405cfcd0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_8(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_1405cfcd0

// @f4 0x1405cfd60
// TESActorBase::GetBaseActorValue   tesactorbase.h:105
namespace f4m_1405cfd70 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void TESActorBase_GetBaseActorValue(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s1();
    return;
}
}   // namespace f4m_1405cfd70

// @f4 0x1405cfd70
// BSFlattenedBoneTree::GetBoneRotate   bsflattenedbonetree.h:928
namespace f4m_1405cfd80 {
struct FUN_1405cfd80_Data
{
    uint8_t unk00[0x30];
    uint8_t part[8]; // 0x30
};

struct FUN_1405cfd80_Entry
{
    uint8_t             unk00[0x88];
    FUN_1405cfd80_Data* data; // 0x88
    uint8_t             unk90[0x10];
};

// Reasoned: the part (0x30) of an entry's data, or the entry itself without data.
struct FUN_1405cfd80_Object
{
    void* BSFlattenedBoneTree_GetBoneRotate(int32_t index) const;

    uint8_t              unk00[0x148];
    FUN_1405cfd80_Entry* entries; // 0x148
};

void* FUN_1405cfd80_Object::BSFlattenedBoneTree_GetBoneRotate(int32_t index) const
{
    FUN_1405cfd80_Entry* entry = &entries[index];
    void* result = entry;
    if (entry->data)
        result = entry->data->part;
    return result;
}
}   // namespace f4m_1405cfd80

// @f4 0x1405cfda0
// TESActorBase::GetCombatStyle   tesactorbase.h:90
namespace f4m_1405cfdb0 {
class TESActorBase;

int TESActorBase_GetCombatStyle(const TESActorBase*)
{
    return 0;
}
}   // namespace f4m_1405cfdb0

// @f4 0x1405cfdb0
// TESNPC::GetData   tesnpc.h:435
namespace f4m_1405cfdc0 {
struct Obj { char m_pad[1]; };
Obj* TESNPC_GetData(Obj* self) { return (Obj*)((char*)self + 0x238); }
}   // namespace f4m_1405cfdc0

// @f4 0x1405cfdc0
// TESRace::GetDefaultVoiceType   tesrace.h:490
namespace f4m_1405cfdd0 {
struct Object_1405cfdd0
{
    void* TESRace_GetDefaultVoiceType(int32_t index) const;

    uint8_t unk00[0x368];
    void* items[1]; // 0x368
};

// Returns the item at the index.
void* Object_1405cfdd0::TESRace_GetDefaultVoiceType(int32_t index) const
{
    return items[index];
}
}   // namespace f4m_1405cfdd0

// @f4 0x1405cfdd0
// AIProcess::GetEditorActorPackage   aiprocess.h:771
namespace f4m_1405cfde0 {
// The part at 0x18 (it is in use while its pointer at +0x08 is set).
struct FUN_1405cfde0_Part
{
    uint64_t unk00;
    void*    object; // 0x08
};

// Reasoned: the part when it is in use, else NULL.
struct FUN_1405cfde0_Owner
{
    FUN_1405cfde0_Part* AIProcess_GetEditorActorPackage();

    uint8_t            unk00[0x18];
    FUN_1405cfde0_Part part; // 0x18
};

FUN_1405cfde0_Part* FUN_1405cfde0_Owner::AIProcess_GetEditorActorPackage()
{
    return part.object ? &part : NULL;
}
}   // namespace f4m_1405cfde0

// @f4 0x1405cfde0
// TESNPC::GetFarSkin   tesnpc.h:428
namespace f4m_1405cfdf0 {
struct Obj {
    char m_pad_0x0[0x2a0];
    void* m_value;
};

void* TESNPC_GetFarSkin(Obj* self) { return self->m_value; }
}   // namespace f4m_1405cfdf0

// @f4 0x1405cfdf0
// ActorPackage::GetForceUnequipWeapon   actorpackage.h:109
namespace f4m_1405cfe00 {
struct Record_1405cfe00
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int unk20;
    unsigned int flags;
};
unsigned char ActorPackage_GetForceUnequipWeapon(const Record_1405cfe00* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 21);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1405cfe00

// @f4 0x1405cfe00
// ConcreteFormFactory<TESNPC,45>::GetFormID   tesform.h:219
namespace f4m_1405cfe10 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESNPC;

const ENUM_FORM_ID kNPC_ = static_cast<ENUM_FORM_ID>(0x2D);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESNPC, kNPC_>*)
{
    return kNPC_;
}
}   // namespace f4m_1405cfe10

// @f4 0x1405cfe10
// ConcreteFormFactory<TESNPC,45>::GetFormName   tesform.h:215
namespace f4m_1405cfe20 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405cfe20

// @f4 0x1405cfe20
// TESActorBase::GetHasPLSpecTex   tesactorbase.h:87
namespace f4m_1405cfe30 {
class TESActorBase;

bool TESActorBase_GetHasPLSpecTex(const TESActorBase*)
{
    return false;
}
}   // namespace f4m_1405cfe30

// @f4 0x1405cfe30
// TESRace::GetHeight   tesrace.h:484
namespace f4m_1405cfe40 {
class Owner_1405cfe40
{
public:
    float TESRace_GetHeight(int index) const;

    char pad00[0x180];
    float values[2];    // 0x180
};

float Owner_1405cfe40::TESRace_GetHeight(int index) const
{
    if ((uint32_t)index <= 1)
        return values[index];
    return 0.0f;
}
}   // namespace f4m_1405cfe40

// @f4 0x1405cfe50
// BSTArray<BGSHeadPart *,BSScrapArrayAllocator>::GetIndex   bstarray.inl:865
namespace f4m_1405cfe60 {
typedef uint8_t Entry[8];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count8ByteEntriesFrom8To0(const Entry* const* start, const Entry* const* finish) {
    return finish[0] - start[1];
}
}   // namespace f4m_1405cfe60

// @f4 0x1405cfe60
// TESActorBaseData::GetIsBleedoutOverridden   tesactorbasedata.h:311
namespace f4m_1405cfe70 {
struct Record_1405cfe70
{
    unsigned __int64 unk00;
    unsigned int flags;
};
unsigned char TESActorBaseData_GetIsBleedoutOverridden(const Record_1405cfe70* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 18);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1405cfe70

// @f4 0x1405cfe70
// BSTScrapSet<BGSCharacterMorph::Group const *>::GetIsElement   bstscrapset.h:56
namespace f4m_1405cfe80 {
void BSTBTreePolicy_QContainsKeyImpl();

void BSTScrapSet_GetIsElement(void)
{
    BSTBTreePolicy_QContainsKeyImpl();
    return;
}
}   // namespace f4m_1405cfe80

// @f4 0x1405cfee0
// BGSHeadPart::GetIsValidForSex   bgsheadpart.h:126
namespace f4m_1405cfef0 {
// Reasoned: whether bit 1 or bit 2 of the signed flag byte at 0x70 is clear, chosen by the argument.
struct FUN_1405cfef0_Object
{
    bool BGSHeadPart_GetIsValidForSex(int32_t which) const;
    bool IsBit(int n) const { return (((uint32_t)flags >> n) & 1) ? true : false; }

    uint8_t unk00[0x70];
    char    flags; // 0x70
};

bool FUN_1405cfef0_Object::BGSHeadPart_GetIsValidForSex(int32_t which) const
{
    if (which == 0)
        return IsBit(2) ? false : true;
    return IsBit(1) ? false : true;
}
}   // namespace f4m_1405cfef0

// @f4 0x1405cff00
// TESRace::GetNeckFatFacialBoneRegion   tesrace.h:784
namespace f4m_1405cff10 {
struct FUN_1405cff10_Struct {
    uint8_t unk00[0x698];
    void* unk698[0x1]; 
};



struct FUN_1405cff10_Data {
    uint8_t unk00[0x48];
    void* unk48;
};

extern "C" void* TESRace_GetNeckFatFacialBoneRegion(FUN_1405cff10_Struct* self, int32_t index)
{
    void** array = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x698);
    void* ptr = array[index];

    if (ptr != nullptr)
    {
        FUN_1405cff10_Data* data = reinterpret_cast<FUN_1405cff10_Data*>(ptr);
        return data->unk48;
    }

    return nullptr;
}
}   // namespace f4m_1405cff10

// @f4 0x1405cff20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:236
namespace f4m_1405cff30 {
struct HashEntry_1405cff30
{
    uint64_t value;     // 00
    HashEntry_1405cff30* next;    // 08
};

struct HashTable_1405cff30
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1405cff30* BSTScatterTableKernel_GetNewEntry_2(HashTable_1405cff30* table, HashEntry_1405cff30* entries)
{
    HashEntry_1405cff30* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1405cff30* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1405cff30

// @f4 0x1405cff70
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Transform,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:236
namespace f4m_1405cff80 {
namespace BGSCharacterMorph {
struct Transform {
    float components[9];
};
}

template <class Key, class Value> struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, template <class, class> class Storage, class Hash, class Allocator,
          unsigned InitialSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
    typedef typename Traits::EntryType Entry;

public:
    Entry* GetNewEntry(Entry* apTable);

private:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

typedef BSTScatterTableEntry<unsigned, BGSCharacterMorph::Transform, BSTScatterTableDefaultKVStorage> MorphEntry;
typedef BSTScatterTableTraits<unsigned, BGSCharacterMorph::Transform,
                              BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned>,
                              BSTScatterTableHeapAllocator<MorphEntry>, 8> MorphTraits;

// src: PC_PDB_2019 0x1405cff80
template <> MorphEntry* BSTScatterTableKernel<MorphTraits>::GetNewEntry(MorphEntry* apTable)
{
    Entry* result = nullptr;
    if (uiFree) {
        const unsigned mask = uiSize - 1;
        do {
            Entry* entry = apTable + (uiLastFree = (uiLastFree - 1) & mask);
            if (!entry->pNext)
                result = entry;
        } while (!result);
        --uiFree;
    }
    return result;
}
}   // namespace f4m_1405cff80

// @f4 0x1405cffd0
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESN   bstscattertable.h:236
namespace f4m_1405cffe0 {
// One slot of a scatter table whose key and value are 8 bytes each.
struct ScatterTableEntry
{
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next; // NULL when the slot is free
};

// Layout src: modding community (BSTScatterTable).
struct ScatterTableBase
{
    ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_3(ScatterTableEntry* entries);

    uint32_t pad00;
    uint32_t capacity; // a power of two
    uint32_t free;
    uint32_t lastFree;
};

// Takes a free slot, searching downwards from the last one handed out; null when the table is full.
ScatterTableEntry* ScatterTableBase::BSTScatterTableKernel_GetNewEntry_3(ScatterTableEntry* entries)
{
    ScatterTableEntry* entry = NULL;
    if (free != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            lastFree = (lastFree - 1) & mask;
            ScatterTableEntry* candidate = &entries[lastFree];
            if (candidate->next == NULL)
            {
                entry = candidate;
            }
        } while (!entry);
        --free;
    }
    return entry;
}
}   // namespace f4m_1405cffe0

// @f4 0x1405d0030
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTa   bstscattertable.h:236
namespace f4m_1405d0040 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_4(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1405d0040

// @f4 0x1405d0090
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,Actor *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TE   bstscattertable.h:236
namespace f4m_1405d00a0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1405d00a0

// @f4 0x1405d00f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,enum BGSCharacterMorph::BODY_MORPH_REGION,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapA   bstscattertable.h:236
namespace f4m_1405d0100 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_5(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1405d0100

// @f4 0x1405d0150
// ConcreteObjectFormFactory<TESNPC,45,13,0>::GetObjectCategory   tesform.h:235
namespace f4m_1405d0160 {
// Returns zero.
int ConcreteObjectFormFactory_GetObjectCategory() { return 0; }
}   // namespace f4m_1405d0160

// @f4 0x1405d0160
// ConcreteObjectFormFactory<TESNPC,45,13,0>::GetObjectName   tesform.h:233
namespace f4m_1405d0170 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405d0170

// @f4 0x1405d0170
// ConcreteObjectFormFactory<TESNPC,45,13,0>::GetObjectType   tesform.h:234
namespace f4m_1405d0180 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESNPC;

const OBJECT_TYPE kTESNPCObjectType = static_cast<OBJECT_TYPE>(13);
typedef ConcreteObjectFormFactory<
    TESNPC, static_cast<ENUM_FORM_ID>(0x2D),
    kTESNPCObjectType, static_cast<OBJECT_CATEGORY_TYPE>(0)> TESNPCObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESNPCObjectFactory*)
{
    return kTESNPCObjectType;
}
}   // namespace f4m_1405d0180

// @f4 0x1405d0180
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:171
namespace f4m_1405d0190 {
// BSTScatterTableKernel_GetOccupied: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1405d0190 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1405d0190(const Entry_1405d0190* a_it, const Entry_1405d0190* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1405d0190* BSTScatterTableKernel_GetOccupied(Entry_1405d0190* a_begin, Entry_1405d0190* a_end)
{
    while (IsEmpty_1405d0190(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1405d0190

// @f4 0x1405d01a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Transform,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:171
namespace f4m_1405d01b0 {
// BSTScatterTableKernel_GetOccupied_2: the first entry in [a_begin, a_end) whose pointer at +0x28 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1405d01b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    void*    value;  // 28
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1405d01b0(const Entry_1405d01b0* a_it, const Entry_1405d01b0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1405d01b0* BSTScatterTableKernel_GetOccupied_2(Entry_1405d01b0* a_begin, Entry_1405d01b0* a_end)
{
    while (IsEmpty_1405d01b0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1405d01b0

// @f4 0x1405d01c0
// NiAVObject::GetParent   niavobject.inl:23
namespace f4m_1405d01d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* NiAVObject_GetParent(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_1405d01d0

// @f4 0x1405d01d0
// TESActorBase::GetPermanentActorValue   tesactorbase.h:104
namespace f4m_1405d01e0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void TESActorBase_GetPermanentActorValue(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s1();
    return;
}
}   // namespace f4m_1405d01e0

// @f4 0x1405d01e0
// ConcreteBoundObjectFormFactory<TESNPC,45,13,0>::GetPropertyBridge   tesobject.h:149
namespace f4m_1405d01f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* ConcreteBoundObjectFormFactory_GetPropertyBridge(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1405d01f0

// @f4 0x1405d01f0
// BGSMod::Property::Bridge<TESNPC::InstanceData>::GetPropertyCount   bgsmod_bridge.h:139
namespace f4m_1405d0200 {
// Returns the fixed count of items this family of objects holds.
int32_t Property_Bridge_GetPropertyCount()
{
    return 6;
}
}   // namespace f4m_1405d0200

// @f4 0x1405d0200
// BGSMod::Property::Bridge<TESNPC::InstanceData>::GetPropertyDisplayName   bgsmod_bridge.h:178
namespace f4m_1405d0210 {
class TESBoundObject;
class TBO_InstanceData;
class TESNPC {
public:
    class InstanceData;
};

namespace BGSMod {
namespace Filter {
class Value;
}
namespace Property {
class Mod;

struct PropertyEntry {
    void (*apply)(TBO_InstanceData*, const Mod*, TESBoundObject*, unsigned char);
    bool (*get)(const TBO_InstanceData&, Filter::Value&);
    const char* name;
    const Setting* displayName;
    const Setting* displayScale;
    bool propertyFlag;
};

extern "C" const PropertyEntry Property_Bridge_PropertyA[];

template <class T>
class Bridge {
public:
    virtual const char* GetPropertyDisplayName(unsigned int auiIndex) const;
    virtual bool GetPropertyValue(unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const;
};

// src: PC_PDB_2019 0x1405d0210
template <>
const char* Bridge<TESNPC::InstanceData>::GetPropertyDisplayName(unsigned int auiIndex) const
{
    const PropertyEntry& property = Property_Bridge_PropertyA[auiIndex];
    const char* text = property.displayName ? property.displayName->uValue.str : nullptr;
    const char* result = text;
    if (text) {
        if (!text[0])
            result = nullptr;
    }
    return result;
}
}
}
}   // namespace f4m_1405d0210

// @f4 0x1405d0240
// BGSMod::Property::Bridge<TESNPC::InstanceData>::GetPropertyDisplayNameGS   bgsmod_bridge.h:194
namespace f4m_1405d0250 {
extern "C" {
    extern const void* DAT_143715718[];
}

void* Property_Bridge_GetPropertyDisplayNameGS(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)DAT_143715718[offset];
}
}   // namespace f4m_1405d0250

// @f4 0x1405d0260
// BGSMod::Property::Bridge<TESNPC::InstanceData>::GetPropertyDisplayScale   bgsmod_bridge.h:206
namespace f4m_1405d0270 {
// What a table entry points to at +0x20: a value with a float at +8.
struct FloatValue_1405d0270
{
	void* unk00;    // 00
	float m_value;  // 08
};

// One entry of the global table (0x30 bytes); GetFloat reads the float value, 1.0 when there is none.
struct TableEntry_1405d0270
{
	void*                 unk00;     // 00
	void*                 unk08;     // 08
	void*                 unk10;     // 10
	void*                 unk18;     // 18
	FloatValue_1405d0270* m_float;   // 20
	void*                 unk28;     // 28

	float GetFloat() const { return m_float ? m_float->m_value : 1.0f; }
};

extern TableEntry_1405d0270 Property_Bridge_PropertyA[];

// The owner of the lookup (its members are not used here).
struct TableReader_1405d0270
{
	float Property_Bridge_GetPropertyDisplayScale(uint32_t a_index) const;
};

// The float of the given table entry, or 1.0 when the entry has none.
float TableReader_1405d0270::Property_Bridge_GetPropertyDisplayScale(uint32_t a_index) const
{
	return Property_Bridge_PropertyA[a_index].GetFloat();
}
}   // namespace f4m_1405d0270

// @f4 0x1405d0290
// BGSMod::Property::Bridge<TESNPC::InstanceData>::GetPropertyHigherIsBad   bgsmod_bridge.h:218
namespace f4m_1405d02a0 {
struct Entry
{
    uint8_t unknown000;
    uint8_t unknown001[0x2F];
};

extern Entry DAT_143715728[];

uint8_t Property_Bridge_GetPropertyHigherIsBad(void* object, uint32_t index)
{
    return DAT_143715728[index].unknown000;
}
}   // namespace f4m_1405d02a0

// @f4 0x1405d02b0
// BGSMod::Property::Bridge<TESNPC::InstanceData>::GetPropertyIndex   bgsmod_bridge.h:148
namespace f4m_1405d02c0 {
extern uint8_t DAT_143715710[];

uint32_t Property_Bridge_GetPropertyIndex(uint64_t argument1,int64_t argument2)



{

  int value1;

  uint32_t value2;

  int64_t *value3;

  

  value2 = 0;

  value3 = (int64_t *)reinterpret_cast<uintptr_t>(DAT_143715710);

  do {

    if ((*value3 != 0) && (argument2 != 0)) {

      value1 = _stricmp((const char*)(*value3), (const char*)(argument2));

      if (value1 == 0) {

        return value2;

      }

    }

    value2 = value2 + 1;

    value3 = value3 + 6;

  } while (value2 < 6);

  return 0xffffffff;

}
}   // namespace f4m_1405d02c0

// @f4 0x1405d0320
// BGSMod::Property::Bridge<TESNPC::InstanceData>::GetPropertyName   bgsmod_bridge.h:167
namespace f4m_1405d0330 {
extern "C" {
    extern const void* DAT_143715710[];
}

void* Property_Bridge_GetPropertyName(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)DAT_143715710[offset];
}
}   // namespace f4m_1405d0330

// @f4 0x1405d0340
// BGSMod::Property::Bridge<TESNPC::InstanceData>::GetPropertyValue   bgsmod_bridge.h:259
namespace f4m_1405d0350 {
class TESBoundObject;
class TBO_InstanceData;
class TESNPC {
public:
    class InstanceData;
};

namespace BGSMod {
namespace Filter {
class Value;
}
namespace Property {
class Mod;

struct PropertyEntry {
    void (*apply)(TBO_InstanceData&, const Mod&, const TESBoundObject*, unsigned char);
    typedef bool (*Getter)(const TBO_InstanceData&, Filter::Value&);
    Getter get;
    const char* name;
    const Setting* displayName;
    const Setting* displayScale;
    bool propertyFlag;
};

extern "C" PropertyEntry Property_Bridge_PropertyA[];

template <PropertyEntry::Getter PropertyEntry::*member>
bool ReadProperty(const PropertyEntry& property, const TBO_InstanceData& instance, Filter::Value& value)
{
    bool success = property.*member != nullptr;
    if (success)
        success = (property.*member)(instance, value);
    return success;
}

template <class T>
class Bridge {
public:
    virtual const char* GetPropertyDisplayName(unsigned int auiIndex) const;
    virtual bool GetPropertyValue(unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const;
};

// src: PC_PDB_2019 0x1405d0350
template <>
bool Bridge<TESNPC::InstanceData>::GetPropertyValue(
    unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const
{
    return ReadProperty<&PropertyEntry::get>(Property_Bridge_PropertyA[auiIndex], instance, value);
}
}
}
}   // namespace f4m_1405d0350

// @f4 0x1405d0370
// NiColorA::GetRGBA   nicolor.h:262
namespace f4m_1405d0380 {
// addr: 0x1405d0380
// src: public symbol name, PC_PDB_2019 0x1405d0380

// A colour with four float channels.
struct NiColorA_1405d0380
{
    float r;  // 0x00
    float g;  // 0x04
    float b;  // 0x08
    float a;  // 0x0c
};

// NiColorA::GetRGBA: scales each channel to a byte and packs them with red
// in the lowest byte and alpha in the highest.
void NiColorA_GetRGBA(NiColorA_1405d0380* self, unsigned int* auiOut)
{
    unsigned char aucChannel[4];
    unsigned int auiHigh[1];

    aucChannel[1] = (unsigned char)(unsigned int)(self->g * 255.0f);
    aucChannel[2] = (unsigned char)(unsigned int)(self->b * 255.0f);
    auiHigh[0] = (unsigned int)(self->a * 255.0f) << 8;
    *auiOut = (((auiHigh[0] | aucChannel[2]) << 8 | aucChannel[1]) << 8) | (unsigned char)(unsigned int)(self->r * 255.0f);
}
}   // namespace f4m_1405d0380

// @f4 0x1405d03d0
// BSTransformExtra::GetRTTI   bstransformextra.h:30
namespace f4m_1405d03e0 {
struct NiRTTI;
extern const NiRTTI BSTransformExtra_ms_RTTI;

class BSTransformExtra {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTransformExtra::GetRTTI() const
{
    return &BSTransformExtra_ms_RTTI;
}
}   // namespace f4m_1405d03e0

// @f4 0x1405d03e0
// BSFlattenedBoneRef::GetRotate   bsflattenedbonetree.h:616
namespace f4m_1405d03f0 {
struct Data_1405d03f0
{
    uint8_t unk00[0x30];
    uint8_t value[8]; // 0x30
};

extern uint8_t NiMatrix3_IDENTITY[]; // the default value

// A 0xa0-byte entry: its own value at 0, or an override at 0x88.
struct Entry_1405d03f0
{
    uint8_t         value[0x88]; // 0x00
    Data_1405d03f0* override;    // 0x88
    uint8_t         unk90[0x10];
};

struct Owner_1405d03f0
{
    uint8_t          unk000[0x30];
    uint8_t          value[0x118]; // 0x30
    Entry_1405d03f0* entries;      // 0x148
};

struct Ref_1405d03f0
{
    void* BSFlattenedBoneRef_GetRotate() const;

    Owner_1405d03f0* owner; // 0x00
    int32_t          index; // 0x08
};

void* Ref_1405d03f0::BSFlattenedBoneRef_GetRotate() const
{
    if (owner)
    {
        if (index >= 0)
        {
            Entry_1405d03f0* entry = &owner->entries[index];
            return entry->override ? entry->override->value : entry->value;
        }
        return owner->value;
    }
    return NiMatrix3_IDENTITY;
}
}   // namespace f4m_1405d03f0

// @f4 0x1405d0420
// TESRace::GetSexFaceOffset   tesrace.h:717
namespace f4m_1405d0430 {
float TESRace_GetSexFaceOffset(int apArg1)
{
    if (apArg1 == 0)
    {
        return -2.0f;
    }
    return 2.0f;
}
}   // namespace f4m_1405d0430

// @f4 0x1405d0440
// TESRace::GetTintingTemplate   tesrace.h:734
namespace f4m_1405d0450 {
// src: reasoned
struct Owner_1405d0450
{
    void* TESRace_GetTintingTemplate(int32_t index) const;

    uint8_t unk000[0x698];
    void**  slots[1]; // 0x698, indexed
};

// The value in the indexed slot, or NULL when the slot is empty.
void* Owner_1405d0450::TESRace_GetTintingTemplate(int32_t index) const
{
    void** slot = slots[index];
    return slot ? *slot : NULL;
}
}   // namespace f4m_1405d0450

// @f4 0x1405d0460
// BGSMod::Property::Bridge<TESNPC::InstanceData>::GetViewablePropertyName   bgsmod_bridge.h:229
namespace f4m_1405d0470 {
struct FUN_140319dc0_Result
{
    uint8_t unknown000;
};

class FUN_140319dc0_Object
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual FUN_140319dc0_Result* unknown010() = 0;
};

FUN_140319dc0_Result* Property_Bridge_GetViewablePropertyName(FUN_140319dc0_Object* object)
{
    FUN_140319dc0_Result* result = object->unknown010();
    uint8_t code = result->unknown000;
    if (code == 0x65 || code == 0x70 || code == 0x76)
        return result + 2;
    return result + 1;
}
}   // namespace f4m_1405d0470

// @f4 0x1405d06c0
// BSTArray<BGSHeadPart *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1405d06d0 {
struct DispatchView1405d06d0 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView1405d06d0* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve(void* self, uint32_t index)
{
    DispatchView1405d06d0 view = { DAT_142c49db8, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace f4m_1405d06d0

// @f4 0x1405d0800
// BGSHeadPart::IsHeadPartInList   bgsheadpart.h:137
namespace f4m_1405d0810 {
struct PointerCollection
{
    uint8_t collectionState[0x78];
    const void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t Find(const void* key) const
    {
        const uint32_t entryCount = count;
        uint32_t found = uint32_t(-1);
        for (uint32_t index = 0; index < entryCount; ++index)
        {
            if (found != uint32_t(-1))
            {
                break;
            }
            if (entries[index] == key)
            {
                found = index;
            }
        }
        return found;
    }
};

bool BGSHeadPart_IsHeadPartInList(const PointerCollection* collection, const void* key)
{
    return collection->Find(key) != uint32_t(-1);
}
}   // namespace f4m_1405d0810

// @f4 0x1405d0870
// TESActorBase::ModActorValue   tesactorbase.h:107
namespace f4m_1405d0880 {
// Does nothing (an empty override or callback).
void TESActorBase_ModActorValue()
{
}
}   // namespace f4m_1405d0880

// @f4 0x1405d0880
// BSTArray<BSTEventSink<MenuOpenCloseEvent> *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1405d0890 {
struct BSTEventSinkMenuOpenCloseEvent;  // BSTEventSink<MenuOpenCloseEvent>

// BSTArray<BSTEventSink<MenuOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMenuOpenCloseEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkMenuOpenCloseEvent*));
}
}   // namespace f4m_1405d0890

// @f4 0x1405d08b0
// BSTArray<BGSHeadPart *,BSScrapArrayAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1405d08c0 {
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}





void BSTArray_MoveItems(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rax = (void*)param_rcx;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);
    
    
    
    
    
    
    
    
    
    uint32_t stack_28 = 8;
    uint32_t stack_20 = param_r9;
    uint32_t arg_r8 = param_r8;
    uint32_t arg_rdx = param_rdx;

    BSTArrayBase_MoveItems(
        (BSTArrayBase*)((uint8_t*)param_rcx + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}
}   // namespace f4m_1405d08c0

// @f4 0x1405d08e0
// BSTArray<BGSRelationship *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1405d08f0 {
struct BGSRelationship;  // BGSRelationship

// BSTArray<BGSRelationship*, BSTArrayHeapAllocator>
struct BGSRelationshipPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSRelationshipPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BGSRelationship*));
}
}   // namespace f4m_1405d08f0

// @f4 0x1405d0910
// BSTArray<TESBoundObject *,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1405d0920 {
struct TESBoundObject;  // TESBoundObject

// BSTArray<TESBoundObject*, BSTArrayHeapAllocator>
struct TESBoundObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESBoundObjectPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESBoundObject*));
}
}   // namespace f4m_1405d0920

// @f4 0x1405d0940
// BSTBTreePolicy<BGSCharacterMorph::Group const *,BGSCharacterMorph::Group const *,BSTScrapSet<BGSCharacterMorph::Group const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::MoveToNode   bstbtree.h:952
namespace f4m_1405d0950 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_1405d0950

// @f4 0x1405d09c0
// BSTBTreePolicy<BGSCharacterMorph::Group const *,BGSCharacterMorph::Group const *,BSTScrapSet<BGSCharacterMorph::Group const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_1405d09d0 {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_1405d09d0

// @f4 0x1405d0a10
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:148
namespace f4m_1405d0a20 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_1405d0a20

// @f4 0x1405d0a20
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Transform,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:148
namespace f4m_1405d0a30 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_1405d0a30

// @f4 0x1405d0a30
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESN   bstscattertable.h:148
namespace f4m_1405d0a40 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_1405d0a40

// @f4 0x1405d0a40
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTa   bstscattertable.h:148
namespace f4m_1405d0a50 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_5()
{
}
}   // namespace f4m_1405d0a50

// @f4 0x1405d0a50
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,Actor *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TE   bstscattertable.h:148
namespace f4m_1405d0a60 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_6()
{
}
}   // namespace f4m_1405d0a60

// @f4 0x1405d0a60
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,enum BGSCharacterMorph::BODY_MORPH_REGION,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapA   bstscattertable.h:148
namespace f4m_1405d0a70 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_7()
{
}
}   // namespace f4m_1405d0a70

// @f4 0x1405d0a70
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>::PageEnd   bstobjectarena.h:66
namespace f4m_1405d0a80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* BSTObjectArena_PageEnd(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1405d0a80

// @f4 0x1405d0a80
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>::PageEndT   bstobjectarena.h:68
namespace f4m_1405d0a90 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* BSTObjectArena_PageEndT(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1405d0a90

// @f4 0x1405d0a90
// ActorValue::QACTION_POINTS   actorvalue.h:192
namespace f4m_1405d0aa0 {
struct Ret {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_QInstance_2();
void* ActorValue_QACTION_POINTS() { return *(void**)((char*)BSTSingletonImplicit_QInstance_2() + 0x8); }
}   // namespace f4m_1405d0aa0

// @f4 0x1405d0b60
// BSTBTreePolicy<BGSCharacterMorph::Group const *,BGSCharacterMorph::Group const *,BSTScrapSet<BGSCharacterMorph::Group const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::QContainsKeyImpl   bstbtree.h:347
namespace f4m_1405d0b70 {
// A node of a sorted tree of 64-bit keys: up to six keys and seven children.
struct KeyTreeNode {
    uint64_t keys[6];
    KeyTreeNode* children[7];
    uint32_t keyCount;
};

struct KeyTree {
    void* unk00;
    void* unk08;
    KeyTreeNode* root;

    bool Contains(const uint64_t& key) const;
};

// src: reasoned name (a bisecting membership test that returns found/not found)
// Returns whether the tree holds the key, bisecting each node's sorted keys and descending into the child that
// would hold it.
bool KeyTree::Contains(const uint64_t& key) const
{
    if (root) {
        KeyTreeNode* node = root;
        bool found = false;
        do {
            uint32_t count = node->keyCount;
            uint32_t low = 0;
            uint32_t high = count;
            while (low < high) {
                uint32_t middle = (low + high) >> 1;
                if (key <= node->keys[middle]) {
                    high = middle;
                } else {
                    low = middle + 1;
                }
            }
            if (high < count && node->keys[high] == key) {
                found = true;
                break;
            }
            node = node->children[high];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace f4m_1405d0b70

// @f4 0x1405d0fb0
// ActorValue::QSPEED_MULT   actorvalue.h:263
namespace f4m_1405d0fc0 {
// ActorValue_QSPEED_MULT: the pointer at +0x238 of the object BSTSingletonImplicit_QInstance_2 returns.
// src: reasoned (name unknown)
struct Inner_1405d0fc0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    void*    value;  // 238
};

Inner_1405d0fc0* BSTSingletonImplicit_QInstance_2();

void* ActorValue_QSPEED_MULT()
{
    return BSTSingletonImplicit_QInstance_2()->value;
}
}   // namespace f4m_1405d0fc0

// @f4 0x1405d1290
// BSTEventSource<MenuOpenCloseEvent>::RegisterSink   bstevent.h:131
namespace f4m_1405d12a0 {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void BSTEventSource_RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_RegisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_1405d12a0

// @f4 0x1405d1440
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:916
namespace f4m_1405d1450 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_1405d1450
{
    unsigned int key;
    unsigned int pad04;
    Entry_FUN_1405d1450* next;
};

struct Table_FUN_1405d1450
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_1405d1450* entries;
};

void BSTScatterTableKernel_SetAt_7(Table_FUN_1405d1450* table, Entry_FUN_1405d1450* entries, unsigned int hash, Entry_FUN_1405d1450* source);

void BSTScatterTableBase_Rehash_2(Table_FUN_1405d1450* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_1405d1450* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_1405d1450* entries = (Entry_FUN_1405d1450*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_1405d1450), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_1405d1450* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_7(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1405d1450

// @f4 0x1405d1550
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Transform,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:916
namespace f4m_1405d1560 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_1405d1560
{
    unsigned int key;
    unsigned int pad04;
    void* value[4];
    Entry_FUN_1405d1560* next;
};

struct Table_FUN_1405d1560
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_1405d1560* entries;
};

void BSTScatterTableKernel_SetAt_8(Table_FUN_1405d1560* table, Entry_FUN_1405d1560* entries, unsigned int hash, Entry_FUN_1405d1560* source);

void BSTScatterTableBase_Rehash_4(Table_FUN_1405d1560* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_1405d1560* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_1405d1560* entries = (Entry_FUN_1405d1560*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_1405d1560), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_1405d1560* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_8(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1405d1560

// @f4 0x1405d1660
// BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC   bstscattertable.h:916
namespace f4m_1405d1670 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_9(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_5();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_5() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_9(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1405d1670

// @f4 0x1405d1770
// BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *,BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTabl   bstscattertable.h:916
namespace f4m_1405d1780 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_10(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_6();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_6() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_10(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1405d1780

// @f4 0x1405d1880
// BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *,Actor *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESN   bstscattertable.h:916
namespace f4m_1405d1890 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_11(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_11(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1405d1890

// @f4 0x1405d1990
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,enum BGSCharacterMorph::BODY_MORPH_REGION,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAll   bstscattertable.h:916
namespace f4m_1405d19a0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_12(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_3();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_3() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_12(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1405d19a0

// @f4 0x1405d1aa0
// BSSimpleList<TESNPC *>::Remove   bssimplelist.inl:125
namespace f4m_1405d1ab0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_Remove(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                BSSimpleList_RemoveAll(second, 0);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            BSSimpleList_RemoveAll(node, 0);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_1405d1ab0

// @f4 0x1405d1bd0
// BSTArray<BGSHeadPart *,BSScrapArrayAllocator>::Remove   bstarray.inl:1040
namespace f4m_1405d1be0 {
void BSTArray_Remove_2(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x8);
        base->size -= count;
    }
}
}   // namespace f4m_1405d1be0

// @f4 0x1405d1c40
// BSTArray<BGSRelationship *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1405d1c50 {
void BSTArray_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1405d1c50

// @f4 0x1405d1ca0
// BSTArray<TESBoundObject *,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_1405d1cb0 {
void BSTArray_Remove_3(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1405d1cb0

// @f4 0x1405d1d00
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BGSCharacterMorph::Transform,BSTDefaultScatterTable<unsigned int,BGSCharacterMorph::Transform> > >::Remove   bsthashmap.h:238
namespace f4m_1405d1d10 {
struct UnkMap_1405d1d10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1405d1d10
{
    uint64_t unk00;
    UnkMap_1405d1d10 map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_3(UnkMap_1405d1d10* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove(UnkOwner_1405d1d10* a_this, const uint32_t* a_key)
{
    UnkMap_1405d1d10* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_3(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1405d1d10

// @f4 0x1405d1d50
// BSTHashMapBase<BSTHashMapTraits<TESNPC const *,float,BSTDefaultScatterTable<TESNPC const *,float> > >::Remove   bsthashmap.h:238
namespace f4m_1405d1d60 {
struct UnkTable_1405d1d60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1405d1d60
{
    uint64_t unk00;
    UnkTable_1405d1d60 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_2(UnkTable_1405d1d60* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_2(UnkOwner_1405d1d60* owner, uint64_t* key)
{
    UnkTable_1405d1d60* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_2(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1405d1d60

// @f4 0x1405d1da0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Transform,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:691
namespace f4m_1405d1db0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_3(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_3(self, a, b, c, scratch);
}
}   // namespace f4m_1405d1db0

// @f4 0x1405d1dc0
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESN   bstscattertable.h:691
namespace f4m_1405d1dd0 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_2(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_2(self, a, b, c, scratch);
}
}   // namespace f4m_1405d1dd0

// @f4 0x1405d1de0
// BSSimpleList<TESNPC *>::RemoveAll   bssimplelist.inl:19
namespace f4m_1405d1df0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSSimpleList_RemoveAll(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace f4m_1405d1df0

// @f4 0x1405d1eb0
// BSTArray<BGSHeadPart *,BSScrapArrayAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_1405d1ec0 {
class BGSHeadPart;

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator> : BSScrapArrayAllocator, BSTArrayBase  // src: PDB 1.10.155
struct HeadPartArray : BSScrapArrayAllocator, BSTArrayBase
{
    BGSHeadPart** RemoveAt(const struct HeadPartIterator& where);
};

// BSTArrayIterator<BGSHeadPart*>  // src: PDB 1.10.155
struct HeadPartIterator
{
    BGSHeadPart** pCurrent;
};

// Element position of an iterator, in elements.  src: reasoned
struct ElementIndex
{
    __int64 value;
    ElementIndex(const HeadPartIterator& where, const HeadPartArray* array)
        : value(((char*)where.pCurrent - (char*)array->data) >> 3) {}
};

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>::RemoveAt  // src: PDB 1.10.155
// Removes the element at the iterator and returns an iterator to the element that took its place.
HeadPartIterator* BSTArray_RemoveAt(HeadPartArray* array, HeadPartIterator* result, const HeadPartIterator& where)
{
    ElementIndex index(where, array);
    uint32_t iSize = array->size;
    BGSHeadPart** pBuffer = (BGSHeadPart**)array->data;
    if (iSize == 1)
    {
        if (pBuffer)
            array->size = 0;
    }
    else
    {
        array->MoveItems(pBuffer, (uint32_t)index.value, (uint32_t)index.value + 1u, iSize - (uint32_t)index.value - 1u, 8u);
        --array->size;
    }
    if (array->size == 0)
        result->pCurrent = 0;
    else
        result->pCurrent = (BGSHeadPart**)((char*)array->data + 8 * (uint64_t)(uint32_t)index.value);
    return result;
}
}   // namespace f4m_1405d1ec0

// @f4 0x1405d1f50
// BSTHashMapBase<BSTHashMapTraits<unsigned int,float,BSTDefaultScatterTable<unsigned int,float> > >::RemoveAt   bsthashmap.h:228
namespace f4m_1405d1f60 {
// BSTHashMapBase_RemoveAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_1405d1f60
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_1405d1f60
{
	void*           vtbl;   // 00
	Table_1405d1f60 table;  // 08

	void BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value);
};
void Owner_1405d1f60::BSTHashMapBase_RemoveAt(const uint32_t& a_key, void* a_value)
{
	Table_1405d1f60* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_1405d1f60

// @f4 0x1405d1fb0
// BSTHashMapBase<BSTHashMapTraits<TESNPC const *,BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> *,BSTDefaultScatterTable<TESNPC const *,BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_1405d1fc0 {
// BSTHashMapBase_RemoveAt_2: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1405d1fc0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_4(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_1405d1fc0
{
	void*           vtbl;   // 00
	Table_1405d1fc0 table;  // 08

	void BSTHashMapBase_RemoveAt_2(void* const& a_key, void* a_value);
};
void Owner_1405d1fc0::BSTHashMapBase_RemoveAt_2(void* const& a_key, void* a_value)
{
	Table_1405d1fc0* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_4(t->entries, hash, a_key, value);
}
}   // namespace f4m_1405d1fc0

// @f4 0x1405d2010
// BSTHashMapBase<BSTHashMapTraits<TESNPC const *,Actor *,BSTDefaultScatterTable<TESNPC const *,Actor *> > >::RemoveAt   bsthashmap.h:228
namespace f4m_1405d2020 {
// BSTHashMapBase_RemoveAt_3: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1405d2020
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_5(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_1405d2020
{
	void*           vtbl;   // 00
	Table_1405d2020 table;  // 08

	void BSTHashMapBase_RemoveAt_3(void* const& a_key, void* a_value);
};
void Owner_1405d2020::BSTHashMapBase_RemoveAt_3(void* const& a_key, void* a_value)
{
	Table_1405d2020* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_5(t->entries, hash, a_key, value);
}
}   // namespace f4m_1405d2020

// @f4 0x1405d2070
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:681
namespace f4m_1405d2080 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_1405d2080

// @f4 0x1405d20a0
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTa   bstscattertable.h:681
namespace f4m_1405d20b0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_4(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_2(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_4(a, b, c, d, &value);
}
}   // namespace f4m_1405d20b0

// @f4 0x1405d20d0
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,Actor *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TE   bstscattertable.h:681
namespace f4m_1405d20e0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_5(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_3(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_5(a, b, c, d, &value);
}
}   // namespace f4m_1405d20e0

// @f4 0x1405d2100
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1442
namespace f4m_1405d2110 {
struct ScatterEntry {
    uint32_t key;
    uint32_t value;
    ScatterEntry* next;
};

struct ScatterRange {
    ScatterEntry* current;
    ScatterEntry* end;
};

struct ScatterTable {
    uint32_t field_00;
    uint32_t hashSize;
    uint32_t count;
    uint32_t field_0c;
    ScatterEntry* sentinel;
    uint64_t field_18;
    ScatterEntry* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

static bool IsEmptyEntry(const ScatterEntry* entry, const ScatterEntry* end) {
    return entry < end && entry->next == 0;
}

// Removes the current entry from its chain (or moves a later entry into its place), then advances the range
// past empty slots.
ScatterRange* BSTScatterTableBase_RemoveAtImpl(ScatterTable* table, ScatterRange* __restrict result, ScatterRange* __restrict in) {
    ScatterEntry* current = in->current;
    if (current != 0) {
        ScatterEntry* next = current->next;
        if (next != 0) {
            ScatterEntry* vacated;
            if (next == table->sentinel) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, current->key, 0);
                ScatterEntry* bucket = &table->entries[(table->hashSize - 1) & hash];
                if (bucket != current) {
                    ScatterEntry* previous = bucket;
                    while (previous->next != current) {
                        previous = previous->next;
                    }
                    previous->next = table->sentinel;
                }
                vacated = current;
                ++current;
            } else {
                current->key = next->key;
                current->value = next->value;
                current->next = next->next;
                if (next < current) {
                    ++current;
                }
                vacated = next;
            }
            vacated->next = 0;
            ++table->count;
        }
        while (IsEmptyEntry(current, in->end)) {
            ++current;
        }
    }
    result->current = current;
    result->end = in->end;
    return result;
}

}   // namespace f4m_1405d2110

// @f4 0x1405d21f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1150
namespace f4m_1405d2200 {
// BSTScatterTableBase_RemoveAtImpl_2: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1405d2200
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_2(const uint32_t& a_key, void* a_value);
};

void Table_1405d2200::BSTScatterTableBase_RemoveAtImpl_2(const uint32_t& a_key, void* a_value)
{
	Table_1405d2200* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_1405d2200

// @f4 0x1405d2250
// BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *,BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTabl   bstscattertable.h:1150
namespace f4m_1405d2260 {
// BSTScatterTableBase_RemoveAtImpl_3: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1405d2260
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_4(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_3(void* const& a_key, void* a_value);
};

void Table_1405d2260::BSTScatterTableBase_RemoveAtImpl_3(void* const& a_key, void* a_value)
{
	Table_1405d2260* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_4(t->entries, hash, a_key, value);
}
}   // namespace f4m_1405d2260

// @f4 0x1405d22b0
// BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *,Actor *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESN   bstscattertable.h:1150
namespace f4m_1405d22c0 {
// BSTScatterTableBase_RemoveAtImpl_4: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1405d22c0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_5(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_4(void* const& a_key, void* a_value);
};

void Table_1405d22c0::BSTScatterTableBase_RemoveAtImpl_4(void* const& a_key, void* a_value)
{
	Table_1405d22c0* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_5(t->entries, hash, a_key, value);
}
}   // namespace f4m_1405d22c0

// @f4 0x1405d2310
// BSTArray<BSTEventSink<MenuOpenCloseEvent> *,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1405d2320 {
void BSTArray_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_1405d2320

// @f4 0x1405d2370
// BSTArray<BGSHeadPart *,BSScrapArrayAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_1405d2380 {
void BSTArray_RemoveFast_2(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x8);
    base->size -= count;
}
}   // namespace f4m_1405d2380

// @f4 0x1405d23d0
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_1405d23e0 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page_1405d23e0 {
    uint8_t items[0x30];
    Page_1405d23e0* next;
};

struct ChunkQueue_1405d23e0 {
    uint64_t unk00;
    Page_1405d23e0* head;
    Page_1405d23e0** tailNext;
    Page_1405d23e0* tail;
    Page_1405d23e0* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_1405d23e0(ChunkQueue_1405d23e0* queue, bool freePages) {
    Page_1405d23e0* cur = queue->head;
    Page_1405d23e0* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace f4m_1405d23e0

// @f4 0x1405d2440
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Transform,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1159
namespace f4m_1405d2450 {
struct UnkMap_1405d2450
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_3(UnkMap_1405d2450* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl(UnkMap_1405d2450* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_3(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1405d2450

// @f4 0x1405d2490
// BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC   bstscattertable.h:1159
namespace f4m_1405d24a0 {
struct HashMap_1405d24a0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_2(HashMap_1405d24a0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_2(HashMap_1405d24a0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_2(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_1405d24a0

// @f4 0x1405d24e0
// BGSTypedKeywordValueArray<2>::RemoveKeyword   bgskeyword.h:534
namespace f4m_1405d24f0 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // allocates from the heap

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// A form index (empty is 0xFFFF), allocated on the engine heap.
struct D24F0Index {
    uint16_t value;   // 00

    D24F0Index() : value(0xFFFF) {}

    static void* operator new[](size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    static void operator delete[](void* block)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.MemoryManager_Deallocate(block, false);
    }
};

// A list of form indices.
struct D24F0List {
    D24F0Index* indices;   // 00
    uint32_t count;       // 08
};

class D24F0Form;

D24F0Form* BGSKeyword_GetTypedKeywordByIndex(uint32_t kind, uint16_t index);   // the form an index names

// src: reasoned name (removes a form from an index list; the real name is not known yet).
// Finds the form's index and, when listed, makes a list one shorter without it and frees the old list.
void BGSTypedKeywordValueArray_RemoveKeyword(D24F0List* list, D24F0Form* form)
{
    if (!form) {
        return;
    }
    uint32_t found = 0xFFFFFFFF;
    for (uint32_t i = 0; i < list->count; ++i) {
        if (BGSKeyword_GetTypedKeywordByIndex(2, list->indices[i].value) == form) {
            found = i;
            i = list->count;
        }
    }
    if (found == 0xFFFFFFFF) {
        return;
    }
    D24F0Index* indices = new D24F0Index[list->count - 1];
    uint32_t kept = 0;
    for (uint32_t i = 0; i < list->count; ++i) {
        if (i != found) {
            D24F0Index* slot = &indices[kept++];
            *slot = list->indices[i];
        }
    }
    delete[] list->indices;
    --list->count;
    list->indices = indices;
}
}   // namespace f4m_1405d24f0

// @f4 0x1405d2640
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>::Reserve   bstobjectarena.h:72
namespace f4m_1405d2650 {
// A block of six 8-byte slots followed by the next-block link.
struct Block_1405d2650
{
    uint64_t         slots[6]; // 0x00
    Block_1405d2650* next;     // 0x30
};

// A queue of 8-byte slots kept in linked blocks.
struct SlotQueue_1405d2650
{
    uint64_t* BSTObjectArena_Reserve();
    Block_1405d2650* BSTObjectArenaScrapAlloc_Allocate(uint64_t size); // allocates a block

    uint8_t           unk00[0x10];
    Block_1405d2650** tail;      // 0x10, link to fill with the next block
    Block_1405d2650*  current;   // 0x18
    Block_1405d2650*  freeList;  // 0x20
    uint64_t*         cursor;    // 0x28
    Block_1405d2650*  first;     // 0x30
    uint32_t          count;     // 0x38
};

// Reserves the next slot, starting a new block when the current one is full.
uint64_t* SlotQueue_1405d2650::BSTObjectArena_Reserve()
{
    if (!current || cursor == current->slots + 6)
    {
        Block_1405d2650* block = freeList;
        if (block)
        {
            freeList = block->next;
        }
        else
        {
            block = BSTObjectArenaScrapAlloc_Allocate(sizeof(Block_1405d2650));
        }
        if (block)
        {
            block->next = NULL;
            *tail = block;
            tail = &block->next;
        }
        current = block;
        cursor = block->slots;
        if (!first)
        {
            first = block;
        }
    }
    ++count;
    return cursor++;
}
}   // namespace f4m_1405d2650

// @f4 0x1405d26f0
// BSTArray<TESBoundObject *,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1405d2700 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1405d2700

// @f4 0x1405d27b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned   bstscattertable.h:370
namespace f4m_1405d27c0 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_7(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_1405d27c0

// @f4 0x1405d2940
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Transform,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:370
namespace f4m_1405d2950 {
// An entry of the map (48 bytes): its key first and the chain link at +0x28 (the sentinel ends a chain; NULL marks a
// free entry).
struct C2950Entry {
    uint32_t key;           // 00
    char unk04[0x24];       // 04
    C2950Entry* next;       // 28
};

// The map: its capacity (a power of two), free entry count, the free search position and the chain sentinel.
struct C2950Map {
    uint32_t unk00;              // 00
    uint32_t capacity;           // 04
    uint32_t freeCount;          // 08
    uint32_t freeIndex;          // 0C
    C2950Entry* sentinel;        // 10
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // hashes a key

// Takes a free entry, searching backwards from the last position.
inline C2950Entry* C2950TakeFree(C2950Map* map, C2950Entry* entries)
{
    C2950Entry* found = NULL;
    if (map->freeCount) {
        do {
            map->freeIndex = (map->freeIndex - 1) & (map->capacity - 1);
            C2950Entry* entry = &entries[map->freeIndex];
            if (!entry->next) {
                found = entry;
            }
        } while (!found);
        --map->freeCount;
    }
    return found;
}

// src: reasoned name (the insert of a scatter-table map with 48-byte entries; the real name is not known yet).
// Inserts a new entry under its hash: into an empty home entry directly; otherwise into a free entry chained after
// the home entry (when the entry there belongs to that chain) or into the home entry after moving the displaced
// entry to the free one. Returns false only when there are no entries.
bool BSTScatterTableKernel_SetAt_8(C2950Map* map, C2950Entry* entries, uint32_t hash, const C2950Entry* item)
{
    if (entries) {
        C2950Entry* entry = &entries[hash & (map->capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(C2950Entry), item, sizeof(C2950Entry));
            entry->next = map->sentinel;
            --map->freeCount;
            return true;
        }
        C2950Entry* freeEntry = C2950TakeFree(map, entries);
        uint32_t homeHash;
        BSCRC32_GenerateCRC_2(&homeHash, entry->key, 0);
        C2950Entry* home = &entries[homeHash & (map->capacity - 1)];
        if (entry == home) {
            memcpy_s(freeEntry, sizeof(C2950Entry), item, sizeof(C2950Entry));
            freeEntry->next = entry->next;
            entry->next = freeEntry;
        } else {
            C2950Entry* previous = home;
            while (previous->next != entry) {
                previous = previous->next;
            }
            memcpy_s(freeEntry, sizeof(C2950Entry), entry, sizeof(C2950Entry));
            previous->next = freeEntry;
            memcpy_s(entry, sizeof(C2950Entry), item, sizeof(C2950Entry));
            entry->next = map->sentinel;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1405d2950

// @f4 0x1405d2ae0
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESN   bstscattertable.h:370
namespace f4m_1405d2af0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_3(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_9(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1405d2af0

// @f4 0x1405d2c30
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTa   bstscattertable.h:370
namespace f4m_1405d2c40 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_4(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_10(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_4(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1405d2c40

// @f4 0x1405d2d80
// BSTScatterTableKernel<BSTScatterTableTraits<TESNPC const *,Actor *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TE   bstscattertable.h:370
namespace f4m_1405d2d90 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_11(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1405d2d90

// @f4 0x1405d2ed0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,enum BGSCharacterMorph::BODY_MORPH_REGION,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapA   bstscattertable.h:370
namespace f4m_1405d2ee0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_12(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_5(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_12(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_5(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_1405d2ee0

// @f4 0x1405d3020
// BSTBTreePolicy<BGSCharacterMorph::Group const *,BGSCharacterMorph::Group const *,BSTScrapSet<BGSCharacterMorph::Group const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl   bstbtree.h:259
namespace f4m_1405d3030 {
struct BTreeNode {
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTree {
    void* field_0;
    uint32_t size;
    uint32_t nodeCount;
    BTreeNode* root;
    BTreeNode* freeList;
};

struct BTreeSplit {
    uint64_t key;
    BTreeNode* right;
};

struct BTreeInsertState {
    bool* owner;
    uint32_t added;
};

BTreeNode* BSTObjectArenaScrapAlloc_Allocate(BTree* tree, uint32_t size);
bool BSTBTreePolicy_InsertEntry(BTree* tree, BTreeNode* node, int* split, BTreeSplit* result, const uint64_t* key, void* value,
                   BTreeInsertState* state, bool replace);

bool BSTBTreePolicy_SetAtImpl(BTree* tree, const uint64_t* key, void* value)
{
    if (!tree->root) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 0;
        tree->root = node;
        node->children[0] = 0;
    }
    BTreeNode* root = tree->root;
    bool seen;
    BTreeSplit result;
    result.right = 0;
    int split = 0;
    BTreeInsertState state = { &seen, 1 };
    bool added = BSTBTreePolicy_InsertEntry(tree, root, &split, &result, key, value, &state, false);
    if (split) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 1;
        node->children[0] = root;
        node->keys[0] = result.key;
        node->children[1] = result.right;
        tree->root = node;
    }
    tree->size += state.added;
    return added;
}
}   // namespace f4m_1405d3030

// @f4 0x1405d3140
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1077
namespace f4m_1405d3150 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1405d3150
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_1405d3150* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_2(HashMap_1405d3150* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl(HashMap_1405d3150* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_2(map);
    }
}
}   // namespace f4m_1405d3150

// @f4 0x1405d31d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Transform,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1077
namespace f4m_1405d31e0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1405d31e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(HashMap_1405d31e0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_4(HashMap_1405d31e0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_8(HashMap_1405d31e0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_4(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_4(map);
    }
}
}   // namespace f4m_1405d31e0

// @f4 0x1405d3260
// BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESNPC   bstscattertable.h:1077
namespace f4m_1405d3270 {
struct HashMap_1405d3270
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_5(HashMap_1405d3270* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_5(HashMap_1405d3270* map);

void BSTScatterTableBase_SetAtImpl_9(HashMap_1405d3270* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_5(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_5(map);
}
}   // namespace f4m_1405d3270

// @f4 0x1405d32f0
// BSTScatterTableBase<BSTScatterTableTraits<TESNPC const *,BSTArray<BGSHeadPart *,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESNPC const *>,BSTScatterTabl   bstscattertable.h:1077
namespace f4m_1405d3300 {
struct HashMap_1405d3300
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_6(HashMap_1405d3300* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_6(HashMap_1405d3300* map);

void BSTScatterTableBase_SetAtImpl_10(HashMap_1405d3300* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_6(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_6(map);
}
}   // namespace f4m_1405d3300

// @f4 0x1405d3380
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,enum BGSCharacterMorph::BODY_MORPH_REGION,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAll   bstscattertable.h:1077
namespace f4m_1405d3390 {
struct HashMap_1405d3390
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_1405d3390* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_3(HashMap_1405d3390* map);

void BSTScatterTableBase_SetAtImpl_11(HashMap_1405d3390* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_3(map);
}
}   // namespace f4m_1405d3390

// @f4 0x1405d3460
// BSFlattenedBoneTree::SetBoneRotate   bsflattenedbonetree.h:913
namespace f4m_1405d3470 {
// Sets the rotation of one slot: written to the attached object's local transform when the
// slot has an object, otherwise kept in the slot itself.
struct NiMatrixRow
{
    float x;
    float y;
    float z;
    float w;

    NiMatrixRow& operator=(const NiMatrixRow& other)
    {
        float newW = other.w;
        float newZ = other.z;
        float newY = other.y;
        float newX = other.x;
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
        return *this;
    }
};

struct NiMatrix3
{
    NiMatrixRow entry[3];
};

struct SlotObject
{
    uint8_t unk00[0x30];
    NiMatrix3 rotate;
};

struct Slot
{
    NiMatrix3 rotate;
    uint8_t unk30[0x58];
    SlotObject* object;
    uint8_t unk90[0x10];
};

struct SlotOwner
{
    uint8_t unk000[0x148];
    Slot* slots;

    void BSFlattenedBoneTree_SetBoneRotate(int index, const NiMatrix3& rotate);
};

void SlotOwner::BSFlattenedBoneTree_SetBoneRotate(int index, const NiMatrix3& rotate)
{
    Slot& slot = slots[index];
    if (slot.object)
        slot.object->rotate = rotate;
    else
        slot.rotate = rotate;
}
}   // namespace f4m_1405d3470

// @f4 0x1405d3560
// PlayerCharacter::SetCharGenRace   playercharacter.h:1274
namespace f4m_1405d3570 {
struct Obj {
    char m_pad_0x0[0xd10];
    void* m_value;
};

void PlayerCharacter_SetCharGenRace(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1405d3570

// @f4 0x1405d3570
// TESActorBase::SetCombatStyle   tesactorbase.h:91
namespace f4m_1405d3580 {
// src: RTTI .?AVTESActorBase@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESActorBase {
public:
    virtual void TESActorBase_SetCombatStyle();  // vtable slot 105
};

// Does nothing in this class.
void TESActorBase::TESActorBase_SetCombatStyle()
{
}
}   // namespace f4m_1405d3580

// @f4 0x1405d3580
// TESNPC::SetCrimeFaction   tesnpc.h:342
namespace f4m_1405d3590 {
struct Obj {
    char m_pad_0x0[0x2c8];
    void* m_value;
};

void TESNPC_SetCrimeFaction(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1405d3590

// @f4 0x1405d3590
// TESNPC::SetFaceNPC   tesnpc.h:348
namespace f4m_1405d35a0 {
struct Obj {
    char m_pad_0x0[0x270];
    void* m_value;
};

void TESNPC_SetFaceNPC(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1405d35a0

// @f4 0x1405d35a0
// BSTBTreePolicy<BGSCharacterMorph::Group const *,BGSCharacterMorph::Group const *,BSTScrapSet<BGSCharacterMorph::Group const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::Node::SetFromAccum   bstbtree.h:188
namespace f4m_1405d35b0 {
struct ValuePair
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Container
{
    uint64_t unknown000[1];
    uint8_t unknown008[0x28];
    uint64_t unknown030[1];
};

void BSTBTreePolicy_Node_SetFromAccum(Container* container, uint32_t index, const ValuePair* pair)
{
    uint64_t* slot = container->unknown000 + index;
    if (slot != nullptr)
    {
        *slot = pair->unknown000;
    }
    uint64_t value = pair->unknown008;
    ++index;
    container->unknown030[index] = value;
}
}   // namespace f4m_1405d35b0

// @f4 0x1405d35c0
// PlayerCharacter::SetHelloActor   playercharacter.h:809
namespace f4m_1405d35d0 {
// Returns the value for the argument.  src: reasoned name
extern "C" void* Actor_GetActorHandle(void* a2, void* aOut);

// The object being updated.  src: reasoned name
struct Self
{
    char pad000[0xd78];
    int m_iD78;  // 0xD78
};

// Copies the argument's value into the object.
// src: reasoned name
void PlayerCharacter_SetHelloActor(Self* self, void* a2)
{
    if (a2 == NULL)
        return;

    int value;
    int* result = (int*)Actor_GetActorHandle(a2, &value);
    self->m_iD78 = *result;
}
}   // namespace f4m_1405d35d0

// @f4 0x1405d35f0
// BGSTypedKeywordValue<2>::SetKeyword   bgskeyword.h:228
namespace f4m_1405d3600 {
struct Object;

struct Object
{
	unsigned short u0;
};

unsigned short BGSKeyword_GetIndexForTypedKeyword(unsigned __int64, unsigned int);

void BGSTypedKeywordValue_SetKeyword(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned short r0 = BGSKeyword_GetIndexForTypedKeyword(auiArg1, 2);
	unsigned __int64 v0 = r0;
	apThis->u0 = (unsigned short)v0;
}
}   // namespace f4m_1405d3600

// @f4 0x1405d3630
// TESNPC::SetObjectVoiceType   tesnpc.h:585
namespace f4m_1405d3640 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

void TESNPC_SetObjectVoiceType(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1405d3640

// @f4 0x1405d3640
// BSTBTreePolicy<BGSCharacterMorph::Group const *,BGSCharacterMorph::Group const *,BSTScrapSet<BGSCharacterMorph::Group const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::Node::SetRightEntryNode   bstbtree.h:186
namespace f4m_1405d3650 {
void BSTBTreePolicy_Node_SetRightEntryNode(unsigned __int64* values, unsigned int index, unsigned __int64 value)
{
    values[static_cast<unsigned __int64>(index + 1u) + 6] = value;
}
}   // namespace f4m_1405d3650

// @f4 0x1405d3650
// BSFlattenedBoneRef::SetRotate   bsflattenedbonetree.h:568
namespace f4m_1405d3660 {
// src: PC_PDB_2019 0x1405d3660

class NiPoint4
{
public:
    void Set(float ax, float ay, float az, float aw)
    {
        x = ax;
        y = ay;
        z = az;
        w = aw;
    }

    NiPoint4& operator=(const NiPoint4& arOther)
    {
        Set(arOther.x, arOther.y, arOther.z, arOther.w);
        return *this;
    }

    float x; // +0x00
    float y; // +0x04
    float z; // +0x08
    float w; // +0x0c
};

class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& arOther)
    {
        for (int i = 0; i < 3; i++)
        {
            m_pEntry[i] = arOther.m_pEntry[i];
        }
        return *this;
    }

    NiPoint4 m_pEntry[3]; // +0x00
};

class BSFlattenedBoneTree
{
public:
    void SetBoneRotate(int aiBone, const NiMatrix3& arRotate);

    uint32_t unk00; // +0x00
    uint32_t unk04; // +0x04
    uint32_t unk08; // +0x08
    uint32_t unk0c; // +0x0c
    uint32_t unk10; // +0x10
    uint32_t unk14; // +0x14
    uint32_t unk18; // +0x18
    uint32_t unk1c; // +0x1c
    uint32_t unk20; // +0x20
    uint32_t unk24; // +0x24
    uint32_t unk28; // +0x28
    uint32_t unk2c; // +0x2c
    NiMatrix3 m_kLocalRotate; // +0x30
};

class BSFlattenedBoneRef
{
public:
    void SetRotate(const NiMatrix3& arRotate) const;

private:
    BSFlattenedBoneTree* spBaseObj; // +0x00
    int iBone;                      // +0x08
};

void BSFlattenedBoneRef::SetRotate(const NiMatrix3& arRotate) const
{
    if (!spBaseObj)
    {
        return;
    }

    if (iBone >= 0)
    {
        spBaseObj->SetBoneRotate(iBone, arRotate);
        return;
    }

    spBaseObj->m_kLocalRotate = arRotate;
}
}   // namespace f4m_1405d3660

// @f4 0x1405d36e0
// BSGeometrySegmentData::SetSegToZeroMap   bsgeometrysegmentdata.h:313
namespace f4m_1405d36f0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1405d36f0 {
    uint8_t unknown0[56];
    int value;
};

// Stores the incoming value into the object's field.
void BSGeometrySegmentData_SetSegToZeroMap(Owner_1405d36f0* p, int value) { p->value = value; }
}   // namespace f4m_1405d36f0

// @f4 0x1405d36f0
// BSTArray<BGSHeadPart *,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_1405d3700 {
struct BGSHeadPart;  // BGSHeadPart
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>
struct BGSHeadPartPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BGSHeadPartPtrArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, newSize, sizeof(BGSHeadPart*));
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(BGSHeadPart*));
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1405d3700

// @f4 0x1405d3780
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1405d3790 {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_1405d3790 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize_3(PointerArray_1405d3790* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_1405d3790

// @f4 0x1405d3810
// BSTArray<TESBoundObject *,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1405d3820 {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_1405d3820 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize_2(PointerArray_1405d3820* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_1405d3820

// @f4 0x1405d3a00
// BSTBTreePolicy<BGSCharacterMorph::Group const *,BGSCharacterMorph::Group const *,BSTScrapSet<BGSCharacterMorph::Group const *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_1405d3a10 {
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace f4m_1405d3a10

// @f4 0x1405d3ac0
// BSTEventSource<MenuOpenCloseEvent>::UnregisterSink   bstevent.h:166
namespace f4m_1405d3ad0 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_1405d3ad0

// @f4 0x1405d3d20
// BSTObjectArena<NiAVObject *,BSTObjectArenaScrapAlloc,6>::begin   bstobjectarena.h:555
namespace f4m_1405d3d30 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary30_1405d3d30(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x30) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x30);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_1405d3d30

// @f4 0x1429d5dc0
// `dynamic initializer for 'TESNPC::AlternateHeadPartListMap''   tesnpc.cpp:207
namespace f4m_1429d5dd0 {
extern uint8_t destroy_AlternateHeadPartListMap;
void* atexit_f(void*);

void* init_AlternateHeadPartListMap(void) {
    return atexit_f(&destroy_AlternateHeadPartListMap);
}
}   // namespace f4m_1429d5dd0

// @f4 0x1429d5dd0
// `dynamic initializer for 'TESNPC::CharGenPresetFaceList''   tesnpc.cpp:376
namespace f4m_1429d5de0 {
extern uint8_t destroy_CharGenPresetFaceList;
void* atexit_f(void*);

void* init_CharGenPresetFaceList(void) {
    return atexit_f(&destroy_CharGenPresetFaceList);
}
}   // namespace f4m_1429d5de0

// @f4 0x1429d5de0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d5df0 {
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
}   // namespace f4m_1429d5df0

// @f4 0x1429d5e10
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d5e20 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d5e20

// @f4 0x1429d5e20
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_1429d5e30 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429d5e30()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_1429d5e30

// @f4 0x1429d5e70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d5e80 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429d5e80

// @f4 0x1429d5e80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429d5e90 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d5e90

// @f4 0x1429d5e90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d5ea0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d5ea0

// @f4 0x1429d5ea0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_1429d5eb0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429d5eb0

// @f4 0x1429d5eb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429d5ec0 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429d5ec0

// @f4 0x1429d5ec0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429d5ed0 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429d5ed0

// @f4 0x1429d5ed0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BS   bsresourcestreamer.h:162
namespace f4m_1429d5ee0 {
extern uint8_t destroy_MaxKeyValue_7;
void* atexit_f(void*);

void* init_MaxKeyValue_7(void) {
    return atexit_f(&destroy_MaxKeyValue_7);
}
}   // namespace f4m_1429d5ee0

// @f4 0x1429d5ee0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTraits<BSF   bsresourcestreamer.h:162
namespace f4m_1429d5ef0 {
extern uint8_t destroy_MaxKeyValue_8;
void* atexit_f(void*);

void* init_MaxKeyValue_8(void) {
    return atexit_f(&destroy_MaxKeyValue_8);
}
}   // namespace f4m_1429d5ef0

// @f4 0x1429d5ef0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d5f00 {
extern uint8_t destroy_MaxKeyValue_9;
void* atexit_f(void*);

void* init_MaxKeyValue_9(void) {
    return atexit_f(&destroy_MaxKeyValue_9);
}
}   // namespace f4m_1429d5f00

// @f4 0x1429d5f00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429d5f10 {
extern uint8_t destroy_MaxKeyValue_10;
void* atexit_f(void*);

void* init_MaxKeyValue_10(void) {
    return atexit_f(&destroy_MaxKeyValue_10);
}
}   // namespace f4m_1429d5f10

// @f4 0x1429d5f10
// `dynamic initializer for 'TESNPC::fNPCGeneticVariation''   tesnpc.cpp:380
namespace f4m_1429d5f20 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting TESNPC_fNPCGeneticVariation;
void SettingDestructor_fNPCGeneticVariation();
int atexit_f(void (*apFunc)());

// src: STRING "fNPCGeneticVariation"
void InitGameSetting_fNPCGeneticVariation()
{
    GameSettingCollection::Register(&TESNPC_fNPCGeneticVariation, 0.5f);
    atexit_f(SettingDestructor_fNPCGeneticVariation);
}
}   // namespace f4m_1429d5f20

// @f4 0x1429d5f80
// `anonymous namespace'::`dynamic initializer for 'AltActivateTextMap''   tesnpc.cpp:174
namespace f4m_1429d5f90 {
extern uint8_t destroy_AltActivateTextMap;
void* atexit_f(void*);

void* init_AltActivateTextMap(void) {
    return atexit_f(&destroy_AltActivateTextMap);
}
}   // namespace f4m_1429d5f90

// @f4 0x1429d5f90
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d5fa0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d5fa0

// @f4 0x1429d5fb0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d5fc0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d5fc0

// @f4 0x1429d5fd0
// `dynamic initializer for 'DefaultRace''   tesnpc.cpp:358
namespace f4m_1429d5fe0 {
extern unsigned char DefaultRace_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_DefaultRace();

void init_DefaultRace()
{
    BGSDefaultObject_ctor(DefaultRace_f, "DefaultRace_DO", 0x11, "Default race for newly-created NPCs.");
    atexit_f(destroy_DefaultRace);
}
}   // namespace f4m_1429d5fe0

// @f4 0x1429d6010
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d6020 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d6020

// @f4 0x1429d6020
// `anonymous namespace'::`dynamic initializer for 'FacialBoneMorphIntensityMap''   tesnpc.cpp:172
namespace f4m_1429d6030 {
extern uint8_t destroy_FacialBoneMorphIntensityMap;
void* atexit_f(void*);

void* init_FacialBoneMorphIntensityMap(void) {
    return atexit_f(&destroy_FacialBoneMorphIntensityMap);
}
}   // namespace f4m_1429d6030

// @f4 0x1429d6030
// `anonymous namespace'::`dynamic initializer for 'FemaleKeyword''   tesnpc.cpp:171
namespace f4m_1429d6040 {
extern unsigned char DAT_1459dad08[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_FemaleKeyword();

void init_FemaleKeyword()
{
    BGSDefaultObject_ctor(DAT_1459dad08, "FemaleKeyword_DO", 4, "This keyword gets used by TESNPC's HasKeyword to say the npc should load female anims.");
    atexit_f(destroy_FemaleKeyword);
}
}   // namespace f4m_1429d6040

// @f4 0x1429d6070
// `anonymous namespace'::`dynamic initializer for 'GenderSubTag''   tesnpc.cpp:5440
namespace f4m_1429d6080 {
class BSFixedString;

extern BSFixedString DAT_1459daf10;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_GenderSubTag();
extern int atexit_f(void (*cleanup)());

void init_GenderSubTag()
{
    BSFixedString_ctor(&DAT_1459daf10, "Gender");
    atexit_f(destroy_GenderSubTag);
}
}   // namespace f4m_1429d6080

// @f4 0x1429d60a0
// `dynamic initializer for 'MorphRegionMap''   tesnpc.cpp:6998
namespace f4m_1429d60b0 {
extern uint8_t destroy_MorphRegionMap;
void* atexit_f(void*);

void* init_MorphRegionMap(void) {
    return atexit_f(&destroy_MorphRegionMap);
}
}   // namespace f4m_1429d60b0

// @f4 0x1429d60b0
// `anonymous namespace'::`dynamic initializer for 'NPCregister''   tesnpc.cpp:303
namespace f4m_1429d60c0 {
extern unsigned char DAT_1459dad04[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsNPC_f();

void init_NPCregister()
{
    RegisterComponentAccessFunction_ctor(DAT_1459dad04, 0x2d, GetComponentsNPC_f);
}
}   // namespace f4m_1429d60c0

// @f4 0x1429d60d0
// `dynamic initializer for 'NoWorkbenchRename_DO''   tesnpc.cpp:188
namespace f4m_1429d60e0 {
extern unsigned char NoWorkbenchRename_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_NoWorkbenchRename_DO();

void init_NoWorkbenchRename_DO()
{
    BGSDefaultObject_ctor(NoWorkbenchRename_DO_f, "NoWorkbenchRename_DO", 4, "Keyword to designate a robot that cannot be renamed at a workbench, e.g. Codsworth.");
    atexit_f(destroy_NoWorkbenchRename_DO);
}
}   // namespace f4m_1429d60e0

// @f4 0x1429d6110
// `dynamic initializer for 'PlayerChildKeyword''   tesnpc.cpp:186
namespace f4m_1429d6120 {
extern unsigned char PlayerChildKeyword_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PlayerChildKeyword();

void init_PlayerChildKeyword()
{
    BGSDefaultObject_ctor(PlayerChildKeyword_f, "PlayerChildKeyword_DO", 4, "Actors with this keyword use the player features combined with their opposite spouse NPC.");
    atexit_f(destroy_PlayerChildKeyword);
}
}   // namespace f4m_1429d6120

// @f4 0x1429d6150
// `dynamic initializer for 'PlayerSpouseFemale''   tesnpc.cpp:185
namespace f4m_1429d6160 {
extern unsigned char PlayerSpouseFemale_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PlayerSpouseFemale();

void init_PlayerSpouseFemale()
{
    BGSDefaultObject_ctor(PlayerSpouseFemale_f, "PlayerSpouseFemale_DO", 0x2d, "The player female spouse NPC.");
    atexit_f(destroy_PlayerSpouseFemale);
}
}   // namespace f4m_1429d6160

// @f4 0x1429d6190
// `dynamic initializer for 'PlayerSpouseMale''   tesnpc.cpp:184
namespace f4m_1429d61a0 {
extern unsigned char PlayerSpouseMale_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PlayerSpouseMale();

void init_PlayerSpouseMale()
{
    BGSDefaultObject_ctor(PlayerSpouseMale_f, "PlayerSpouseMale_DO", 0x2d, "The player male spouse NPC.");
    atexit_f(destroy_PlayerSpouseMale);
}
}   // namespace f4m_1429d61a0

// @f4 0x1429d61d0
// `anonymous namespace'::`dynamic initializer for 'PronounIntSubTag''   tesnpc.cpp:5436
namespace f4m_1429d61e0 {
class BSFixedString;

extern BSFixedString DAT_1459daf08;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_PronounIntSubTag();
extern int atexit_f(void (*cleanup)());

void init_PronounIntSubTag()
{
    BSFixedString_ctor(&DAT_1459daf08, "PronounInt");
    atexit_f(destroy_PronounIntSubTag);
}
}   // namespace f4m_1429d61e0

// @f4 0x1429d6200
// `anonymous namespace'::`dynamic initializer for 'PronounObjSubTag''   tesnpc.cpp:5420
namespace f4m_1429d6210 {
class BSFixedString;

extern BSFixedString DAT_1459daee8;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_PronounObjSubTag();
extern int atexit_f(void (*cleanup)());

void init_PronounObjSubTag()
{
    BSFixedString_ctor(&DAT_1459daee8, "PronounObj");
    atexit_f(destroy_PronounObjSubTag);
}
}   // namespace f4m_1429d6210

// @f4 0x1429d6230
// `anonymous namespace'::`dynamic initializer for 'PronounPosObjSubTag''   tesnpc.cpp:5428
namespace f4m_1429d6240 {
class BSFixedString;

extern BSFixedString DAT_1459daef8;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_PronounPosObjSubTag();
extern int atexit_f(void (*cleanup)());

void init_PronounPosObjSubTag()
{
    BSFixedString_ctor(&DAT_1459daef8, "PronounPosObj");
    atexit_f(destroy_PronounPosObjSubTag);
}
}   // namespace f4m_1429d6240

// @f4 0x1429d6260
// `anonymous namespace'::`dynamic initializer for 'PronounPosSubTag''   tesnpc.cpp:5424
namespace f4m_1429d6270 {
class BSFixedString;

extern BSFixedString DAT_1459daef0;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_PronounPosSubTag();
extern int atexit_f(void (*cleanup)());

void init_PronounPosSubTag()
{
    BSFixedString_ctor(&DAT_1459daef0, "PronounPos");
    atexit_f(destroy_PronounPosSubTag);
}
}   // namespace f4m_1429d6270

// @f4 0x1429d6290
// `anonymous namespace'::`dynamic initializer for 'PronounRefSubTag''   tesnpc.cpp:5432
namespace f4m_1429d62a0 {
class BSFixedString;

extern BSFixedString DAT_1459daf00;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_PronounRefSubTag();
extern int atexit_f(void (*cleanup)());

void init_PronounRefSubTag()
{
    BSFixedString_ctor(&DAT_1459daf00, "PronounRef");
    atexit_f(destroy_PronounRefSubTag);
}
}   // namespace f4m_1429d62a0

// @f4 0x1429d62c0
// `anonymous namespace'::`dynamic initializer for 'PronounSubTag''   tesnpc.cpp:5416
namespace f4m_1429d62d0 {
class BSFixedString;

extern BSFixedString DAT_1459daee0;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_PronounSubTag();
extern int atexit_f(void (*cleanup)());

void init_PronounSubTag()
{
    BSFixedString_ctor(&DAT_1459daee0, "Pronoun");
    atexit_f(destroy_PronounSubTag);
}
}   // namespace f4m_1429d62d0

// @f4 0x1429d62f0
// `anonymous namespace'::`dynamic initializer for 'RaceSubTag''   tesnpc.cpp:5444
namespace f4m_1429d6300 {
class BSFixedString;

extern BSFixedString DAT_1459daf18;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_RaceSubTag();
extern int atexit_f(void (*cleanup)());

void init_RaceSubTag()
{
    BSFixedString_ctor(&DAT_1459daf18, "Race");
    atexit_f(destroy_RaceSubTag);
}
}   // namespace f4m_1429d6300

// @f4 0x1429d6320
// `dynamic initializer for 'RemoveBeforeFastTravel_DO''   tesnpc.cpp:187
namespace f4m_1429d6330 {
extern unsigned char RemoveBeforeFastTravel_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RemoveBeforeFastTravel_DO();

void init_RemoveBeforeFastTravel_DO()
{
    BGSDefaultObject_ctor(RemoveBeforeFastTravel_DO_f, "RemoveBeforeFastTravel_DO", 4, "Objects with this keyword will be removed from the player before fast travel");
    atexit_f(destroy_RemoveBeforeFastTravel_DO);
}
}   // namespace f4m_1429d6330

// @f4 0x1429d6360
// `dynamic initializer for 'ScaleCustomCharController_DO''   tesnpc.cpp:189
namespace f4m_1429d6370 {
extern unsigned char ScaleCustomCharController_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_ScaleCustomCharController_DO();

void init_ScaleCustomCharController_DO()
{
    BGSDefaultObject_ctor(ScaleCustomCharController_DO_f, "ScaleCustomCharController_DO", 4, "Actors with this keyword will scale their custom character controller shape.");
    atexit_f(destroy_ScaleCustomCharController_DO);
}
}   // namespace f4m_1429d6370

// @f4 0x1429d63a0
// `anonymous namespace'::`dynamic initializer for 'ShortNameSubTag''   tesnpc.cpp:5445
namespace f4m_1429d63b0 {
class BSFixedString;

extern BSFixedString DAT_1459daf20;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_ShortNameSubTag();
extern int atexit_f(void (*cleanup)());

void init_ShortNameSubTag()
{
    BSFixedString_ctor(&DAT_1459daf20, "ShortName");
    atexit_f(destroy_ShortNameSubTag);
}
}   // namespace f4m_1429d63b0

// @f4 0x1429d63d0
// `anonymous namespace'::`dynamic initializer for 'UniqueActorLock''   tesnpc.cpp:275
namespace f4m_1429d63e0 {
extern uint8_t DAT_1459dae90;
void* BSReadWriteLock_ctor(void*);

void* init_UniqueActorLock(void) {
    return BSReadWriteLock_ctor(&DAT_1459dae90);
}
}   // namespace f4m_1429d63e0

// @f4 0x1429d63e0
// `anonymous namespace'::`dynamic initializer for 'UniqueActorMap''   tesnpc.cpp:274
namespace f4m_1429d63f0 {
extern uint8_t destroy_UniqueActorMap;
void* atexit_f(void*);

void* init_UniqueActorMap(void) {
    return atexit_f(&destroy_UniqueActorMap);
}
}   // namespace f4m_1429d63f0

// @f4 0x1429d64b0
// `anonymous namespace'::`dynamic initializer for 'cneckBoneName''   tesnpc.cpp:6474
namespace f4m_1429d64c0 {
class BSFixedString;

extern BSFixedString DAT_1459daf28;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_cneckBoneName();
extern int atexit_f(void (*cleanup)());

void init_cneckBoneName()
{
    BSFixedString_ctor(&DAT_1459daf28, "Neck");
    atexit_f(destroy_cneckBoneName);
}
}   // namespace f4m_1429d64c0

// @f4 0x1429d65c0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d65d0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d65d0

// @f4 0x1429d66c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d66d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d66d0

// @f4 0x1429d66e0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429d66f0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429d66f0

// @f4 0x1429d6700
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d6710 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d6710

// @f4 0x1429d6720
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d6730 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d6730

// @f4 0x1429d6a40
// `anonymous namespace'::`dynamic initializer for 'sActorFactory''   tesnpc.cpp:271
namespace f4m_1429d6a50 {
class TESNPC;
class IFormFactory;

void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory) throw();
int atexit_f(void (*function)());
void destroy_sActorFactory();

// Creates forms of one type; registers itself for its form type on construction.  src: RTTI
class __declspec(novtable) IFormFactory
{
public:
    IFormFactory(uint8_t formType) { IFormFactory_RegisterFormFactory(formType, this); }

    virtual void* Create();
};

// Names a bound object's type for the editor.
struct FormTypeName
{
    const char* name;
};

extern FormTypeName NPCBridgeInstance;

// The factory for one bound-object form class.  src: RTTI
template <class T, int FormType, int Category, int Flags>
class ConcreteBoundObjectFormFactory : public IFormFactory
{
public:
    ConcreteBoundObjectFormFactory() : IFormFactory(FormType), typeName(&NPCBridgeInstance) {}

    virtual void* Create();

    void* reserved;              // 0x08
    FormTypeName* typeName;      // 0x10
};

extern ConcreteBoundObjectFormFactory<TESNPC, 0x2d, 13, 0> sActorFactory_f;

// Dynamic initializer: builds the NPC form factory and registers its destruction at exit.
void init_sActorFactory()
{
    new (&sActorFactory_f) ConcreteBoundObjectFormFactory<TESNPC, 0x2d, 13, 0>();
    atexit_f(destroy_sActorFactory);
}
}   // namespace f4m_1429d6a50

// @f4 0x1429d6a80
// `anonymous namespace'::`dynamic initializer for 'sGenderFemale''   tesnpc.cpp:5442
namespace f4m_1429d6a90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1437156b0[];
void SettingT_InitCollection();
void destroy_sGenderFemale();
int atexit_f(void (*callback)());

// src: string sGenderFemale; registers the game setting and its exit handler.
int RegisterSGenderFemale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1437156b0);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sGenderFemale);
}
}   // namespace f4m_1429d6a90

// @f4 0x1429d6ae0
// `anonymous namespace'::`dynamic initializer for 'sGenderMale''   tesnpc.cpp:5441
namespace f4m_1429d6af0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_143715698[];
void SettingT_InitCollection();
void destroy_sGenderMale();
int atexit_f(void (*callback)());

// src: string sGenderMale; registers the game setting and its exit handler.
int RegisterSGenderMale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_143715698);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sGenderMale);
}
}   // namespace f4m_1429d6af0

// @f4 0x1429d6b40
// `anonymous namespace'::`dynamic initializer for 'sPronounFemale''   tesnpc.cpp:5418
namespace f4m_1429d6b50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_143715590[];
void SettingT_InitCollection();
void destroy_sPronounFemale();
int atexit_f(void (*callback)());

// src: string sPronounFemale; registers the game setting and its exit handler.
int RegisterSPronounFemale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_143715590);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sPronounFemale);
}
}   // namespace f4m_1429d6b50

// @f4 0x1429d6ba0
// `anonymous namespace'::`dynamic initializer for 'sPronounIntFemale''   tesnpc.cpp:5438
namespace f4m_1429d6bb0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_143715680[];
void SettingT_InitCollection();
void destroy_sPronounIntFemale();
int atexit_f(void (*callback)());

// src: string sPronounIntFemale; registers the game setting and its exit handler.
int RegisterSPronounIntFemale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_143715680);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sPronounIntFemale);
}
}   // namespace f4m_1429d6bb0

// @f4 0x1429d6c00
// `anonymous namespace'::`dynamic initializer for 'sPronounIntMale''   tesnpc.cpp:5437
namespace f4m_1429d6c10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_143715668[];
void SettingT_InitCollection();
void destroy_sPronounIntMale();
int atexit_f(void (*callback)());

// src: string sPronounIntMale; registers the game setting and its exit handler.
int RegisterSPronounIntMale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_143715668);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sPronounIntMale);
}
}   // namespace f4m_1429d6c10

// @f4 0x1429d6c60
// `anonymous namespace'::`dynamic initializer for 'sPronounMale''   tesnpc.cpp:5417
namespace f4m_1429d6c70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_143715578[];
void SettingT_InitCollection();
void destroy_sPronounMale();
int atexit_f(void (*callback)());

// src: string sPronounMale; registers the game setting and its exit handler.
int RegisterSPronounMale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_143715578);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sPronounMale);
}
}   // namespace f4m_1429d6c70

// @f4 0x1429d6cc0
// `anonymous namespace'::`dynamic initializer for 'sPronounObjFemale''   tesnpc.cpp:5422
namespace f4m_1429d6cd0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1437155c0[];
void SettingT_InitCollection();
void destroy_sPronounObjFemale();
int atexit_f(void (*callback)());

// src: string sPronounObjFemale; registers the game setting and its exit handler.
int RegisterSPronounObjFemale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1437155c0);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sPronounObjFemale);
}
}   // namespace f4m_1429d6cd0

// @f4 0x1429d6d20
// `anonymous namespace'::`dynamic initializer for 'sPronounObjMale''   tesnpc.cpp:5421
namespace f4m_1429d6d30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1437155a8[];
void SettingT_InitCollection();
void destroy_sPronounObjMale();
int atexit_f(void (*callback)());

// src: string sPronounObjMale; registers the game setting and its exit handler.
int RegisterSPronounObjMale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1437155a8);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sPronounObjMale);
}
}   // namespace f4m_1429d6d30

// @f4 0x1429d6d80
// `anonymous namespace'::`dynamic initializer for 'sPronounPosFemale''   tesnpc.cpp:5426
namespace f4m_1429d6d90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1437155f0[];
void SettingT_InitCollection();
void destroy_sPronounPosFemale();
int atexit_f(void (*callback)());

// src: string sPronounPosFemale; registers the game setting and its exit handler.
int RegisterSPronounPosFemale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1437155f0);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sPronounPosFemale);
}
}   // namespace f4m_1429d6d90

// @f4 0x1429d6de0
// `anonymous namespace'::`dynamic initializer for 'sPronounPosMale''   tesnpc.cpp:5425
namespace f4m_1429d6df0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1437155d8[];
void SettingT_InitCollection();
void destroy_sPronounPosMale();
int atexit_f(void (*callback)());

// src: string sPronounPosMale; registers the game setting and its exit handler.
int RegisterSPronounPosMale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1437155d8);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sPronounPosMale);
}
}   // namespace f4m_1429d6df0

// @f4 0x1429d6e40
// `anonymous namespace'::`dynamic initializer for 'sPronounPosObjFemale''   tesnpc.cpp:5430
namespace f4m_1429d6e50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_143715620[];
void SettingT_InitCollection();
void destroy_sPronounPosObjFemale();
int atexit_f(void (*callback)());

// src: string sPronounPosObjFemale; registers the game setting and its exit handler.
int RegisterSPronounPosObjFemale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_143715620);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sPronounPosObjFemale);
}
}   // namespace f4m_1429d6e50

// @f4 0x1429d6ea0
// `anonymous namespace'::`dynamic initializer for 'sPronounPosObjMale''   tesnpc.cpp:5429
namespace f4m_1429d6eb0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_143715608[];
void SettingT_InitCollection();
void destroy_sPronounPosObjMale();
int atexit_f(void (*callback)());

// src: string sPronounPosObjMale; registers the game setting and its exit handler.
int RegisterSPronounPosObjMale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_143715608);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sPronounPosObjMale);
}
}   // namespace f4m_1429d6eb0

// @f4 0x1429d6f00
// `anonymous namespace'::`dynamic initializer for 'sPronounRefFemale''   tesnpc.cpp:5434
namespace f4m_1429d6f10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_143715650[];
void SettingT_InitCollection();
void destroy_sPronounRefFemale();
int atexit_f(void (*callback)());

// src: string sPronounRefFemale; registers the game setting and its exit handler.
int RegisterSPronounRefFemale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_143715650);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sPronounRefFemale);
}
}   // namespace f4m_1429d6f10

// @f4 0x1429d6f60
// `anonymous namespace'::`dynamic initializer for 'sPronounRefMale''   tesnpc.cpp:5433
namespace f4m_1429d6f70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_143715638[];
void SettingT_InitCollection();
void destroy_sPronounRefMale();
int atexit_f(void (*callback)());

// src: string sPronounRefMale; registers the game setting and its exit handler.
int RegisterSPronounRefMale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_143715638);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sPronounRefMale);
}
}   // namespace f4m_1429d6f70

// @f4 0x1429d6fc0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d6fd0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459daf44;
extern float DAT_1459daf48;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459daf44 = fBS2HkScaleSC_f;
	DAT_1459daf48 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429d6fd0

// @f4 0x1429d6ff0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d7000 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459daf34;
extern float DAT_1459daf38;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459daf34 = fHk2BSScaleSC;
	DAT_1459daf38 = fHk2BSScaleSC;
}
}   // namespace f4m_1429d7000

// @f4 0x142b6e440
// `dynamic atexit destructor for 'TESNPC::AlternateHeadPartListMap''
namespace f4m_142b6e450 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143715308;
void BSTScatterTableBase_dtor_4(void *object);

void destroy_AlternateHeadPartListMap_2() { BSTScatterTableBase_dtor_4(&DAT_143715308); }
}   // namespace f4m_142b6e450

// @f4 0x142b6e450
// `dynamic atexit destructor for 'TESNPC::CharGenPresetFaceList''
namespace f4m_142b6e460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESNPC_CharGenPresetFaceList;
void BSSimpleList_dtor(void *object);

void destroy_CharGenPresetFaceList_2() { BSSimpleList_dtor(&TESNPC_CharGenPresetFaceList); }
}   // namespace f4m_142b6e460

// @f4 0x142b6e460
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6e470 {
struct RefStub
{
    virtual void v0();
    virtual void Release();
    long count;
};

struct EntryStub
{
    RefStub *ref;
    void *unk8;
};

extern "C" EntryStub DAT_1458cd038[1];

// src: reasoned name - walks the global entry table backwards and releases every reference-counted pointer.
void ReleaseGlobalEntries()
{
    int i = 0x1fffff;
    EntryStub *e = DAT_1458cd038;
    for (; i >= 0; --i) {
        EntryStub *cur = e - 1;
        RefStub *p = cur->ref;
        e = cur;
        if (p != 0) {
            long prev = _InterlockedExchangeAdd(&p->count, -1);
            if (((prev - 1) & 0x3ff) == 0)
                p->Release();
        }
    }
}
}   // namespace f4m_142b6e470

// @f4 0x142b6e4c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6e4d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142b6e4d0

// @f4 0x142b6e4d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b6e4e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142b6e4e0

// @f4 0x142b6e4e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6e4f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_13()
{
}
}   // namespace f4m_142b6e4f0

// @f4 0x142b6e4f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142b6e500 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_14()
{
}
}   // namespace f4m_142b6e500

// @f4 0x142b6e500
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b6e510 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_15()
{
}
}   // namespace f4m_142b6e510

// @f4 0x142b6e510
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b6e520 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_16()
{
}
}   // namespace f4m_142b6e520

// @f4 0x142b6e520
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTra
namespace f4m_142b6e530 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_17()
{
}
}   // namespace f4m_142b6e530

// @f4 0x142b6e530
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSmartPointerIntrusiveRefCount>,BSResource::EntryDBTrai
namespace f4m_142b6e540 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_18()
{
}
}   // namespace f4m_142b6e540

// @f4 0x142b6e540
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6e550 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_19()
{
}
}   // namespace f4m_142b6e550

// @f4 0x142b6e550
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142b6e560 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_20()
{
}
}   // namespace f4m_142b6e560

// @f4 0x142b6e560
// `dynamic atexit destructor for 'TESNPC::fNPCGeneticVariation''
namespace f4m_142b6e570 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fNPCGeneticVariation" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESNPC_fNPCGeneticVariation;

void SettingDestructor_fNPCGeneticVariation()
{
    TESNPC_fNPCGeneticVariation = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESNPC_fNPCGeneticVariation);

    Setting_dtor(&TESNPC_fNPCGeneticVariation);
}
}   // namespace f4m_142b6e570

// @f4 0x142b6e5a0
// `anonymous namespace'::`dynamic atexit destructor for 'AltActivateTextMap''
namespace f4m_142b6e5b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437153a0;
void BSTScatterTableBase_dtor_7(void *object);

void destroy_AltActivateTextMap_2() { BSTScatterTableBase_dtor_7(&DAT_1437153a0); }
}   // namespace f4m_142b6e5b0

// @f4 0x142b6e5b0
// `dynamic atexit destructor for 'DefaultRace''
namespace f4m_142b6e5c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultRace_f;
void BGSDefaultObject_dtor(void *object);

void destroy_DefaultRace() { BGSDefaultObject_dtor(&DefaultRace_f); }
}   // namespace f4m_142b6e5c0

// @f4 0x142b6e5c0
// `anonymous namespace'::`dynamic atexit destructor for 'FacialBoneMorphIntensityMap''
namespace f4m_142b6e5d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143715370;
void BSTScatterTableBase_dtor_3(void *object);

void destroy_FacialBoneMorphIntensityMap_2() { BSTScatterTableBase_dtor_3(&DAT_143715370); }
}   // namespace f4m_142b6e5d0

// @f4 0x142b6e5d0
// `anonymous namespace'::`dynamic atexit destructor for 'FemaleKeyword''
namespace f4m_142b6e5e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459dad08;
void BGSDefaultObject_dtor(void *object);

void destroy_FemaleKeyword() { BGSDefaultObject_dtor(&DAT_1459dad08); }
}   // namespace f4m_142b6e5e0

// @f4 0x142b6e5e0
// `anonymous namespace'::`dynamic atexit destructor for 'GenderSubTag''
namespace f4m_142b6e5f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daf10;
void BSFixedString_dtor(void *object);

void destroy_GenderSubTag() { BSFixedString_dtor(&DAT_1459daf10); }
}   // namespace f4m_142b6e5f0

// @f4 0x142b6e5f0
// `dynamic atexit destructor for 'MorphRegionMap''
namespace f4m_142b6e600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437156d0;
void BSTScatterTableBase_dtor_6(void *object);

void destroy_MorphRegionMap_2() { BSTScatterTableBase_dtor_6(&DAT_1437156d0); }
}   // namespace f4m_142b6e600

// @f4 0x142b6e600
// `dynamic atexit destructor for 'NoWorkbenchRename_DO''
namespace f4m_142b6e610 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NoWorkbenchRename_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_NoWorkbenchRename_DO() { BGSDefaultObject_dtor(&NoWorkbenchRename_DO_f); }
}   // namespace f4m_142b6e610

// @f4 0x142b6e610
// `dynamic atexit destructor for 'PlayerChildKeyword''
namespace f4m_142b6e620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerChildKeyword_f;
void BGSDefaultObject_dtor(void *object);

void destroy_PlayerChildKeyword() { BGSDefaultObject_dtor(&PlayerChildKeyword_f); }
}   // namespace f4m_142b6e620

// @f4 0x142b6e620
// `dynamic atexit destructor for 'PlayerSpouseFemale''
namespace f4m_142b6e630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerSpouseFemale_f;
void BGSDefaultObject_dtor(void *object);

void destroy_PlayerSpouseFemale() { BGSDefaultObject_dtor(&PlayerSpouseFemale_f); }
}   // namespace f4m_142b6e630

// @f4 0x142b6e630
// `dynamic atexit destructor for 'PlayerSpouseMale''
namespace f4m_142b6e640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerSpouseMale_f;
void BGSDefaultObject_dtor(void *object);

void destroy_PlayerSpouseMale() { BGSDefaultObject_dtor(&PlayerSpouseMale_f); }
}   // namespace f4m_142b6e640

// @f4 0x142b6e640
// `anonymous namespace'::`dynamic atexit destructor for 'PronounIntSubTag''
namespace f4m_142b6e650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daf08;
void BSFixedString_dtor(void *object);

void destroy_PronounIntSubTag() { BSFixedString_dtor(&DAT_1459daf08); }
}   // namespace f4m_142b6e650

// @f4 0x142b6e650
// `anonymous namespace'::`dynamic atexit destructor for 'PronounObjSubTag''
namespace f4m_142b6e660 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daee8;
void BSFixedString_dtor(void *object);

void destroy_PronounObjSubTag() { BSFixedString_dtor(&DAT_1459daee8); }
}   // namespace f4m_142b6e660

// @f4 0x142b6e660
// `anonymous namespace'::`dynamic atexit destructor for 'PronounPosObjSubTag''
namespace f4m_142b6e670 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daef8;
void BSFixedString_dtor(void *object);

void destroy_PronounPosObjSubTag() { BSFixedString_dtor(&DAT_1459daef8); }
}   // namespace f4m_142b6e670

// @f4 0x142b6e670
// `anonymous namespace'::`dynamic atexit destructor for 'PronounPosSubTag''
namespace f4m_142b6e680 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daef0;
void BSFixedString_dtor(void *object);

void destroy_PronounPosSubTag() { BSFixedString_dtor(&DAT_1459daef0); }
}   // namespace f4m_142b6e680

// @f4 0x142b6e680
// `anonymous namespace'::`dynamic atexit destructor for 'PronounRefSubTag''
namespace f4m_142b6e690 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daf00;
void BSFixedString_dtor(void *object);

void destroy_PronounRefSubTag() { BSFixedString_dtor(&DAT_1459daf00); }
}   // namespace f4m_142b6e690

// @f4 0x142b6e690
// `anonymous namespace'::`dynamic atexit destructor for 'PronounSubTag''
namespace f4m_142b6e6a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daee0;
void BSFixedString_dtor(void *object);

void destroy_PronounSubTag() { BSFixedString_dtor(&DAT_1459daee0); }
}   // namespace f4m_142b6e6a0

// @f4 0x142b6e6a0
// `anonymous namespace'::`dynamic atexit destructor for 'RaceSubTag''
namespace f4m_142b6e6b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daf18;
void BSFixedString_dtor(void *object);

void destroy_RaceSubTag() { BSFixedString_dtor(&DAT_1459daf18); }
}   // namespace f4m_142b6e6b0

// @f4 0x142b6e6b0
// `dynamic atexit destructor for 'RemoveBeforeFastTravel_DO''
namespace f4m_142b6e6c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RemoveBeforeFastTravel_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_RemoveBeforeFastTravel_DO() { BGSDefaultObject_dtor(&RemoveBeforeFastTravel_DO_f); }
}   // namespace f4m_142b6e6c0

// @f4 0x142b6e6c0
// `dynamic atexit destructor for 'ScaleCustomCharController_DO''
namespace f4m_142b6e6d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ScaleCustomCharController_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_ScaleCustomCharController_DO() { BGSDefaultObject_dtor(&ScaleCustomCharController_DO_f); }
}   // namespace f4m_142b6e6d0

// @f4 0x142b6e6d0
// `anonymous namespace'::`dynamic atexit destructor for 'ShortNameSubTag''
namespace f4m_142b6e6e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daf20;
void BSFixedString_dtor(void *object);

void destroy_ShortNameSubTag() { BSFixedString_dtor(&DAT_1459daf20); }
}   // namespace f4m_142b6e6e0

// @f4 0x142b6e6e0
// `anonymous namespace'::`dynamic atexit destructor for 'UniqueActorMap''
namespace f4m_142b6e6f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437154a8;
void BSTScatterTableBase_dtor_5(void *object);

void destroy_UniqueActorMap_2() { BSTScatterTableBase_dtor_5(&DAT_1437154a8); }
}   // namespace f4m_142b6e6f0

// @f4 0x142b6e770
// `anonymous namespace'::`dynamic atexit destructor for 'cneckBoneName''
namespace f4m_142b6e780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1459daf28;
void BSFixedString_dtor(void *object);

void destroy_cneckBoneName() { BSFixedString_dtor(&DAT_1459daf28); }
}   // namespace f4m_142b6e780

// @f4 0x142b6eab0
// `anonymous namespace'::`dynamic atexit destructor for 'sGenderFemale''
namespace f4m_142b6eac0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sGenderFemale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1437156b0;

void SettingDestructor_sGenderFemale()
{
    DAT_1437156b0 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1437156b0);

    Setting_dtor(&DAT_1437156b0);
}
}   // namespace f4m_142b6eac0

// @f4 0x142b6eaf0
// `anonymous namespace'::`dynamic atexit destructor for 'sGenderMale''
namespace f4m_142b6eb00 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sGenderMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143715698;

void SettingDestructor_sGenderMale()
{
    DAT_143715698 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_143715698);

    Setting_dtor(&DAT_143715698);
}
}   // namespace f4m_142b6eb00

// @f4 0x142b6eb30
// `anonymous namespace'::`dynamic atexit destructor for 'sPronounFemale''
namespace f4m_142b6eb40 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPronounFemale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143715590;

void SettingDestructor_sPronounFemale()
{
    DAT_143715590 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_143715590);

    Setting_dtor(&DAT_143715590);
}
}   // namespace f4m_142b6eb40

// @f4 0x142b6eb70
// `anonymous namespace'::`dynamic atexit destructor for 'sPronounIntFemale''
namespace f4m_142b6eb80 {
struct GameSetting
{
    const void* dispatch;
    uint64_t value;
    const char* name;
};

struct SettingRegistry
{
    virtual void Reset();
    virtual void Insert(GameSetting* setting);
    virtual void Remove(GameSetting* setting);
};

extern GameSetting DAT_143715680;
extern SettingRegistry* SettingT_pCollection;
extern const void* DAT_142c4a918[];

void SettingT_InitCollection();
void Setting_dtor(GameSetting* setting);

void destroy_sPronounIntFemale()
{
    DAT_143715680.dispatch = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_143715680);
    return Setting_dtor(&DAT_143715680);
}
}   // namespace f4m_142b6eb80

// @f4 0x142b6ebb0
// `anonymous namespace'::`dynamic atexit destructor for 'sPronounIntMale''
namespace f4m_142b6ebc0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPronounIntMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143715668;

void SettingDestructor_sPronounIntMale()
{
    DAT_143715668 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_143715668);

    Setting_dtor(&DAT_143715668);
}
}   // namespace f4m_142b6ebc0

// @f4 0x142b6ebf0
// `anonymous namespace'::`dynamic atexit destructor for 'sPronounMale''
namespace f4m_142b6ec00 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPronounMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143715578;

void SettingDestructor_sPronounMale()
{
    DAT_143715578 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_143715578);

    Setting_dtor(&DAT_143715578);
}
}   // namespace f4m_142b6ec00

// @f4 0x142b6ec30
// `anonymous namespace'::`dynamic atexit destructor for 'sPronounObjFemale''
namespace f4m_142b6ec40 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPronounObjFemale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1437155c0;

void SettingDestructor_sPronounObjFemale()
{
    DAT_1437155c0 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1437155c0);

    Setting_dtor(&DAT_1437155c0);
}
}   // namespace f4m_142b6ec40

// @f4 0x142b6ec70
// `anonymous namespace'::`dynamic atexit destructor for 'sPronounObjMale''
namespace f4m_142b6ec80 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPronounObjMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1437155a8;

void SettingDestructor_sPronounObjMale()
{
    DAT_1437155a8 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1437155a8);

    Setting_dtor(&DAT_1437155a8);
}
}   // namespace f4m_142b6ec80

// @f4 0x142b6ecb0
// `anonymous namespace'::`dynamic atexit destructor for 'sPronounPosFemale''
namespace f4m_142b6ecc0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPronounPosFemale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1437155f0;

void SettingDestructor_sPronounPosFemale()
{
    DAT_1437155f0 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1437155f0);

    Setting_dtor(&DAT_1437155f0);
}
}   // namespace f4m_142b6ecc0

// @f4 0x142b6ecf0
// `anonymous namespace'::`dynamic atexit destructor for 'sPronounPosMale''
namespace f4m_142b6ed00 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPronounPosMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1437155d8;

void SettingDestructor_sPronounPosMale()
{
    DAT_1437155d8 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1437155d8);

    Setting_dtor(&DAT_1437155d8);
}
}   // namespace f4m_142b6ed00

// @f4 0x142b6ed30
// `anonymous namespace'::`dynamic atexit destructor for 'sPronounPosObjFemale''
namespace f4m_142b6ed40 {
class GameSettingCollection;

// One game setting (value and name).
class Setting
{
public:
    virtual bool IsPrefSetting();

    void* value;       // 0x08
    const char* name;  // 0x10
};

void Setting_dtor(Setting* setting);
void SettingT_InitCollection();

// The collection a setting registers with.
class SettingCollection
{
public:
    virtual ~SettingCollection();
    virtual void AddSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern SettingCollection* SettingT_pCollection;

// A setting that unregisters itself from its collection when destroyed (SettingT<Collection>).
template <class Collection>
class SettingT : public Setting
{
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

extern SettingT<GameSettingCollection> DAT_143715620;

// At-exit destructor of a game setting.
void destroy_sPronounPosObjFemale()
{
    DAT_143715620.SettingT<GameSettingCollection>::~SettingT();
}
}   // namespace f4m_142b6ed40

// @f4 0x142b6ed70
// `anonymous namespace'::`dynamic atexit destructor for 'sPronounPosObjMale''
namespace f4m_142b6ed80 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPronounPosObjMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143715608;

void SettingDestructor_sPronounPosObjMale()
{
    DAT_143715608 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_143715608);

    Setting_dtor(&DAT_143715608);
}
}   // namespace f4m_142b6ed80

// @f4 0x142b6edb0
// `anonymous namespace'::`dynamic atexit destructor for 'sPronounRefFemale''
namespace f4m_142b6edc0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPronounRefFemale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143715650;

void SettingDestructor_sPronounRefFemale()
{
    DAT_143715650 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_143715650);

    Setting_dtor(&DAT_143715650);
}
}   // namespace f4m_142b6edc0

// @f4 0x142b6edf0
// `anonymous namespace'::`dynamic atexit destructor for 'sPronounRefMale''
namespace f4m_142b6ee00 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPronounRefMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143715638;

void SettingDestructor_sPronounRefMale()
{
    DAT_143715638 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_143715638);

    Setting_dtor(&DAT_143715638);
}
}   // namespace f4m_142b6ee00
