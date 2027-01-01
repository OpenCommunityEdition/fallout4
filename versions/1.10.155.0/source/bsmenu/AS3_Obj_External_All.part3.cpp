#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <type_traits>

// @f4 0x142401740
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>,Scaleform::GFx::ASString const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scalef
namespace f4m_142401750 {
struct RefCounted {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

struct SharedCounter {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint32_t count;
};

struct VtableObject {
    uint8_t leadingBytes[0xa8];
    uint8_t flag_a8;
};

struct TargetObject {
    VtableObject* vtableObject;
    uint64_t field_08;
    RefCounted* refObject;
    SharedCounter* counter;
};

void GFx_ASStringNode_ReleaseNode(SharedCounter* counter);
void AS3_Value_AssignUnsafe(uint64_t arg1, RefCounted* refObject);
void AS3_RefCountBaseGC_ReleaseInternal(RefCounted* refObject);

void AS3_UnboxArgV1_dtor(TargetObject* target) {
    SharedCounter* counter = target->counter;
    counter->count -= 1;
    if (counter->count == 0) {
        GFx_ASStringNode_ReleaseNode(counter);
    }

    VtableObject* vtableObject = target->vtableObject;
    if (vtableObject->flag_a8 == 0) {
        uint64_t arg1 = target->field_08;
        RefCounted* refObject = target->refObject;
        if (refObject) {
            refObject->refCountAndFlags = (refObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(arg1, refObject);
        if (refObject) {
            if (!(reinterpret_cast<uintptr_t>(refObject) & 1)) {
                uint32_t count = refObject->refCountAndFlags;
                if (count & 0x3fffff) {
                    refObject->refCountAndFlags = count - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(refObject);
                }
            }
        }
    }

    RefCounted* refObject = target->refObject;
    if (refObject) {
        if (reinterpret_cast<uintptr_t>(refObject) & 1) {
            target->refObject = reinterpret_cast<RefCounted*>(reinterpret_cast<uintptr_t>(refObject) - 1);
        } else {
            uint32_t count = refObject->refCountAndFlags;
            if (count & 0x3fffff) {
                refObject->refCountAndFlags = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(refObject);
            }
        }
    }
}
}   // namespace f4m_142401750

// @f4 0x1424017f0
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &>::~UnboxArgV2
namespace f4m_142401800 {
struct FUN_142401800_Shared
{
    uint8_t  unk00[0x18];
    int32_t  refCount; // 0x18
};

void GFx_ASStringNode_ReleaseNode(FUN_142401800_Shared* shared);
struct FUN_142401800_Object;
void AS3_UnboxArgV1_dtor(FUN_142401800_Object* object);

// Reasoned: releases the shared data (0x20), then the rest.
struct FUN_142401800_Object
{
    void AS3_UnboxArgV2_dtor();

    uint8_t               unk00[0x20];
    FUN_142401800_Shared* shared; // 0x20
};

void FUN_142401800_Object::AS3_UnboxArgV2_dtor()
{
    FUN_142401800_Shared* s = shared;
    if (--s->refCount == 0)
        GFx_ASStringNode_ReleaseNode(s);
    AS3_UnboxArgV1_dtor(this);
}
}   // namespace f4m_142401800

// @f4 0x142401d90
// Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface::availableGet   as3_obj_external_externalinterface.cpp:42
namespace f4m_142401da0 {
namespace Scaleform { namespace GFx {

class ExternalInterface;

class MovieImpl
{
public:
    ExternalInterface* GetExternalInterface() const { return externalInterface; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230;
    ExternalInterface* externalInterface;   // +0x238
};

namespace AS3 {

class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_external {

class ExternalInterface
{
public:
    void availableGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "available" (property getter of the ActionScript class ExternalInterface)
void ExternalInterface::availableGet(bool& result)
{
    result = traits->GetVM().GetMovieRoot().GetMovieImpl()->GetExternalInterface() != NULL;
}

} }   // namespace Classes::fl_external

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142401da0

// @f4 0x142402010
// Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface::marshallExceptionsGet   as3_obj_external_externalinterface.cpp:62
namespace f4m_142402020 {
struct Arg1;
struct Object;
struct Local8;
struct Type3_28;
struct Type4_80;
struct Type5_2d0;
struct Type6_10;
struct Result0;
struct Type8_0;

struct Arg1
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x28];
	Type3_28* p28;
};

struct Local8
{
	unsigned __int64 u0;
};

struct Type3_28
{
	char pad00[0x80];
	Type4_80* p80;
};

struct Type4_80
{
	char pad00[0x2d0];
	Type5_2d0* p2d0;
};

struct Type5_2d0
{
	char pad00[0x10];
	Type6_10* p10;
};

struct Member10_Type6_10
{
	char data[0x8];
};

struct Type6_10
{
	char pad00[0x10];
	Member10_Type6_10 k10;
};

struct Result0
{
	Type8_0* p0;
};

struct Member18_Type8_0
{
	char data[0x8];
};

struct Type8_0
{
	char pad00[0x18];
	Member18_Type8_0 k18;
};

extern char DAT_142f10038[];
Result0* GFx_StateBag_GetLogState(void*, void*);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void GFx_LogBase_LogWarning(void*, void*);

void fl_external_ExternalInterface_marshallExceptionsGet(Object* apThis, Arg1* apArg1)
{
	Local8 kLocal8;
	apArg1->u0 = 0;
	Result0* r0 = GFx_StateBag_GetLogState(&apThis->p28->p80->p2d0->p10->k10, &kLocal8);
	unsigned __int64 v0 = kLocal8.u0;
	Type8_0* v1 = r0->p0;
	if (v0)
	{
	Scaleform_RefCountImpl_Release(v0);
	}
	if (v1)
	{
	GFx_LogBase_LogWarning(&v1->k18, DAT_142f10038);
	}
}
}   // namespace f4m_142402020

// @f4 0x142402070
// Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface::marshallExceptionsSet   as3_obj_external_externalinterface.cpp:78
namespace f4m_142402080 {
struct Object;
struct Local8;
struct Type2_28;
struct Type3_80;
struct Type4_2d0;
struct Type5_10;
struct Result0;
struct Type7_0;

struct Object
{
	char pad00[0x28];
	Type2_28* p28;
};

struct Local8
{
	unsigned __int64 u0;
};

struct Type2_28
{
	char pad00[0x80];
	Type3_80* p80;
};

struct Type3_80
{
	char pad00[0x2d0];
	Type4_2d0* p2d0;
};

struct Type4_2d0
{
	char pad00[0x10];
	Type5_10* p10;
};

struct Member10_Type5_10
{
	char data[0x8];
};

struct Type5_10
{
	char pad00[0x10];
	Member10_Type5_10 k10;
};

struct Result0
{
	Type7_0* p0;
};

struct Member18_Type7_0
{
	char data[0x8];
};

struct Type7_0
{
	char pad00[0x18];
	Member18_Type7_0 k18;
};

extern char DAT_142f10038[];
Result0* GFx_StateBag_GetLogState(void*, void*);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void GFx_LogBase_LogWarning(void*, void*);

void fl_external_ExternalInterface_marshallExceptionsSet(Object* apThis)
{
	Local8 kLocal8;
	Result0* r0 = GFx_StateBag_GetLogState(&apThis->p28->p80->p2d0->p10->k10, &kLocal8);
	unsigned __int64 v0 = kLocal8.u0;
	Type7_0* v1 = r0->p0;
	if (v0)
	{
	Scaleform_RefCountImpl_Release(v0);
	}
	if (v1)
	{
	GFx_LogBase_LogWarning(&v1->k18, DAT_142f10038);
	}
}
}   // namespace f4m_142402080

// @f4 0x1424020d0
// Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface::objectIDGet   as3_obj_external_externalinterface.cpp:94
namespace f4m_1424020e0 {
void Scaleform_RefCountImpl_Release(void* object);   // Scaleform::RefCountVImpl::Release

namespace Scaleform {

template <class T> class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) Scaleform_RefCountImpl_Release(pObject); }
    T* GetPtr() const { return pObject; }
    T* pObject;
};

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    char pad00[0x18];
    int RefCount;       // 0x18
};

class ASConstString { };
class ASString : public ASConstString
{
public:
    ASString& operator=(const ASString& src)
    {
        src.pNode->AddRef();
        pNode->Release();
        pNode = src.pNode;
        return *this;
    }
    ASStringNode* pNode;
};

class LogState;
template <class T> class LogBase
{
public:
    void LogWarning(const char* fmt, ...) const;
};
struct LogStateHeader { void* vptr; char pad08[0x10]; };
class LogState : public LogStateHeader, public LogBase<LogState>
{
};

class StateBag
{
public:
    Ptr<LogState> GetLogState() const;
};

struct LogOwner { char pad00[0x10]; StateBag bag; };
struct LogHolder { char pad00[0x10]; LogOwner* pOwner; };
struct StrHolder { char pad00[0x10]; ASStringNode* pEmpty; };
struct Root
{
    char pad00[0x10];
    StrHolder* pStrings;        // 0x10
    char pad18[0x2d0 - 0x18];
    LogHolder* pLog;            // 0x2d0
};
struct VMBase { char pad00[0x80]; Root* pRoot; };

namespace AS3 {
class Class { public: virtual void v0(); char pad08[0x20]; VMBase* pVM; };

namespace Classes { namespace fl_external {

class ExternalInterface : public Class
{
public:
    void objectIDGet(ASString& result);
};

}}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_external {

// src: PC_PDB_2019 0x1424020e0
void ExternalInterface::objectIDGet(ASString& result)
{
    ASStringNode* empty = pVM->pRoot->pStrings->pEmpty;
    empty->AddRef();
    result.pNode->Release();
    result.pNode = empty;
    LogState* pLog = pVM->pRoot->pLog->pOwner->bag.GetLogState().GetPtr();
    if (pLog)
        pLog->LogWarning("ExternalInterface::objectID is not supported.");
}

}}}}}
}   // namespace f4m_1424020e0

// @f4 0x142b36620
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b36630 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b36630()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b36630
