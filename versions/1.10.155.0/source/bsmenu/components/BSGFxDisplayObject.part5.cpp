#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include <memory>
#include <windows.h>
#include <intrin.h>

// @f4 0x14210cf30
// BSGFxDisplayObject::DisplayObjectInit::DisplayObjectInit   bsgfxdisplayobject.cpp:34
namespace f4m_14210cf40 {
class BSFixedStringCS { public: BSFixedStringCS(); const char* data; };

struct Matrix3x4F
{
	union { float M[3][4]; uint64_t Q[6]; };
	Matrix3x4F() { memset(M[0], 0, 16); memset(M[1], 0, 16); memset(M[2], 0, 16); M[0][0] = 1.0f; M[1][1] = 1.0f; M[2][2] = 1.0f; }
};
struct Matrix4F
{
	union { float M[4][4]; uint64_t Q[8]; };
	Matrix4F() { memset(M[0], 0, 16); memset(M[1], 0, 16); memset(M[2], 0, 16); memset(M[3], 0, 16); M[0][0] = 1.0f; M[1][1] = 1.0f; M[2][2] = 1.0f; M[3][3] = 1.0f; }
};

class BSGFxDisplayObject
{
public:
	struct DisplayObjectInit
	{
		DisplayObjectInit();
		uint8_t unk00[0x60];
		Matrix3x4F matrix3D;    // 60
		Matrix4F projection;    // 90
		uint32_t unkD0;
		uint16_t flags;         // D4
		uint8_t unkD6[0xe0 - 0xd6];
		BSFixedStringCS name;   // E0
		BSFixedStringCS path;   // E8
		int32_t index;          // F0
		uint64_t unkF8;
		uint64_t unk100;
		struct Ptr { Ptr() : p(0) {} void* p; } unk108;
	};
};

// src: PC_PDB_2019 0x14210cf40
BSGFxDisplayObject::DisplayObjectInit::DisplayObjectInit() : flags(0), index(-1), unkF8(0), unk100(0)
{
}
}   // namespace f4m_14210cf40

// @f4 0x14210d030
// BSGFxDisplayObject::DisplayObjectInit::DisplayObjectInit   bsgfxdisplayobject.cpp:43
namespace f4m_14210d040 {
namespace Scaleform
{
namespace Render
{
template <class T>
struct __declspec(align(16)) Matrix3x4
{
    T m[3][4];
};

template <class T>
struct __declspec(align(16)) Matrix4x4
{
    T m[4][4];
};

enum EdgeAAMode
{
    EdgeAA_Default = 0
};
}

struct ArrayDefaultPolicy
{
};

template <class T, int Size, class Policy>
struct ArrayCPP
{
    void* Data;
    unsigned __int64 Count;
    unsigned __int64 Capacity;

    ArrayCPP() : Data(nullptr), Count(0), Capacity(0)
    {
    }
};

namespace GFx
{
struct MemberValue;

class MemberValueSet : public Scaleform::ArrayCPP<MemberValue, 2, Scaleform::ArrayDefaultPolicy>
{
};

class Value
{
public:
    struct DisplayInfo
    {
        double X;
        double Y;
        double Rotation;
        double XScale;
        double YScale;
        double Alpha;
        double Z;
        double XRotation;
        double YRotation;
        double ZScale;
        double FOV;
        Scaleform::Render::Matrix3x4<float> ViewMatrix3D;
        Scaleform::Render::Matrix4x4<float> ProjectionMatrix3D;
        Scaleform::Render::EdgeAAMode EdgeAAMode;
        unsigned short VarsSet;
        bool Visible;

        void SetVarSet(unsigned short aFlags)
        {
            VarsSet |= aFlags;
        }

        DisplayInfo()
        {
            memset(&ViewMatrix3D, 0, sizeof(ViewMatrix3D));
            ViewMatrix3D.m[0][0] = 1.0f;
            ViewMatrix3D.m[1][1] = 1.0f;
            ViewMatrix3D.m[2][2] = 1.0f;
            memset(&ProjectionMatrix3D, 0, sizeof(ProjectionMatrix3D));
            ProjectionMatrix3D.m[0][0] = 1.0f;
            ProjectionMatrix3D.m[1][1] = 1.0f;
            ProjectionMatrix3D.m[2][2] = 1.0f;
            ProjectionMatrix3D.m[3][3] = 1.0f;
            VarsSet = 0;
        }
    };
};
}
}

struct BSStringPool
{
    struct Entry;
};

class BSFixedStringCS
{
public:
    BSFixedStringCS();
    BSFixedStringCS(const char* apString);

private:
    BSStringPool::Entry* pData;
};

class BSGFxDisplayObject
{
public:
    class DisplayObjectInit
    {
    public:
        Scaleform::GFx::Value::DisplayInfo initDisplayInfo;
        BSFixedStringCS symbolName;
        BSFixedStringCS instanceName;
        int depth;
        Scaleform::GFx::MemberValueSet initArgs;

        DisplayObjectInit(const char* apSymbolName);
    };
};

// src: PC_PDB_2019 0x14210d040
BSGFxDisplayObject::DisplayObjectInit::DisplayObjectInit(const char* apSymbolName)
    : symbolName(apSymbolName), depth(-1)
{
    initDisplayInfo.SetVarSet(0x60);
    initDisplayInfo.Alpha = 100.0;
    bool* pVisible = &initDisplayInfo.Visible;
    *pVisible = false;
    initDisplayInfo.SetVarSet(0x05);
    initDisplayInfo.Rotation = 0.0;
    initDisplayInfo.X = 0.0;
    initDisplayInfo.SetVarSet(0x02);
    initDisplayInfo.Y = 0.0;
}
}   // namespace f4m_14210d040

// @f4 0x14210d170
// BSGFxDisplayObject::BSGFxDisplayObject   bsgfxdisplayobject.cpp:59
namespace f4m_14210d180 {
struct Member8
{
	char data[0x38];
};

struct Object
{
	void** pVtable;
	Member8 k8;
	unsigned __int64 u40;
	unsigned __int64 u48;
};
void BSGFxObject_ctor(void* apThis);
extern void* DAT_142eb4ba8[];

Object* BSGFxDisplayObject_ctor(Object* apThis)
{
	BSGFxObject_ctor(&apThis->k8);
	apThis->pVtable = DAT_142eb4ba8;
	apThis->u40 = 0;
	apThis->u48 = 0;
	return apThis;
}
}   // namespace f4m_14210d180

// @f4 0x14210d1b0
// BSGFxDisplayObject::BSGFxDisplayObject   bsgfxdisplayobject.cpp:71
namespace f4m_14210d1c0 {
// BSGFxDisplayObject constructor: installs its vtable and caches the "height" and
// "width" properties of the embedded object.  src: RTTI (??_7BSGFxDisplayObject@@6B@)
// and the property-name strings in the executable.
extern char DAT_142eb4ba8;

extern "C" void BSGFxObject_ctor_2(void* object);
extern "C" float BSGFxObject_GetMemberFloat(void* object, const char* property);

struct BSGFxDisplayObject {
    void* vtable;      // +0x00
    char object[0x38]; // +0x08
    void* unk40;       // +0x40
    float width;       // +0x48
    float height;      // +0x4c

    BSGFxDisplayObject();
};

BSGFxDisplayObject::BSGFxDisplayObject()
{
    BSGFxObject_ctor_2(this->object);
    this->vtable = &DAT_142eb4ba8;
    this->unk40 = nullptr;
    float height = BSGFxObject_GetMemberFloat(this->object, "height");
    float width = BSGFxObject_GetMemberFloat(this->object, "width");
    this->height = height;
    this->width = width;
}
}   // namespace f4m_14210d1c0

// @f4 0x14210d230
// BSGFxDisplayObject::BSGFxDisplayObject   bsgfxdisplayobject.cpp:79
namespace f4m_14210d240 {
extern "C" void BSGFxObject_ctor_3(void* self);
extern "C" float BSGFxObject_GetMemberFloat(void* self, const char* name);
extern "C" void* DAT_142eb4ba8;

struct BSGFxDisplayObject_14210d240 {
    void* vtable;
    uint64_t unk08[7];
    uint64_t unk40;
    float width;
    float height;
};

extern "C" BSGFxDisplayObject_14210d240* BSGFxDisplayObject_ctor_2(BSGFxDisplayObject_14210d240* self)
{
    BSGFxObject_ctor_3(&self->unk08[0]);
    self->vtable = &DAT_142eb4ba8;
    self->unk40 = 0;
    float height = BSGFxObject_GetMemberFloat(&self->unk08[0], "height");
    float width = BSGFxObject_GetMemberFloat(&self->unk08[0], "width");
    self->height = height;
    self->width = width;
    return self;
}
}   // namespace f4m_14210d240

// @f4 0x14210d2b0
// BSGFxDisplayObject::BSGFxDisplayObject   bsgfxdisplayobject.cpp:93
namespace f4m_14210d2c0 {
extern "C" void BSGFxObject_ctor_4(void* self);
extern "C" float BSGFxObject_GetMemberFloat(void* self, const char* name);
extern "C" void* DAT_142eb4ba8;

struct BSGFxDisplayObject_14210d240 {
    void* vtable;
    uint64_t unk08[7];
    uint64_t unk40;
    float width;
    float height;
};

extern "C" BSGFxDisplayObject_14210d240* BSGFxDisplayObject_ctor_3(BSGFxDisplayObject_14210d240* self)
{
    BSGFxObject_ctor_4(&self->unk08[0]);
    self->vtable = &DAT_142eb4ba8;
    self->unk40 = 0;
    float height = BSGFxObject_GetMemberFloat(&self->unk08[0], "height");
    float width = BSGFxObject_GetMemberFloat(&self->unk08[0], "width");
    self->height = height;
    self->width = width;
    return self;
}
}   // namespace f4m_14210d2c0

// @f4 0x14210d330
// BSGFxDisplayObject::BSGFxDisplayObject   bsgfxdisplayobject.cpp:107
namespace f4m_14210d340 {
extern const void* const DAT_142eb4ba8[];
extern const char DAT_142ca052c[];
extern const char DAT_142ca0504[];

struct BSGFxDisplayObject_14210d340
{
    const void* const* vtable;   
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;              
    uint64_t unk30;              
    uint64_t unk38;              
    void* unk40;                 
    float width;                 
    float height;                
};

struct ValueHolder_14210d340
{
    void* unk00;                 
    uint32_t flags;              
    uint32_t unk0c;              
    void* unk10;                 
};

void* BSGFxDisplayObject_CreateChildDisplayObject(void* out, void* source);
void BSGFxObject_ctor_2(void* target, void* value);
void Value_ObjectInterface_ObjectRelease(void* a, void* b, void* c);
float BSGFxObject_GetMemberFloat(void* target, const char* name);

BSGFxDisplayObject_14210d340* BSGFxDisplayObject_ctor_4(BSGFxDisplayObject_14210d340* object, void* source)
{
    ValueHolder_14210d340 holder;
    void* src = source;
    if (src != 0)
        src = (char*)src + 8;

    void* value = BSGFxDisplayObject_CreateChildDisplayObject(&holder, src);
    BSGFxObject_ctor_2(&object->unk08, value);

    uint32_t flags = holder.flags;
    if ((uint8_t)((flags >> 6) & 1))
        Value_ObjectInterface_ObjectRelease(holder.unk00, &holder, holder.unk10);

    object->vtable = DAT_142eb4ba8;
    object->unk40 = source;

    float height = BSGFxObject_GetMemberFloat(&object->unk08, DAT_142ca052c);
    float width = BSGFxObject_GetMemberFloat(&object->unk08, DAT_142ca0504);

    object->height = height;
    object->width = width;
    return object;
}
}   // namespace f4m_14210d340

// @f4 0x14210d4c0
// BSGFxDisplayObject::CreateChildDisplayObject   bsgfxdisplayobject.cpp:155
namespace f4m_14210d4d0 {
// src: PC_PDB_2019 0x14210d4d0 (declaration types; members are read and written at byte offsets)

bool Value_ObjectInterface_AttachMovie(uint8_t*, uint8_t*, uint8_t*, uint8_t*, uint8_t*, int32_t, uint8_t*);
bool Value_ObjectInterface_SetDisplayInfo(uint8_t*, uint8_t*, uint8_t*);
uint8_t* BSFixedStringCS_QString(uint8_t*);

uint8_t* BSGFxDisplayObject_CreateChildDisplayObject(uint8_t* a0, uint8_t* a1, uint8_t* a2)
{
    uint16_t v0;
    uint8_t* r0;
    uint8_t* r1;
    uint16_t t2;
    uint64_t t3;
    uint64_t t4;
    bool r5;
    *(uint64_t*)(a0) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x8) = 0;
    r0 = BSFixedStringCS_QString((a2 + 0xe8));
    r1 = BSFixedStringCS_QString((a2 + 0xe0));
    Value_ObjectInterface_AttachMovie((uint8_t*)*(uint64_t*)(a1), (uint8_t*)*(uint64_t*)(a1 + 0x10), a0, r1, (uint8_t*)r0, (int32_t)*(uint32_t*)(a2 + 0xf0), (uint8_t*)(a2 + 0xf8));
    t2 = *(uint16_t*)(a2 + 0xd4);
    if (((uint16_t)0x0 != (uint16_t)((uint16_t)t2 & (uint16_t)0xfff))) {
        t3 = *(uint64_t*)(a0 + 0x10);
        t4 = *(uint64_t*)(a0);
        r5 = Value_ObjectInterface_SetDisplayInfo((uint8_t*)t4, (uint8_t*)t3, a2);
        v0 = (uint16_t)r5;
    } else {
        v0 = (uint16_t)((uint16_t)t2 & (uint16_t)0xfff);
    }
    return a0;
}
}   // namespace f4m_14210d4d0

// @f4 0x14210d5f0
// BSGFxDisplayObject::GotoAndPlay   bsgfxdisplayobject.cpp:517
namespace f4m_14210d600 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x8];
	unsigned __int64 u18;
};

void Value_ObjectInterface_GotoAndPlay(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

void BSGFxDisplayObject_GotoAndPlay(Object* apThis, unsigned __int64 auiArg1)
{
	Value_ObjectInterface_GotoAndPlay(apThis->u8, apThis->u18, auiArg1, 0);
}
}   // namespace f4m_14210d600

// @f4 0x14210d610
// BSGFxDisplayObject::GotoAndStop   bsgfxdisplayobject.cpp:527
namespace f4m_14210d620 {
void Value_ObjectInterface_GotoAndPlay(void* target, void* context, void* value, bool flag);

// Reasoned: forwards the value to the target at 0x08 with the context at 0x18 (flag set).
struct FUN_14210d620_Owner
{
    void BSGFxDisplayObject_GotoAndStop(void* value);

    uint64_t unk00;
    void*    target;  // 0x08
    uint64_t unk10;
    void*    context; // 0x18
};

void FUN_14210d620_Owner::BSGFxDisplayObject_GotoAndStop(void* value)
{
    Value_ObjectInterface_GotoAndPlay(target, context, value, true);
}
}   // namespace f4m_14210d620

// @f4 0x14210d630
// BSGFxDisplayObject::GotoAndPlayI   bsgfxdisplayobject.cpp:522
namespace f4m_14210d640 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x8];
	unsigned __int64 u18;
};

void Value_ObjectInterface_GotoAndPlay_2(unsigned __int64, unsigned __int64, unsigned int, unsigned int);

void BSGFxDisplayObject_GotoAndPlayI(Object* apThis, unsigned int auiArg1)
{
	Value_ObjectInterface_GotoAndPlay_2(apThis->u8, apThis->u18, (unsigned int)auiArg1, 0);
}
}   // namespace f4m_14210d640

// @f4 0x14210d650
// BSGFxDisplayObject::GotoAndStopI   bsgfxdisplayobject.cpp:532
namespace f4m_14210d660 {
void Value_ObjectInterface_GotoAndPlay_2(void* target, void* context, uint32_t value, bool flag);

// Reasoned: forwards the value to the target at 0x08 with the context at 0x18 (flag set).
struct FUN_14210d660_Owner
{
    void BSGFxDisplayObject_GotoAndStopI(uint32_t value);

    uint64_t unk00;
    void*    target;  // 0x08
    uint64_t unk10;
    void*    context; // 0x18
};

void FUN_14210d660_Owner::BSGFxDisplayObject_GotoAndStopI(uint32_t value)
{
    Value_ObjectInterface_GotoAndPlay_2(target, context, value, true);
}
}   // namespace f4m_14210d660

// @f4 0x14210d670
// BSGFxDisplayObject::SetText   bsgfxdisplayobject.cpp:537
namespace f4m_14210d680 {
extern "C" const char DAT_142c50118[];
extern "C" const char DAT_142d1a378[];

struct TextBuffer {
    void* data;
    uint32_t flags;
    uint32_t unk0C;
    void* owner;
};

struct TextSource {
    void* heap;
    uint32_t flags;
    uint32_t unk0C;
    void* context;
};

class TextSink {
public:
    bool BSGFxDisplayObject_SetText(const char* text);

    uint64_t unk00;
    TextSource source;
};

void* BSGFxObject_CreateManagedString(TextSource* source, TextBuffer* out, const char* text);
bool Value_ObjectInterface_SetMember(void* heap, void* context, const char* tag, void* value, bool flag);
void Value_ObjectInterface_ObjectRelease(void* data, TextBuffer* buffer, void* owner);
bool Value_ObjectInterface_SetText(void* heap, void* context, const char* tag, int flags);

bool TextSink::BSGFxDisplayObject_SetText(const char* text)
{
    if (text && *text) {
        TextSource* src = &source;
        TextBuffer buffer;
        void* converted = BSGFxObject_CreateManagedString(src, &buffer, text);
        bool result = Value_ObjectInterface_SetMember(src->heap, src->context, DAT_142d1a378, converted, (src->flags & 0x8f) == 0xa);
        if ((bool)((buffer.flags >> 6) & 1))
            Value_ObjectInterface_ObjectRelease(buffer.data, &buffer, buffer.owner);
        return result;
    }
    return Value_ObjectInterface_SetText(source.heap, source.context, DAT_142c50118, 0);
}
}   // namespace f4m_14210d680

// @f4 0x14210d720
// BSGFxDisplayObject::SetTextHTML   bsgfxdisplayobject.cpp:547
namespace f4m_14210d730 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object3
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct StackObj30
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

void* Value_ObjectInterface_ObjectRelease(void*, void*, void*);
unsigned char Value_ObjectInterface_SetMember(void*, void*, const char*, void*, unsigned char);
int Value_ObjectInterface_SetText(void*, void*, const char*, unsigned char);
void* BSGFxObject_CreateManagedString(void*, void*, Object*);

int BSGFxDisplayObject_SetTextHTML(Object2* apArg1, Object* apArg2)
{
    {
        StackObj30 tmp;
        if (apArg2 != 0 && apArg2->m0 != 0)
        {
            void* result = BSGFxObject_CreateManagedString(&apArg1->m8, &tmp, apArg2);
            Object3* sub = (Object3*)&apArg1->m8;
            unsigned char result2 = Value_ObjectInterface_SetMember(sub->m0, sub->m10, "htmlText", result, ((sub->m8 & 0x8f) == 0xa));
            if ((((uint8_t)(tmp.m8 >> 6) & 1)) != 0)
            {
                Value_ObjectInterface_ObjectRelease(tmp.m0, &tmp, tmp.m10);
            }
            return result2;
        }
    }
    return Value_ObjectInterface_SetText(apArg1->m8, apArg1->m18, " ", 1);
}
}   // namespace f4m_14210d730

// @f4 0x14210db40
// BSGFxDisplayObject::GetDisplayObject   bsgfxdisplayobject.cpp:601
namespace f4m_14210db50 {
struct Inner_14210db50
{
    uint8_t unk00[0x60];
    void* value; // 0x60
};

struct Object_14210db50
{
    void* BSGFxDisplayObject_GetDisplayObject() const;

    uint8_t unk00[0x18];
    Inner_14210db50* inner; // 0x18
};

// Returns the inner object's value.
void* Object_14210db50::BSGFxDisplayObject_GetDisplayObject() const
{
    return inner->value;
}
}   // namespace f4m_14210db50

// @f4 0x14210db50
// BSGFxDisplayObject::GetAlphaNormalized   bsgfxdisplayobject.cpp:612
namespace f4m_14210db60 {
uint64_t GFx_DisplayObjectBase_GetCxform(uint64_t, uint64_t, uint64_t, uint64_t);

float BSGFxDisplayObject_GetAlphaNormalized(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x60);
    const uint64_t value3 = GFx_DisplayObjectBase_GetCxform(value2, arg2, arg3, arg4);
    const float value4 = *reinterpret_cast<const float*>(value3 + 0xc);
    return value4;
}
}   // namespace f4m_14210db60

// @f4 0x14210db80
// BSGFxDisplayObject::GetBlendedAlpha   bsgfxdisplayobject.cpp:619
namespace f4m_14210db90 {
extern "C" float* GFx_DisplayObjectBase_GetCxform(void* self);
extern "C" float DAT_142c48d60;

struct Node_14210db90 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Node_14210db90* unk38;
};

struct Holder_14210db90 {
    uint64_t unk00[12];
    Node_14210db90* unk60;
};

struct Root_14210db90 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Holder_14210db90* unk18;
};

extern "C" float BSGFxDisplayObject_GetBlendedAlpha(Root_14210db90* self)
{
    float result = DAT_142c48d60;
    Node_14210db90* node = self->unk18->unk60;
    while (node != nullptr) {
        float* value = GFx_DisplayObjectBase_GetCxform(node);
        node = node->unk38;
        result *= value[3];
    }
    return result;
}
}   // namespace f4m_14210db90

// @f4 0x14210dbd0
// BSGFxDisplayObjectScopedUpdate::BSGFxDisplayObjectScopedUpdate   bsgfxdisplayobject.cpp:222
namespace f4m_14210dbe0 {
namespace Scaleform
{
namespace Render
{
template <typename T>
class __declspec(align(16)) Matrix3x4
{
public:
    Matrix3x4() { SetIdentity(); }
    void SetIdentity()
    {
        memset(this, 0, sizeof(*this));
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
    }
    T M[3][4];
};

template <typename T>
class __declspec(align(16)) Matrix4x4
{
public:
    Matrix4x4() { SetIdentity(); }
    void SetIdentity()
    {
        memset(this, 0, sizeof(*this));
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
        M[3][3] = 1;
    }
    T M[4][4];
};

typedef Matrix3x4<float> Matrix3F;
typedef Matrix4x4<float> Matrix4F;
}

namespace GFx
{
class Value
{
public:
    class DisplayInfo
    {
    public:
        DisplayInfo() : VarsSet(0) {}

        double X;
        double Y;
        double Rotation;
        double XScale;
        double YScale;
        double Alpha;
        bool Visible;
        double Z;
        double XRotation;
        double YRotation;
        double ZScale;
        double FOV;
        Render::Matrix3F ViewMatrix3D;          // +0x60
        Render::Matrix4F ProjectionMatrix3D;    // +0x90
        int EdgeAA;                             // +0xd0
        unsigned short VarsSet;                 // +0xd4
    };

    class ObjectInterface
    {
    public:
        bool GetDisplayInfo(void* pData, DisplayInfo* pInfo) const;
    };

    bool GetDisplayInfo(DisplayInfo* pInfo) const { return pObjectInterface->GetDisplayInfo(mValue.pData, pInfo); }

    ObjectInterface* pObjectInterface;
    int Type;
    union
    {
        void* pData;
        double NValue;
    } mValue;
};
}
}

class BSGFxObject : public Scaleform::GFx::Value
{
};

class BSGFxDisplayObject : public BSGFxObject
{
public:
    virtual ~BSGFxDisplayObject();
};

class BSGFxDisplayObjectScopedUpdate
{
public:
    BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject& arDisplayObject);

    BSGFxDisplayObject& RefDisplayObject;
    Scaleform::GFx::Value::DisplayInfo BeginningDisplayInfo;   // +0x10
    Scaleform::GFx::Value::DisplayInfo DisplayInfoUpdate;      // +0xf0
};

// src: PC_PDB_2019 0x14210dbe0
BSGFxDisplayObjectScopedUpdate::BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject& arDisplayObject)
    : RefDisplayObject(arDisplayObject)
{
    RefDisplayObject.GetDisplayInfo(&BeginningDisplayInfo);
}
}   // namespace f4m_14210dbe0

// @f4 0x14210dd60
// BSGFxDisplayObjectScopedUpdate::~BSGFxDisplayObjectScopedUpdate   bsgfxdisplayobject.cpp:506
namespace f4m_14210dd70 {
uint64_t Value_ObjectInterface_SetDisplayInfo(uint64_t, uint64_t, uint64_t);

void BSGFxDisplayObjectScopedUpdate_dtor(uint64_t arg1)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(arg1 + 0x1c4);
    if (static_cast<uint16_t>(0) == (static_cast<uint16_t>(static_cast<uint32_t>(value1)) & static_cast<uint16_t>(0xfff))) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x18);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    Value_ObjectInterface_SetDisplayInfo(value4, value3, (arg1 + 0xf0));
    return;
}
}   // namespace f4m_14210dd70

// @f4 0x14210de20
// BSGFxDisplayObjectScopedUpdate::SetRotation   bsgfxdisplayobject.cpp:280
namespace f4m_14210de30 {
// The 1e-4f tolerance.  src: literal
extern "C" float DAT_142c4caf0;

// The magnitude of a float.  src: reasoned name
inline float Abs(float value)
{
    return value < 0.0f ? -value : value;
}

// The object whose cached value is updated.  src: reasoned name
struct CachedValueObject {
    uint8_t m_pad000[0x20];
    double m_dField20;    // +0x20
    uint8_t m_pad028[0xd8];
    double m_dField100;   // +0x100
    uint8_t m_pad108[0xbc];
    uint16_t m_uFlags1c4; // +0x1c4
};

// Updates the cached value when it changes by more than the tolerance.
// src: reasoned name
void BSGFxDisplayObjectScopedUpdate_SetRotation(CachedValueObject* self, float value)
{
    if (Abs(value - (float)self->m_dField20) > DAT_142c4caf0) {
        self->m_uFlags1c4 |= 4;
        self->m_dField100 = value;
    }
}
}   // namespace f4m_14210de30

// @f4 0x14210dfa0
// BSGFxDisplayObjectScopedUpdate::SetVisible   bsgfxdisplayobject.cpp:356
namespace f4m_14210dfb0 {
struct FUN_14210dfb0_Target
{
    uint8_t unk00[0x1c4];
    uint16_t unk1c4;
    uint8_t unk1c6;
};

extern "C" void BSGFxDisplayObjectScopedUpdate_SetVisible(FUN_14210dfb0_Target* self, uint8_t val)
{
    if (val != self->unk00[0xe6])
    {
        self->unk1c4 |= 0x40;
        self->unk1c6 = val;
    }
}
}   // namespace f4m_14210dfb0

// @f4 0x14210dfc0
// BSGFxDisplayObjectScopedUpdate::SetXRotation   bsgfxdisplayobject.cpp:370
namespace f4m_14210dfd0 {
extern float DAT_142c48f30[];
extern float DAT_142c4caf0;

struct Object
{
    uint8_t unknown000[0x48];
    double value048;
    uint8_t unknown050[0xd8];
    double value128;
    uint8_t unknown130[0x94];
    uint16_t flags1c4;
};

void BSGFxDisplayObjectScopedUpdate_SetXRotation(Object* object, float secondValue)
{
    double firstValue = object->value048;
    float diff = secondValue - (float)firstValue;
    diff = diff < 0 ? -diff : diff;
    if (diff > DAT_142c4caf0)
    {
        object->flags1c4 |= 0x100;
        object->value128 = secondValue;
    }
}
}   // namespace f4m_14210dfd0

// @f4 0x14210e2e0
// BSGFxDisplayObjectScopedUpdate::AlignHorizontal   bsgfxdisplayobject.cpp:457
namespace f4m_14210e2f0 {
template <class T>
class NiRect
{
public:
    T m_left;
    T m_right;
    T m_top;
    T m_bottom;
};

class BSGFxDisplayObjectScopedUpdate;

class BSGFxDisplayObject
{
    friend class BSGFxDisplayObjectScopedUpdate;
protected:
    NiRect<float> GetBounds(const char* apRelativeTo) const;
};

struct DisplayInfo
{
    double X;
    char pad[0xd4 - 8];
    unsigned short VarsSet;
    char pad2[0xe0 - 0xd6];
};

class BSGFxDisplayObjectScopedUpdate
{
public:
    enum HORIZONTAL_ALIGNMENT
    {
        HA_LEFT = 0,
        HA_CENTER = 1,
        HA_RIGHT = 2
    };

    void AlignHorizontal(HORIZONTAL_ALIGNMENT eAlignment, float aX);

    BSGFxDisplayObject* RefDisplayObject;       // 0x00 (reference)
    char pad08[8];
    DisplayInfo BeginningDisplayInfo;           // 0x10
    DisplayInfo DisplayInfoUpdate;              // 0xf0
};

// src: PC_PDB_2019 0x14210e2f0
void BSGFxDisplayObjectScopedUpdate::AlignHorizontal(HORIZONTAL_ALIGNMENT eAlignment, float aX)
{
    NiRect<float> currentBounds = RefDisplayObject->GetBounds("_parent");
    float offset = 0.0f;
    switch (eAlignment)
    {
    case HA_LEFT:
        offset = aX - currentBounds.m_left;
        break;
    case HA_CENTER:
        offset = aX - (currentBounds.m_right + currentBounds.m_left) * 0.5f;
        break;
    case HA_RIGHT:
        offset = aX - currentBounds.m_right;
        break;
    }
    float newX = (float)BeginningDisplayInfo.X + offset;
    float delta = newX - (float)BeginningDisplayInfo.X;
    if ((delta < 0.0f ? -delta : delta) > 0.0001f)
    {
        DisplayInfoUpdate.VarsSet |= 1;
        DisplayInfoUpdate.X = newX;
    }
}
}   // namespace f4m_14210e2f0

// @f4 0x14210e590
// BSGFxDisplayObject::`scalar deleting destructor'
namespace f4m_14210e5a0 {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern const void* const DAT_142eb4ba8[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class BSGFxFunctionBase;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();
};

class BSGFxDisplayObject
{
public:
    void* Destroy(unsigned int flags);
    void RemoveChild(const BSGFxDisplayObject& child);

private:
    const void* const* displayVtable;
    Scaleform::GFx::Value value;
    uint64_t objectState;
    BSTArray<std::unique_ptr<BSGFxFunctionBase>, BSTArrayHeapAllocator> functions;
    BSGFxDisplayObject* pParentDisplayObject;
};

// src: PC_PDB_2019 0x14210e5a0 (BSGFxDisplayObject scalar deleting destructor)
void* BSGFxDisplayObject::Destroy(unsigned int flags)
{
    displayVtable = DAT_142eb4ba8;
    if (pParentDisplayObject)
        pParentDisplayObject->RemoveChild(*this);
    functions.~BSTArray();
    value.Reset();

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace f4m_14210e5a0

// @f4 0x14210e640
// Scaleform::GFx::Value::AttachMovie   gfx_player.h:1301
namespace f4m_14210e650 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	unsigned __int64 u10;
};

void Value_ObjectInterface_AttachMovie(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

void GFx_Value_AttachMovie(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	Value_ObjectInterface_AttachMovie(apThis->u0, apThis->u10, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
}
}   // namespace f4m_14210e650
