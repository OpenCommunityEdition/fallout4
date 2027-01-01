#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x140323520
// TESObjectUtil::GetObjectLabelByType   tesobject.cpp:125
namespace f4m_140323530 {
enum OBJECT_TYPE
{
    OBJECT_TYPE_NONE = 0
};

struct ObjectTypeInfo
{
    virtual void VFunc00() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc18() = 0;
    virtual const char* GetLabel() const = 0;
};

void* ObjectType_FindByType(int aeType);

namespace TESObjectUtil
{
// src: PC_PDB_2019 0x140323530
const char* GetObjectLabelByType(OBJECT_TYPE aeType)
{
    const char* label = "UNKNOWN";
    const ObjectTypeInfo* info = static_cast<const ObjectTypeInfo*>(ObjectType_FindByType(static_cast<int>(aeType)));
    if (info)
    {
        label = info->GetLabel();
    }
    return label;
}
}
}   // namespace f4m_140323530

// @f4 0x140323640
// TESObject::IsMarker   tesobject.cpp:2135
namespace f4m_140323650 {
class TESForm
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
    virtual bool Unk23();

    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1B;
    uint32_t unk1C;
};

class TESObject : public TESForm
{
public:
    virtual bool IsMarker();
};

class TESModel
{
public:
    // src: PC_PDB_2019 0x1401605e0
    static const char* GetModel(TESForm* form);
    // src: PC_PDB_2019 0x140160560
    static uint32_t GetModelLength(TESForm* form);
};

// src: PC_PDB_2019 0x140323650
bool TESObject::IsMarker()
{
    bool result = (flags >> 23) & 1;
    if (!result)
    {
        switch (formType)
        {
        case 36:
            if (Unk23())
                return true;
            break;
        case 27:
            if (_stricmp(TESModel::GetModel(this), "EditorMarker.NIF") == 0)
                result = true;
            break;
        case 34:
            if (TESModel::GetModelLength(this) == 0)
                result = true;
            break;
        case 9:
        case 18:
        case 19:
        case 49:
            result = true;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140323650

// @f4 0x140323880
// TESObject::GetModelFileName   tesobject.cpp:2249
namespace f4m_140323890 {
struct Arg1;

struct Arg1
{
	char pad00[0x1a];
	unsigned char u1a;
	char pad1b[0x425];
	unsigned int u440;
};

unsigned __int64 Actor_GetNPC(Arg1*);
unsigned __int64 TESNPC_GetModel(unsigned __int64, unsigned char);
unsigned __int64 TESObjectREFR_GetModel(Arg1*);
unsigned __int64 TESBipedModelForm_GetWorldModel(unsigned __int64, Arg1*);
void TESModel_GetModel(unsigned __int64);

void TESObject_GetModelFileName(unsigned __int64 auiArg0, Arg1* apArg1)
{
	if (apArg1)
	{
	if ((apArg1->u1a == 0x41 ? apArg1 : 0))
	{
	if (((unsigned char)(apArg1->u440 >> 5) & 1))
	{
	unsigned __int64 r0 = Actor_GetNPC(apArg1);
	unsigned __int64 r1 = TESNPC_GetModel(r0, 1);
	if (r1)
	{
	return;
	}
	}
	}
	unsigned __int64 r2 = TESObjectREFR_GetModel(apArg1);
	if (r2)
	{
	return;
	}
	}
	unsigned __int64 r3 = TESBipedModelForm_GetWorldModel(auiArg0, apArg1);
	if (r3)
	{
	return;
	}
	TESModel_GetModel(auiArg0);
}
}   // namespace f4m_140323890

// @f4 0x140324270
// TBO_InstanceData::PostAttach3D   tesobject.cpp:2629
namespace f4m_140324280 {
class NiAVObject;
class TESObjectREFR;
class BGSKeyword;

// src: PC_PDB_2019
namespace BGSKeywordFunc {
void InterpretKeyword(NiAVObject* ap3D, const BGSKeyword* apKeyword);
}

// The keyword list component of a form.  src: PC_PDB_2019
class BGSKeywordForm {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual BGSKeyword* GetDefaultKeyword() const;

    void* pUnk08;
    BGSKeyword** pKeywords;
    uint32_t uiNumKeywords;
};

// Instance data of a templated object.  src: PC_PDB_2019
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    virtual BGSKeywordForm* GetKeywordData() const;
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void PostAttach3D(NiAVObject* ap3D, TESObjectREFR* apRef) const;

    uint32_t uiRefCount;
};

// src: PC_PDB_2019 0x140324280
void TBO_InstanceData::PostAttach3D(NiAVObject* ap3D, TESObjectREFR* apRef) const
{
    BGSKeywordForm* pKeywordForm = GetKeywordData();
    if (pKeywordForm) {
        for (uint32_t i = 0; i < pKeywordForm->uiNumKeywords; ++i)
            BGSKeywordFunc::InterpretKeyword(ap3D, pKeywordForm->pKeywords[i]);
        BGSKeyword* pDefault = pKeywordForm->GetDefaultKeyword();
        if (pDefault)
            BGSKeywordFunc::InterpretKeyword(ap3D, pDefault);
    }
}
}   // namespace f4m_140324280

// @f4 0x140324930
// TESBoundObject::CopyBoundData   tesobject.cpp:911
namespace f4m_140324940 {
struct Value
{
    uint16_t elements[6];
};

struct Destination
{
    char prefix[32];
    Value value;
};

struct Source
{
    char prefix[32];
    Value value;
};

void TESBoundObject_CopyBoundData(Destination* destination, const Source* source)
{
    destination->value = source->value;
}
}   // namespace f4m_140324940

// @f4 0x140325620
// TESBoundObject::ReplaceModel   tesobject.cpp:1730
namespace f4m_140325630 {
extern __declspec(thread) volatile int etMemContextS;
bool MagicItem_SyncThreadMemoryContext() { etMemContextS = etMemContextS; return true; }
}   // namespace f4m_140325630

// @f4 0x140326ce0
// TESBoundAnimObject::ReplaceModel   tesobject.cpp:2094
namespace f4m_140326cf0 {
extern __declspec(thread) volatile int etMemContextS;
bool TESBoundAnimObject_SyncThreadMemoryContext() { etMemContextS = etMemContextS; return true; }
}   // namespace f4m_140326cf0

// @f4 0x140326e60
// <lambda_1f6c621a039d96d9b740c636082e8eea>::operator()   tesobject.cpp:2638
namespace f4m_140326e70 {
void BGSKeywordFunc_InterpretKeyword(void* apArg1);

int lambda_1f6c621a_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BGSKeywordFunc_InterpretKeyword(apArg1);
    return 1;
}
}   // namespace f4m_140326e70

// @f4 0x1403271f0
// BGSKeywordForm::ForEachKeyword<<lambda_1f6c621a039d96d9b740c636082e8eea> >   bgskeywordform.h:81
namespace f4m_140327200 {
extern void BGSKeywordFunc_InterpretKeyword(void* collector, void* child);
// src: reasoned name; adds stored children and an optional virtual child to a collector.
void CollectObjectChildren(void* object, void*** collector)
{
    char* state = static_cast<char*>(object);
    for (unsigned int index = 0; index < *reinterpret_cast<unsigned int*>(state + 0x18); ++index) {
        void** children = *reinterpret_cast<void***>(state + 0x10);
        BGSKeywordFunc_InterpretKeyword(**collector, children[index]);
    }
    typedef void* (*GetAdditionalChild)(void*);
    void** vtable = *static_cast<void***>(object);
    void* child = ((GetAdditionalChild)vtable[7])(object);
    if (child)
        BGSKeywordFunc_InterpretKeyword(**collector, child);
}
}   // namespace f4m_140327200

// @f4 0x1429c49d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429c49e0 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429c49e0

// @f4 0x1429c49e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429c49f0 {
extern uint8_t destroy_MaxKeyValue_6;
void* atexit_f(void*);

void* init_MaxKeyValue_6(void) {
    return atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_1429c49f0

// @f4 0x142b64770
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b64780 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142b64780

// @f4 0x142b64780
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b64790 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142b64790
