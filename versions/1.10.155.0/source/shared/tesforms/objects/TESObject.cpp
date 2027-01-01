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

// @f4 0x1403234c0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_1403234d0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1403234d0

// @f4 0x1403234e0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1403234f0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1403234f0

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

// @f4 0x140323550
// TESObject::TESObject   tesobject.cpp:2117
namespace f4m_140323560 {
extern char DAT_142c79bc8;

struct VtableObject {
    void* vtable;
};

void TESForm_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* TESObject_ctor(VtableObject* object)
{
    TESForm_ctor(object);
    object->vtable = &DAT_142c79bc8;
    return object;
}
}   // namespace f4m_140323560

// @f4 0x140323580
// TESObject::~TESObject   tesobject.cpp:2121
namespace f4m_140323590 {
struct Obj {
    void* m_value;
};

extern "C" char DAT_142c79bc8;
extern "C" void TESForm_dtor(Obj*);
void TESObject_dtor(Obj* self) { self->m_value = &DAT_142c79bc8; TESForm_dtor(self); }
}   // namespace f4m_140323590

// @f4 0x1403235a0
// TESObject::GetModelCount   tesobject.cpp:2204
namespace f4m_1403235b0 {
// Reports that this object has no value to give: zero.
int TESObject_GetModelCount()
{
    return 0;
}
}   // namespace f4m_1403235b0

// @f4 0x1403235b0
// TESObject::Clone3D   tesobject.cpp:2215
namespace f4m_1403235c0 {
// Does nothing (an empty override or callback).
void TESObject_Clone3D()
{
}
}   // namespace f4m_1403235c0

// @f4 0x140323620
// TESObject::ClearRequesterHandle   tesobject.cpp:2239
namespace f4m_140323630 {
struct Owner {
    uint8_t pad0[0xf0];
    void* child;
};

void BSModelDB_HandleListHead_Clear(void* child);

void TESObject_ClearRequesterHandle(void* unused, Owner* owner)
{
    if (owner != nullptr)
    {
        void* child = owner->child;
        if (child != nullptr)
        {
            BSModelDB_HandleListHead_Clear(child);
        }
    }
}
}   // namespace f4m_140323630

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

// @f4 0x140323710
// TESObject::IsOcclusionMarker   tesobject.cpp:2188
namespace f4m_140323720 {
// Tells whether the object is one of the three occlusion marker statics.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESObject;
extern TESObject* pRoomMarker;         // the occlusion marker statics
extern TESObject* pPlaneMarker;
extern TESObject* pPortalMarker;

// src: RTTI (TESObject)
class TESObject
{
public:
    bool TESObject_IsOcclusionMarker() const;

    unsigned char unknown000[0x1A];
    uint8_t formType;                    // src: CommonLibF4 TESForms.h
};

bool TESObject::TESObject_IsOcclusionMarker() const
{
    return formType == 0x24 && (pRoomMarker == this || pPlaneMarker == this || pPortalMarker == this);
}
}   // namespace f4m_140323720

// @f4 0x140323740
// TESObject::ReplaceModel   tesobject.cpp:2488
namespace f4m_140323750 {
// Runs a forwardable request with the memory context set to 100 for the duration.

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave {
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct Request {
    Request() : unk08(0), unk10(0), unk18(0), value(0.0f) {}
    float value;
    void* unk08;
    void* unk10;
    int32_t unk18;
};

void ProcessForwardableRequest(void* target, void* request);

class Forwarder {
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
    virtual void V0a();
    virtual void V0b();
    virtual void V0c();
    virtual void V0d();
    virtual void V0e();
    virtual void V0f();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V1a();
    virtual void V1b();
    virtual void V1c();
    virtual void V1d();
    virtual void V1e();
    virtual void V1f();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V2a();
    virtual void V2b();
    virtual void V2c();
    virtual void V2d();
    virtual void V2e();
    virtual void V2f();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V3a();
    virtual void V3b();
    virtual void V3c();
    virtual void V3d();
    virtual void V3e();
    virtual void V3f();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V4a();
    virtual void V4b();
    virtual void V4c();
    virtual void V4d();
    virtual void V4e();
    virtual void V4f();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void* GetTarget(int flags);
    bool Run();
};

bool TESObject_ReplaceModel(Forwarder* self)
{
    ContextSave save(100);
    void* target = self->GetTarget(0);
    Request req;
    ProcessForwardableRequest(target, &req);
    save.Restore();
    return true;
}
}   // namespace f4m_140323750

// @f4 0x1403237c0
// TESObject::FindGeometryByName   tesobject.cpp:2517
namespace f4m_1403237d0 {
class Node_1403237d0;
const char* BSFixedString_QString(void* fixedString) throw();

class Object_1403237d0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual Node_1403237d0* GetAsNode();      // 0x20
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void* GetNameOwner();             // 0x40

    char pad08[8];
    char name[8];                             // 0x10 (BSFixedString)

};

class Node_1403237d0 : public Object_1403237d0
{
public:
    char pad[0x128 - 0x18];
    Object_1403237d0** children;              // 0x128
    char pad2[2];
    uint16_t childCount;                      // 0x132
    Object_1403237d0* GetAt(uint32_t i) { return children[i]; }
};

Object_1403237d0* TESObject_FindGeometryByName(Object_1403237d0* obj, const char* findName);
Object_1403237d0* TESObject_FindGeometryByName(Object_1403237d0* obj, const char* findName)
{
    if (obj)
    {
        Node_1403237d0* node = obj->GetAsNode();
        if (node)
        {
            uint32_t i = node->childCount;
            while (i)
            {
                --i;
                Object_1403237d0* found = TESObject_FindGeometryByName(node->GetAt(i), findName);
                if (found)
                    return found;
            }
        }
        else if (obj->GetNameOwner())
        {
            const char* s = BSFixedString_QString(obj->name);
            if (s && !_stricmp(findName, s))
                return obj;
        }
    }
    return 0;
}
}   // namespace f4m_1403237d0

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

// @f4 0x140323900
// TESObject::GetScaledModelFileName   tesobject.cpp:2279
namespace f4m_140323910 {
// The object the formatter names; only the two helpers below touch it.
// src: reasoned name
struct NamedSource;

// The reader's current record id.  src: traced callee
extern "C" const char* TESObject_GetModelFileName(void* self, void* arg);
// The numeric value that goes with the name.  src: traced callee
extern "C" float TESObjectREFR_GetScale(void* arg);

// The engine's printf-like formatter (variadic, own name).  src: traced callee
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds the "<name>.<value>" base string for the source and its argument.
// src: reasoned name (the "%s.%.2f" literal; the string is later completed with a path and extension)
int TESObject_GetScaledModelFileName(void* self, void* arg, char* buffer)
{
    const char* name = TESObject_GetModelFileName(self, arg);
    float value = TESObjectREFR_GetScale(arg);
    return FormatTextBuffer(buffer, 0x104, "%s.%.2f", name, value);
}
}   // namespace f4m_140323910

// @f4 0x140323960
// TESObject::GetLODFlatFileName   tesobject.cpp:2290
namespace f4m_140323970 {
class TESObjectREFR;

class TESObject
{
public:
    const char* GetModelFileName(TESObjectREFR* apRef);
    void GetLODFlatFileName(TESObjectREFR* apRef, char* pnewFileName);
};

// src: PC_PDB_2019 0x140323970
void TESObject::GetLODFlatFileName(TESObjectREFR* apRef, char* pnewFileName)
{
    const char* model = GetModelFileName(apRef);
    strcpy_s(pnewFileName, 0x104, "Data\\Meshes\\");
    strcat_s(pnewFileName, 0x104, model);
    size_t len = strlen(pnewFileName);
    strcpy_s(pnewFileName + len - 4, 0x104 - strlen(pnewFileName), "_lod_flat.NIF");
}
}   // namespace f4m_140323970

// @f4 0x1403239f0
// TESObject::GetDirectionalMaterialFilename   tesobject.cpp:2303
namespace f4m_140323a00 {
extern "C" __declspec(dllimport) int __stdcall strcpy_s(char*, size_t, const char*);
extern "C" __declspec(dllimport) int __stdcall strcat_s(char*, size_t, const char*);
extern "C" size_t strlen(const char*);

const char* TESObject_GetModelFileName(void*, void*);

void TESObject_GetDirectionalMaterialFilename(void* a, void* b, char* buf, bool flag)
{
    const char* name = TESObject_GetModelFileName(a, b);
    strcpy_s(buf, 0x104, "Data\\Meshes\\");
    strcat_s(buf, 0x104, name);
    if (!flag)
        strcpy_s(&buf[strlen(buf)], 0x104 - strlen(buf), ".Dm");
    else
        strcpy_s(&buf[strlen(buf)], 0x104 - strlen(buf), ".Ds");
}
}   // namespace f4m_140323a00

// @f4 0x140323ab0
// TESObject::GetScaledDirectionalMaterialFilename   tesobject.cpp:2324
namespace f4m_140323ac0 {
class TESObjectREFR {
public:
    float GetScale() const;
};

class TESObject {
public:
    const char* GetModelFileName(TESObjectREFR* apRef);
    void GetScaledDirectionalMaterialFilename(TESObjectREFR* apRef, char* apScaledDirMaterialFilename, bool abSinglePass);
};

int FormatTextBuffer(char* apBuffer, size_t aSize, const char* apFormat, ...);

extern const char DAT_142c7a5d8[];
extern const char DAT_142c7a5dc[];

// src: PC_PDB_2019 0x140323ac0
void TESObject::GetScaledDirectionalMaterialFilename(TESObjectREFR* apRef, char* apScaledDirMaterialFilename, bool abSinglePass)
{
    char pscaledFilename[260];
    const char* pFilename = GetModelFileName(apRef);
    float fScale = apRef->GetScale();
    FormatTextBuffer(pscaledFilename, sizeof(pscaledFilename), "%s.%.2f", pFilename, fScale);
    strcpy_s(apScaledDirMaterialFilename, 260, "Data\\Meshes\\");
    strcat_s(apScaledDirMaterialFilename, 260, pscaledFilename);
    if (!abSinglePass) {
        strcpy_s(apScaledDirMaterialFilename + strlen(apScaledDirMaterialFilename),
                 260 - strlen(apScaledDirMaterialFilename),
                 DAT_142c7a5d8);
    } else {
        strcpy_s(apScaledDirMaterialFilename + strlen(apScaledDirMaterialFilename),
                 260 - strlen(apScaledDirMaterialFilename),
                 DAT_142c7a5dc);
    }
}
}   // namespace f4m_140323ac0

// @f4 0x140324150
// TBO_InstanceData::~TBO_InstanceData   tesobject.cpp:2601
namespace f4m_140324160 {
// Object whose vtable is installed here (src: RTTI TBO_InstanceData).
struct TBO_InstanceData {
    const void* const* vtable;
};

// vtable of TBO_InstanceData (src: RTTI .?AVTBO_InstanceData@@)
extern const void* const DAT_142c79e88[];

// src: RTTI (constructor of TBO_InstanceData with nothing to do but install its vtable)
void ConstructTBO_InstanceData(TBO_InstanceData* object)
{
    object->vtable = DAT_142c79e88;
}
}   // namespace f4m_140324160

// @f4 0x140324170
// TBO_InstanceData::GetKeywordData   tesobject.cpp:2608
namespace f4m_140324180 {
class TBO_InstanceData;

int TBO_InstanceData_GetKeywordData(const TBO_InstanceData*)
{
    return 0;
}
}   // namespace f4m_140324180

// @f4 0x140324180
// TBO_InstanceData::DeleteKeywordData   tesobject.cpp:2610
namespace f4m_140324190 {
// Does nothing (an empty override or callback).
void TBO_InstanceData_DeleteKeywordData()
{
}
}   // namespace f4m_140324190

// @f4 0x140324190
// TBO_InstanceData::CreateKeywordData   tesobject.cpp:2609
namespace f4m_1403241a0 {
// Does nothing (an empty override or callback).
void TBO_InstanceData_CreateKeywordData()
{
}
}   // namespace f4m_1403241a0

// @f4 0x1403241a0
// TBO_InstanceData::GetBlockBashData   tesobject.cpp:2611
namespace f4m_1403241b0 {
class TBO_InstanceData;

int TBO_InstanceData_GetBlockBashData(const TBO_InstanceData*)
{
    return 0;
}
}   // namespace f4m_1403241b0

// @f4 0x1403241b0
// TBO_InstanceData::DeleteBlockBashData   tesobject.cpp:2613
namespace f4m_1403241c0 {
// Does nothing (an empty override or callback).
void TBO_InstanceData_DeleteBlockBashData()
{
}
}   // namespace f4m_1403241c0

// @f4 0x1403241c0
// TBO_InstanceData::CreateBlockBashData   tesobject.cpp:2612
namespace f4m_1403241d0 {
// Does nothing (an empty override or callback).
void TBO_InstanceData_CreateBlockBashData()
{
}
}   // namespace f4m_1403241d0

// @f4 0x1403241d0
// TBO_InstanceData::GetEnchantmentArray   tesobject.cpp:2614
namespace f4m_1403241e0 {
class TBO_InstanceData;

int TBO_InstanceData_GetEnchantmentArray(const TBO_InstanceData*)
{
    return 0;
}
}   // namespace f4m_1403241e0

// @f4 0x1403241e0
// TBO_InstanceData::DeleteEnchantmentArray   tesobject.cpp:2616
namespace f4m_1403241f0 {
// Does nothing (an empty override or callback).
void TBO_InstanceData_DeleteEnchantmentArray()
{
}
}   // namespace f4m_1403241f0

// @f4 0x1403241f0
// TBO_InstanceData::CreateEnchantmentArray   tesobject.cpp:2615
namespace f4m_140324200 {
// Does nothing (an empty override or callback).
void TBO_InstanceData_CreateEnchantmentArray()
{
}
}   // namespace f4m_140324200

// @f4 0x140324200
// TBO_InstanceData::GetMaterialSwapArray   tesobject.cpp:2617
namespace f4m_140324210 {
class TBO_InstanceData;

int TBO_InstanceData_GetMaterialSwapArray(const TBO_InstanceData*)
{
    return 0;
}
}   // namespace f4m_140324210

// @f4 0x140324210
// TBO_InstanceData::DeleteMaterialSwapArray   tesobject.cpp:2619
namespace f4m_140324220 {
// Does nothing (an empty override or callback).
void TBO_InstanceData_DeleteMaterialSwapArray()
{
}
}   // namespace f4m_140324220

// @f4 0x140324220
// TBO_InstanceData::CreateMaterialSwapArray   tesobject.cpp:2618
namespace f4m_140324230 {
// Does nothing (an empty override or callback).
void TBO_InstanceData_CreateMaterialSwapArray()
{
}
}   // namespace f4m_140324230

// @f4 0x140324230
// TBO_InstanceData::GetWeight   tesobject.cpp:2620
namespace f4m_140324240 {
float TBO_InstanceData_GetWeight()
{
    return -1.0f;
}
}   // namespace f4m_140324240

// @f4 0x140324240
// TBO_InstanceData::GetValue   tesobject.cpp:2621
namespace f4m_140324250 {
// Returns -1 (all bits set).
int TBO_InstanceData_GetValue() { return -1; }
}   // namespace f4m_140324250

// @f4 0x140324250
// TBO_InstanceData::GetHealth   tesobject.cpp:2622
namespace f4m_140324260 {
class TBO_InstanceData;

int TBO_InstanceData_GetHealth(const TBO_InstanceData*)
{
    return 0;
}
}   // namespace f4m_140324260

// @f4 0x140324260
// TBO_InstanceData::GetColorRemappingIndex   tesobject.cpp:2623
namespace f4m_140324270 {
float TBO_InstanceData_GetColorRemappingIndex()
{
    return 3.402823466e+38f;
}
}   // namespace f4m_140324270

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

// @f4 0x1403242f0
// TBO_InstanceData::PostApplyMods   tesobject.cpp:2649
namespace f4m_140324300 {
// Does nothing (an empty override or callback).
void TBO_InstanceData_PostApplyMods()
{
}
}   // namespace f4m_140324300

// @f4 0x1403243f0
// TESBoundObject::~TESBoundObject   tesobject.cpp:790
namespace f4m_140324400 {
struct Member30
{
	char data[0x20];
};

struct Member60
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	Member30 k30;
	void** pVtable50;
	char pad58[0x8];
	Member60 k60;
};
extern void* DAT_142c79f28[];
void BGSSoundTagComponent_dtor(void* apThis);
extern void* DAT_142c4bf38[];
void Template_Items_dtor(void* apThis);
extern void* DAT_142c79bc8[];
void TESForm_dtor(Object* apThis);

void TESBoundObject_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c79f28;
	BGSSoundTagComponent_dtor(&apThis->k60);
	apThis->pVtable50 = DAT_142c4bf38;
	Template_Items_dtor(&apThis->k30);
	apThis->pVtable = DAT_142c79bc8;
	TESForm_dtor(apThis);
}
}   // namespace f4m_140324400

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

// @f4 0x140324950
// TESBoundObject::CalcBoundingBox   tesobject.cpp:929
namespace f4m_140324960 {
struct SceneObject;
struct RotationMatrix;

struct Point3
{
    float x;
    float y;
    float z;
};

struct BoundsProvider;

typedef void (*ReservedOperation)();

struct BoundsProviderOperations
{
    ReservedOperation reservedSlot0;
    ReservedOperation reservedSlot1;
    ReservedOperation reservedSlot2;
    ReservedOperation reservedSlot3;
    ReservedOperation reservedSlot4;
    ReservedOperation reservedSlot5;
    ReservedOperation reservedSlot6;
    ReservedOperation reservedSlot7;
    ReservedOperation reservedSlot8;
    ReservedOperation reservedSlot9;
    ReservedOperation reservedSlot10;
    ReservedOperation reservedSlot11;
    ReservedOperation reservedSlot12;
    ReservedOperation reservedSlot13;
    ReservedOperation reservedSlot14;
    ReservedOperation reservedSlot15;
    ReservedOperation reservedSlot16;
    ReservedOperation reservedSlot17;
    ReservedOperation reservedSlot18;
    ReservedOperation reservedSlot19;
    ReservedOperation reservedSlot20;
    ReservedOperation reservedSlot21;
    ReservedOperation reservedSlot22;
    ReservedOperation reservedSlot23;
    ReservedOperation reservedSlot24;
    ReservedOperation reservedSlot25;
    ReservedOperation reservedSlot26;
    ReservedOperation reservedSlot27;
    ReservedOperation reservedSlot28;
    ReservedOperation reservedSlot29;
    ReservedOperation reservedSlot30;
    ReservedOperation reservedSlot31;
    ReservedOperation reservedSlot32;
    ReservedOperation reservedSlot33;
    ReservedOperation reservedSlot34;
    ReservedOperation reservedSlot35;
    ReservedOperation reservedSlot36;
    ReservedOperation reservedSlot37;
    ReservedOperation reservedSlot38;
    ReservedOperation reservedSlot39;
    ReservedOperation reservedSlot40;
    ReservedOperation reservedSlot41;
    ReservedOperation reservedSlot42;
    ReservedOperation reservedSlot43;
    ReservedOperation reservedSlot44;
    ReservedOperation reservedSlot45;
    ReservedOperation reservedSlot46;
    ReservedOperation reservedSlot47;
    ReservedOperation reservedSlot48;
    ReservedOperation reservedSlot49;
    ReservedOperation reservedSlot50;
    ReservedOperation reservedSlot51;
    ReservedOperation reservedSlot52;
    ReservedOperation reservedSlot53;
    ReservedOperation reservedSlot54;
    ReservedOperation reservedSlot55;
    ReservedOperation reservedSlot56;
    ReservedOperation reservedSlot57;
    ReservedOperation reservedSlot58;
    ReservedOperation reservedSlot59;
    ReservedOperation reservedSlot60;
    ReservedOperation reservedSlot61;
    ReservedOperation reservedSlot62;
    ReservedOperation reservedSlot63;
    ReservedOperation reservedSlot64;
    ReservedOperation reservedSlot65;
    ReservedOperation reservedSlot66;
    ReservedOperation reservedSlot67;
    ReservedOperation reservedSlot68;
    ReservedOperation reservedSlot69;
    ReservedOperation reservedSlot70;
    ReservedOperation reservedSlot71;
    ReservedOperation reservedSlot72;
    ReservedOperation reservedSlot73;
    ReservedOperation reservedSlot74;
    ReservedOperation reservedSlot75;
    ReservedOperation reservedSlot76;
    ReservedOperation reservedSlot77;
    ReservedOperation reservedSlot78;
    ReservedOperation reservedSlot79;
    bool (*IncludeNamedGeometry)(BoundsProvider* provider);
    ReservedOperation reservedSlot81;
    ReservedOperation reservedSlot82;
    ReservedOperation reservedSlot83;
    ReservedOperation reservedSlot84;
    ReservedOperation reservedSlot85;
    ReservedOperation reservedSlot86;
    ReservedOperation reservedSlot87;
    bool (*CanToggleGeometry)(BoundsProvider* provider);
    void (*SetGeometryEnabled)(BoundsProvider* provider, SceneObject* root, bool enabled);
};

struct BoundsProvider
{
    BoundsProviderOperations* operations;
};

void TESBoundObject_CalcBoundingBoxRecursive(SceneObject* root, Point3& minimum, Point3& maximum, bool& foundGeometry,
                 bool& skippedGeometry, const Point3& translation, const RotationMatrix& rotation,
                 float scale, bool includeNamedGeometry);

bool TESBoundObject_CalcBoundingBox(BoundsProvider* provider, SceneObject* root, Point3& minimum, Point3& maximum,
                  const Point3& translation, const RotationMatrix& rotation, const float& scale)
{
    const bool toggleGeometry = provider->operations->CanToggleGeometry(provider);
    if (toggleGeometry)
        provider->operations->SetGeometryEnabled(provider, root, false);

    bool foundGeometry = false;
    bool skippedGeometry = false;
    const bool includeNamedGeometry = provider->operations->IncludeNamedGeometry(provider);
    TESBoundObject_CalcBoundingBoxRecursive(root, minimum, maximum, foundGeometry, skippedGeometry, translation, rotation, scale,
                 includeNamedGeometry);
    if (!foundGeometry && skippedGeometry)
    {
        if (!includeNamedGeometry)
            TESBoundObject_CalcBoundingBoxRecursive(root, minimum, maximum, foundGeometry, skippedGeometry, translation, rotation, scale, true);
        if (!foundGeometry && skippedGeometry)
        {
            minimum.x = -32768.0f;
            minimum.y = -32768.0f;
            minimum.z = -32768.0f;
            maximum.x = 32767.0f;
            maximum.y = 32767.0f;
            maximum.z = 32767.0f;
        }
    }

    if (toggleGeometry)
        provider->operations->SetGeometryEnabled(provider, root, true);

    return foundGeometry || skippedGeometry;
}
}   // namespace f4m_140324960

// @f4 0x1403250e0
// TESBoundObject::GetBoundMin   tesobject.cpp:1089
namespace f4m_1403250f0 {
struct Float3
{
    float x;
    float y;
    float z;
};

struct Source
{
    uint8_t unknown000[0x20];
    int16_t unknown020;
    int16_t unknown022;
    int16_t unknown024;

    Float3 TESBoundObject_GetBoundMin() const;
};

Float3 Source::TESBoundObject_GetBoundMin() const
{
    Float3 result;
    result.x = static_cast<float>(unknown020);
    result.y = static_cast<float>(unknown022);
    result.z = static_cast<float>(unknown024);
    return result;
}
}   // namespace f4m_1403250f0

// @f4 0x140325120
// TESBoundObject::GetBoundMax   tesobject.cpp:1095
namespace f4m_140325130 {
struct Result
{
    float unknown000;
    float unknown004;
    float unknown008;
};

struct Object
{
    uint8_t unknown000[0x26];
    int16_t unknown026;
    int16_t unknown028;
    int16_t unknown02a;

    Result TESBoundObject_GetBoundMax();
};

Result Object::TESBoundObject_GetBoundMax()
{
    Result result;
    result.unknown000 = static_cast<float>(unknown026);
    result.unknown004 = static_cast<float>(unknown028);
    result.unknown008 = static_cast<float>(unknown02a);
    return result;
}
}   // namespace f4m_140325130

// @f4 0x1403251f0
// TESBoundObject::GetAttachedMarkersVisible   tesobject.cpp:2784
namespace f4m_140325200 {
class AlchemyItem;

bool TESBoundObject_GetAttachedMarkersVisible(const AlchemyItem*)
{
    return false;
}
}   // namespace f4m_140325200

// @f4 0x140325200
// TESBoundObject::SetAttachedMarkersVisible   tesobject.cpp:2790
namespace f4m_140325210 {
// Does nothing (an empty override or callback).
void TESBoundObject_SetAttachedMarkersVisible()
{
}
}   // namespace f4m_140325210

// @f4 0x140325210
// TESBoundObject::LoadObjectBound   tesobject.cpp:1130
namespace f4m_140325220 {
uint64_t TESFile_GetTESChunk(uint64_t);
uint64_t TESFile_GetChunkData(uint64_t, uint64_t, uint32_t);

void TESBoundObject_LoadObjectBound(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t callResult241 = TESFile_GetTESChunk(arg2);
        if (!(static_cast<uint32_t>(callResult241) != 0x444e424f)) {
            TESFile_GetChunkData(arg2, arg1 + 0x20, 12);
        }
    }
}
}   // namespace f4m_140325220

// @f4 0x140325260
// TESBoundObject::LoadPreviewTransform   tesobject.cpp:1146
namespace f4m_140325270 {
struct Record_140325270
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48;
    unsigned __int64 member;
};
extern void BGSPreviewTransform_Load(void* member, void* source);

// src: reasoned - forwards a nonnull source to the embedded member's loader.
void LoadMemberIfSourcePresent(Record_140325270* record, void* source)
{
    if (source)
        BGSPreviewTransform_Load(&record->member, source);
}
}   // namespace f4m_140325270

// @f4 0x140325280
// TESBoundObject::GetSoundTagComponent   tesobject.cpp:2797
namespace f4m_140325290 {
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
    uint64_t unk58;
    uint8_t unk60;
};

void* TESBoundObject_GetSoundTagComponent(UnkObject* self) {
    return &self->unk60;
}
}   // namespace f4m_140325290

// @f4 0x140325290
// TESBoundObject::GetSoundForTag   tesobject.cpp:2805
namespace f4m_1403252a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
};

void BGSSoundTagComponent_LookupTag(void*);

void TESBoundObject_GetSoundForTag(Object* apArg1)
{
    BGSSoundTagComponent_LookupTag(&apArg1->m60);
}
}   // namespace f4m_1403252a0

// @f4 0x140325530
// TESBoundObject::Clone3D   tesobject.cpp:1155
namespace f4m_140325540 {
struct AlchemyItem
{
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
    virtual void* Slot78(void* a, void* b, uint32_t c);

    void* TESBoundObject_Clone3D(void* a, void* b);
};

void* AlchemyItem::TESBoundObject_Clone3D(void* a, void* b)
{
    return Slot78(a, b, 0);
}
}   // namespace f4m_140325540

// @f4 0x140325550
// TESBoundObject::Clone3D   tesobject.cpp:1706
namespace f4m_140325560 {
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
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual unsigned __int64 V85();
};

extern __declspec(thread) unsigned int etMemContextS;
void TESBoundObject_CloneLoadedGraphics(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

void TESBoundObject_Clone3D_2(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3)
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x64;
	unsigned __int64 r0 = apThis->V85();
	TESBoundObject_CloneLoadedGraphics(apThis, auiArg1, r0, auiArg2, (unsigned char)((unsigned char)auiArg3));
	etMemContextS = v0;
}
}   // namespace f4m_140325560

// @f4 0x1403255e0
// TESBoundObject::ReplaceModel   tesobject.cpp:1721
namespace f4m_1403255f0 {
// TESBoundObject_ReplaceModel: AlchemyItem, virtual function slot 82 (src: RTTI owner tag).
// Calls TESModel_GetModel on the item and forwards its result to the virtual
// function stored at vtable offset 0x2f8.

struct AlchemyItemVTable {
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
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    void* (*slot2f8)(void* self, void* arg);
};

struct AlchemyItem { AlchemyItemVTable* vtable; };


extern "C" void* TESModel_GetModel(AlchemyItem* self);

void* TESBoundObject_ReplaceModel(AlchemyItem* self) {
    AlchemyItemVTable* vt = self->vtable;
    void* arg = TESModel_GetModel(self);
    return vt->slot2f8(self, arg);
}
}   // namespace f4m_1403255f0

// @f4 0x140325620
// TESBoundObject::ReplaceModel   tesobject.cpp:1730
namespace f4m_140325630 {
extern __declspec(thread) volatile int etMemContextS;
bool MagicItem_SyncThreadMemoryContext() { etMemContextS = etMemContextS; return true; }
}   // namespace f4m_140325630

// @f4 0x140325650
// TESBoundObject::Activate   tesobject.cpp:1794
namespace f4m_140325660 {
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

class TESBoundObject;

class Actor : public TESObjectREFR {
public:
    virtual void Unknown001();
    virtual void Unknown002();
    virtual void Unknown003();
    virtual void Unknown004();
    virtual void Unknown005();
    virtual void Unknown006();
    virtual void Unknown007();
    virtual void Unknown008();
    virtual void Unknown009();
    virtual void Unknown010();
    virtual void Unknown011();
    virtual void Unknown012();
    virtual void Unknown013();
    virtual void Unknown014();
    virtual void Unknown015();
    virtual void Unknown016();
    virtual void Unknown017();
    virtual void Unknown018();
    virtual void Unknown019();
    virtual void Unknown020();
    virtual void Unknown021();
    virtual void Unknown022();
    virtual void Unknown023();
    virtual void Unknown024();
    virtual void Unknown025();
    virtual void Unknown026();
    virtual void Unknown027();
    virtual void Unknown028();
    virtual void Unknown029();
    virtual void Unknown030();
    virtual void Unknown031();
    virtual void Unknown032();
    virtual void Unknown033();
    virtual void Unknown034();
    virtual void Unknown035();
    virtual void Unknown036();
    virtual void Unknown037();
    virtual void Unknown038();
    virtual void Unknown039();
    virtual void Unknown040();
    virtual void Unknown041();
    virtual void Unknown042();
    virtual void Unknown043();
    virtual void Unknown044();
    virtual void Unknown045();
    virtual void Unknown046();
    virtual void Unknown047();
    virtual void Unknown048();
    virtual void Unknown049();
    virtual void Unknown050();
    virtual void Unknown051();
    virtual void Unknown052();
    virtual void Unknown053();
    virtual void Unknown054();
    virtual void Unknown055();
    virtual void Unknown056();
    virtual void Unknown057();
    virtual void Unknown058();
    virtual void Unknown059();
    virtual void Unknown060();
    virtual void Unknown061();
    virtual void Unknown062();
    virtual void Unknown063();
    virtual void Unknown064();
    virtual void Unknown065();
    virtual void Unknown066();
    virtual void Unknown067();
    virtual void Unknown068();
    virtual void Unknown069();
    virtual void Unknown070();
    virtual void Unknown071();
    virtual void Unknown072();
    virtual void Unknown073();
    virtual void Unknown074();
    virtual void Unknown075();
    virtual void Unknown076();
    virtual void Unknown077();
    virtual void Unknown078();
    virtual void Unknown079();
    virtual void Unknown080();
    virtual void Unknown081();
    virtual void Unknown082();
    virtual void Unknown083();
    virtual void Unknown084();
    virtual void Unknown085();
    virtual void Unknown086();
    virtual void Unknown087();
    virtual void Unknown088();
    virtual void Unknown089();
    virtual void Unknown090();
    virtual void Unknown091();
    virtual void Unknown092();
    virtual void Unknown093();
    virtual void Unknown094();
    virtual void Unknown095();
    virtual void Unknown096();
    virtual void Unknown097();
    virtual void Unknown098();
    virtual void Unknown099();
    virtual void Unknown100();
    virtual void Unknown101();
    virtual void Unknown102();
    virtual void Unknown103();
    virtual void Unknown104();
    virtual void Unknown105();
    virtual void Unknown106();
    virtual void Unknown107();
    virtual void Unknown108();
    virtual void Unknown109();
    virtual void Unknown110();
    virtual void Unknown111();
    virtual void Unknown112();
    virtual void Unknown113();
    virtual void Unknown114();
    virtual void Unknown115();
    virtual void Unknown116();
    virtual void Unknown117();
    virtual void Unknown118();
    virtual void Unknown119();
    virtual void Unknown120();
    virtual void Unknown121();
    virtual void Unknown122();
    virtual void Unknown123();
    virtual void Unknown124();
    virtual void Unknown125();
    virtual void Unknown126();
    virtual void Unknown127();
    virtual void Unknown128();
    virtual void Unknown129();
    virtual void Unknown130();
    virtual void Unknown131();
    virtual void Unknown132();
    virtual void Unknown133();
    virtual void Unknown134();
    virtual void Unknown135();
    virtual void Unknown136();
    virtual void Unknown137();
    virtual void Unknown138();
    virtual void Unknown139();
    virtual void Unknown140();
    virtual void Unknown141();
    virtual void Unknown142();
    virtual void Unknown143();
    virtual void Unknown144();
    virtual void Unknown145();
    virtual void Unknown146();
    virtual void Unknown147();
    virtual void Unknown148();
    virtual void Unknown149();
    virtual void Unknown150();
    virtual void Unknown151();
    virtual void Unknown152();
    virtual void Unknown153();
    virtual void Unknown154();
    virtual void Unknown155();
    virtual void Unknown156();
    virtual void Unknown157();
    virtual void Unknown158();
    virtual void Unknown159();
    virtual void Unknown160();
    virtual void Unknown161();
    virtual void Unknown162();
    virtual void Unknown163();
    virtual void Unknown164();
    virtual void Unknown165();
    virtual void Unknown166();
    virtual void Unknown167();
    virtual void Unknown168();
    virtual void Unknown169();
    virtual void Unknown170();
    virtual void Unknown171();
    virtual void Unknown172();
    virtual void Unknown173();
    virtual void Unknown174();
    virtual void Unknown175();
    virtual void Unknown176();
    virtual void Unknown177();
    virtual void Unknown178();
    virtual void Unknown179();
    virtual void Unknown180();
    virtual void Unknown181();
    virtual void Unknown182();
    virtual void Unknown183();
    virtual void Unknown184();
    virtual void Unknown185();
    virtual void Unknown186();
    virtual void Unknown187();
    virtual void Unknown188();
    virtual void Unknown189();
    virtual void Unknown190();
    virtual void Unknown191();
    virtual void Unknown192();
    virtual void Unknown193();
    virtual void Unknown194();
    virtual void Unknown195();
    virtual void Unknown196();
    virtual void Unknown197();
    virtual void Unknown198();
    virtual void Unknown199();
    virtual void Unknown200();
    virtual void Unknown201();
    virtual void Unknown202();
    virtual void Unknown203();
    virtual void Unknown204();
    virtual void Unknown205();
    virtual void Unknown206();
    virtual void Unknown207();
    virtual void Unknown208();
    virtual void Unknown209();
    virtual void Unknown210();
    virtual void Unknown211();
    virtual void Unknown212();
    virtual void Unknown213();
    virtual void Unknown214();
    virtual void Unknown215();
    virtual void Unknown216();
    virtual void Unknown217();
    virtual void Unknown218();
    virtual void Unknown219();
    virtual void Unknown220();
    virtual void Unknown221();
    virtual void Unknown222();
    virtual void Unknown223();
    virtual void Unknown224();
    virtual void Unknown225();
    virtual void Unknown226();
    virtual void Unknown227();
    virtual void Unknown228();
    virtual void Unknown229();
    virtual void Unknown230();
    virtual void Unknown231();
    virtual void Unknown232();
    virtual void Unknown233();
    virtual void Unknown234();
    virtual void Unknown235();
    virtual void EquipItem(TESBoundObject* item, uint32_t count, bool silent);
};

class AlchemyItem {
public:
    bool TESBoundObject_Activate(TESBoundObject* item, TESObjectREFR* target, void* unused, uint32_t count);
};

// Applies the item to the target when it is an actor, through the actor's equip slot; false otherwise.
bool AlchemyItem::TESBoundObject_Activate(TESBoundObject* item, TESObjectREFR* target, void* unused, uint32_t count)
{
    Actor* actor = dynamic_cast<Actor*>(target);
    if (actor && item) {
        actor->EquipItem(item, count, true);
        return true;
    }
    return false;
}
}   // namespace f4m_140325660

// @f4 0x1403256c0
// TESBoundObject::GetActivateText   tesobject.cpp:1811
namespace f4m_1403256d0 {
class TESBoundObject;

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSTArray<BSTEventSink<Event>*> Sinks;               // +00 guess
    BSTArray<BSTEventSink<Event>*> PendingRegisters;    // +18 guess
    BSTArray<BSTEventSink<Event>*> PendingUnregisters;  // +30 guess
    BSSpinLock Lock;                                    // +48 guess
    bool bNotifying;                                    // +50 guess
};

class BSHandleRefObject : public NiRefObject
{
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    bool IsCrimeToActivate();
    const char* GetDisplayFullName();

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;  // +100
};

class TESObject : public TESForm
{
};

class ExtraDataList
{
public:
    short GetCount() const;
};

class DynamicMemoryManagementPol;
template <class T, int N, class Policy>
class BSStringT
{
public:
    int SPrintF(const char* format, ...);
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

enum ENUM_FORM_ID : int;
class TESContainer
{
public:
    static bool ContainerCanHoldType(ENUM_FORM_ID type);
};

class TESBoundObject : public TESObject
{
public:
    virtual bool GetActivateText(TESObjectREFR* apItemActivated, BSString& arstrResultString);
};

extern SettingT<GameSettingCollection> sTake;
extern SettingT<GameSettingCollection> sSteal;

// src: PC_PDB_2019 0x1403256d0
bool TESBoundObject::GetActivateText(TESObjectREFR* apItemActivated, BSString& arstrResultString)
{
    bool canTake = TESContainer::ContainerCanHoldType(static_cast<ENUM_FORM_ID>(cFormType));
    if (canTake && apItemActivated)
    {
        int count = apItemActivated->spExtraList.pPtr->GetCount();
        bool crime = apItemActivated->IsCrimeToActivate();
        if (count > 1)
            arstrResultString.SPrintF("%s\n%s (%i)", apItemActivated->GetDisplayFullName(),
                                      crime ? sSteal.uValue.str : sTake.uValue.str, count);
        else
            arstrResultString.SPrintF("%s\n%s", apItemActivated->GetDisplayFullName(),
                                      crime ? sSteal.uValue.str : sTake.uValue.str);
    }
    return canTake;
}
}   // namespace f4m_1403256d0

// @f4 0x1403257a0
// TESBoundObject::CalculateDoFavor   tesobject.cpp:1840
namespace f4m_1403257b0 {
struct Source
{
    uint8_t unknown000[0x300];
    void* unknown300;
};

extern float DAT_142c49180;
extern void* pPlayer;

void AIProcess_ProcessGreet(void* object, void* source, uint32_t count, uint32_t flags, void* data, void* context, uint8_t first, uint8_t second, uint8_t third, uint8_t fourth);

uint32_t TESBoundObject_CalculateDoFavor(void* object, Source* source, uint8_t enabled, uint32_t mode, float value)
{
    if (enabled != 0)
    {
        if (value > DAT_142c49180)
        {
            AIProcess_ProcessGreet(source->unknown300, source, 4, 0x16, pPlayer, nullptr, 0, 0, 1, 0);
            return 3;
        }
    }
    return 0;
}
}   // namespace f4m_1403257b0

// @f4 0x140325820
// TESBoundObject::GetLODObjectExists   tesobject.cpp:1897
namespace f4m_140325830 {
class TESForm;
struct Mesh;

const char* TESModel_GetModel(TESForm* form);
Mesh* TESModelDB_ExistsIn(const char* path);

Mesh* TESBoundObject_GetLODObjectExists(TESForm* form)
{
    const char* modelPath = TESModel_GetModel(form);
    char path[260];
    strcpy_s(path, sizeof(path), "Data\\Meshes\\");
    strcat_s(path, sizeof(path), modelPath);

    const size_t pathLength = strlen(path);
    strcpy_s(path + pathLength - 4, sizeof(path) - pathLength, "_lod.NIF");
    return TESModelDB_ExistsIn(path);
}
}   // namespace f4m_140325830

// @f4 0x140326c60
// TESBoundAnimObject::TESBoundAnimObject   tesobject.cpp:2078
namespace f4m_140326c70 {
extern char DAT_142c7a268;

struct VtableObject {
    void* vtable;
};

void TESBoundObject_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* TESBoundAnimObject_ctor(VtableObject* object)
{
    TESBoundObject_ctor(object);
    object->vtable = &DAT_142c7a268;
    return object;
}
}   // namespace f4m_140326c70

// @f4 0x140326c90
// TESBoundAnimObject::~TESBoundAnimObject   tesobject.cpp:2085
namespace f4m_140326ca0 {
struct Member30
{
	char data[0x20];
};

struct Member60
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	Member30 k30;
	void** pVtable50;
	char pad58[0x8];
	Member60 k60;
};
extern void* DAT_142c79f28[];
void BGSSoundTagComponent_dtor(void* apThis);
extern void* DAT_142c4bf38[];
void Template_Items_dtor(void* apThis);
extern void* DAT_142c79bc8[];
void TESForm_dtor(Object* apThis);

void TESBoundAnimObject_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142c79f28;
	BGSSoundTagComponent_dtor(&apThis->k60);
	apThis->pVtable50 = DAT_142c4bf38;
	Template_Items_dtor(&apThis->k30);
	apThis->pVtable = DAT_142c79bc8;
	TESForm_dtor(apThis);
}
}   // namespace f4m_140326ca0

// @f4 0x140326ce0
// TESBoundAnimObject::ReplaceModel   tesobject.cpp:2094
namespace f4m_140326cf0 {
extern __declspec(thread) volatile int etMemContextS;
bool TESBoundAnimObject_SyncThreadMemoryContext() { etMemContextS = etMemContextS; return true; }
}   // namespace f4m_140326cf0

// @f4 0x140326d10
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140326d20 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140326d20

// @f4 0x140326d20
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140326d30 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140326d30

// @f4 0x140326d70
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140326d80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140326d80

// @f4 0x140326e00
// <lambda_dd34fcf3392c7b77ddbccb211659d240>::operator()   aiprocess.h:1380
namespace f4m_140326e10 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_dd34fcf3_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140326e10

// @f4 0x140326e30
// <lambda_430ec14a1bc1e6fc183c7dba6394990c>::operator()   aiprocess.h:1395
namespace f4m_140326e40 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_430ec14a_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140326e40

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

// @f4 0x140326e90
// <lambda_1a958e87cf33b1bef298b3d7b46255a1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140326ea0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_1a958e87_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140326ea0

// @f4 0x140326f10
// <lambda_4a1659e0da6655805ff1e6dca4f03afa>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140326f20 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4a1659e0_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140326f20

// @f4 0x140326fa0
// <lambda_35999505508e1b038c2cf1160dd12524>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140326fb0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_35999505_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140326fb0

// @f4 0x140326fc0
// <lambda_35999505508e1b038c2cf1160dd12524>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140326fd0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_35999505(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140326fd0

// @f4 0x140327010
// <lambda_5f0ec73d195b884155796d123f5eae0c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140327020 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5f0ec73d_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140327020

// @f4 0x140327060
// <lambda_5f0ec73d195b884155796d123f5eae0c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140327070 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5f0ec73d(ManagedObject* const& object)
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
}   // namespace f4m_140327070

// @f4 0x140327140
// <lambda_5f82410dbdefb4d62b95c91a7539099d>::operator()   aiprocess.h:1441
namespace f4m_140327150 {
class TESForm;
class FormEntryArray;

struct FormEntry140327150 {
    TESForm* form;
};

struct FormTypeCollector140327150 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry140327150* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140327150(FormTypeCollector140327150* collector, const FormEntry140327150& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140327150

// @f4 0x140327180
// <lambda_422b75b6c4b4a5c9d9dc0e9fa8a2f717>::operator()   aiprocess.h:1453
namespace f4m_140327190 {
void BSTArray_Add_2(void* apArg1);

int lambda_422b75b6_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140327190

// @f4 0x1403271c0
// <lambda_75457fb2746476d32d9d7d7033691e7a>::operator()   aiprocess.h:1441
namespace f4m_1403271d0 {
struct Form_1403271d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1403271d0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_1403271d0** form);

struct Functor_1403271d0
{
    const uint8_t* formType;
    Collector_1403271d0** collector;

    uint32_t operator()(Form_1403271d0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_75457fb2_op_call(Functor_1403271d0* self, Form_1403271d0** form)
{
    return (*self)(form);
}
}   // namespace f4m_1403271d0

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

// @f4 0x140327260
// BSTArray<BGSMod::Template::Item *,BSTArrayHeapAllocator>::BSTArray<BGSMod::Template::Item *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140327270 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140327270

// @f4 0x140327290
// BGSMod::Template::Items::Items   bgsmod_template.h:337
namespace f4m_1403272a0 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace BGSMod {
namespace Template {
// The items of a mod template.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class Items {
public:
    Items();
    virtual ~Items();

    BSTArray items;
};

// src: modding community (Buffout 4 PDB)
Items::Items()
{
}
}
}
}   // namespace f4m_1403272a0

// @f4 0x140327390
// TBO_InstanceData::`scalar deleting destructor'
namespace f4m_1403273a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c79e88;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TBO_InstanceData_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c79e88;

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
}   // namespace f4m_1403273a0

// @f4 0x1403273e0
// TESBoundAnimObject::`scalar deleting destructor'
namespace f4m_1403273f0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member30
{
	char data[0x20];
};

struct Member60
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	Member30 k30;
	void** pVtable50;
	char pad58[0x8];
	Member60 k60;
};
extern void* DAT_142c79f28[];
void BGSSoundTagComponent_dtor(void* apThis);
extern void* DAT_142c4bf38[];
void Template_Items_dtor(void* apThis);
extern void* DAT_142c79bc8[];
void TESForm_dtor(Object* apThis);

Object* TESBoundAnimObject_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142c79f28;
	BGSSoundTagComponent_dtor(&apThis->k60);
	apThis->pVtable50 = DAT_142c4bf38;
	Template_Items_dtor(&apThis->k30);
	apThis->pVtable = DAT_142c79bc8;
	TESForm_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1403273f0

// @f4 0x140327470
// TESBoundObject::`scalar deleting destructor'
namespace f4m_140327480 {
// Vtables installed while this TESBoundObject subobject is initialized (src: RTTI).
extern "C" char DAT_142c79f28[];   // TESBoundObject vftable
extern "C" char DAT_142c4bf38[];   // BaseFormComponent vftable
extern "C" char DAT_142c79bc8[];   // TESObject vftable

extern "C" void BGSSoundTagComponent_dtor(void* component);
extern "C" void Template_Items_dtor(void* component);
extern "C" void TESForm_dtor(void* object);
extern "C" void MemoryManager_UpdateInitState(void* registry, void* flag);
extern "C" void MemoryManager_Deallocate(void* registry, void* object, void* unused);

extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980[];

// TESBoundObject layout used here: the vptr at 0, a component at 0x30 with its
// own vptr at 0x50, and a further subobject at 0x60 (src: RTTI, vtable slots).
struct TESBoundObject {
    void* vtable;                    // 0x00
    char reserved0[0x30 - 0x08];     // 0x08
    char component[0x50 - 0x30];     // 0x30
    void* componentVtable;           // 0x50
    char reserved1[0x60 - 0x58];     // 0x58
    char subobject[0x40];            // 0x60
};

// TESBoundObject virtual function slot 0 (src: RTTI).
TESBoundObject* TESBoundObject_scalar_deleting_destructor(TESBoundObject* self, int flags)
{
    self->vtable = DAT_142c79f28;
    BGSSoundTagComponent_dtor(&self->subobject);
    self->componentVtable = DAT_142c4bf38;
    Template_Items_dtor(&self->component);
    self->vtable = DAT_142c79bc8;
    TESForm_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, self, nullptr);
    }
    return self;
}
}   // namespace f4m_140327480

// @f4 0x140327500
// TESObject::`scalar deleting destructor'
namespace f4m_140327510 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void TESForm_dtor(void* object);

// src: RTTI (TESObject, vtable slot 0 is its scalar deleting destructor)
class TESObject
{
public:
	virtual ~TESObject() { TESForm_dtor(this); }

	void* TESObject_scalar_deleting_destructor(unsigned int flags);
};

void* TESObject::TESObject_scalar_deleting_destructor(unsigned int flags)
{
	this->TESObject::~TESObject();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140327510

// @f4 0x140327650
// TESBoundObject::GetPropertyBridge   tesobject.h:222
namespace f4m_140327660 {
// The form's vtable: the handler is at slot 7.  src: reasoned name
struct FormVtbl {
    void* m_pad00[7];
    void (*handle)(void* self);   // +0x38
};

// A form looked up by its type byte.  src: reasoned name
struct Form {
    FormVtbl* m_pVtable;   // +0x00
};

// The object whose type byte is looked up.  src: reasoned name
struct FormHolder {
    uint8_t m_pad00[0x1a];
    uint8_t m_ucType1a;   // +0x1a
};

// Looks the form up by type.  src: traced callee
extern "C" Form* IFormFactory_GetFormFactory(uint8_t ucType);

// Runs the form's handler.  src: reasoned name
void TESBoundObject_GetPropertyBridge(FormHolder* self)
{
    Form* pForm = IFormFactory_GetFormFactory(self->m_ucType1a);
    if (pForm != NULL)
        pForm->m_pVtable->handle(pForm);
}
}   // namespace f4m_140327660

// @f4 0x1429c4950
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429c4960 {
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
}   // namespace f4m_1429c4960

// @f4 0x1429c4980
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429c4990 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429c4990

// @f4 0x1429c4990
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429c49a0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429c49a0

// @f4 0x1429c49a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429c49b0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429c49b0

// @f4 0x1429c49b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429c49c0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429c49c0

// @f4 0x1429c49c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429c49d0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429c49d0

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

// @f4 0x1429c49f0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429c4a00 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429c4a00

// @f4 0x1429c4a10
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429c4a20 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429c4a20

// @f4 0x1429c4a30
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c4a40 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c4a40

// @f4 0x1429c4a40
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429c4a50 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429c4a50

// @f4 0x1429c4a60
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429c4a70 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429c4a70

// @f4 0x1429c4a80
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429c4a90 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429c4a90

// @f4 0x1429c4aa0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429c4ab0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429c4ab0

// @f4 0x1429c4ac0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429c4ad0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429c4ad0

// @f4 0x1429c4ae0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429c4af0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e3844;
extern "C" float DAT_1458e3848;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e3844 = v;
    DAT_1458e3848 = v;
}
}   // namespace f4m_1429c4af0

// @f4 0x1429c4b10
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429c4b20 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e3834;
extern "C" float DAT_1458e3838;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e3834 = v;
    DAT_1458e3838 = v;
}
}   // namespace f4m_1429c4b20

// @f4 0x142b646d0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b646e0 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b646e0() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b646e0

// @f4 0x142b64730
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b64740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b64740

// @f4 0x142b64740
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b64750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b64750

// @f4 0x142b64750
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b64760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b64760

// @f4 0x142b64760
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b64770 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b64770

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
