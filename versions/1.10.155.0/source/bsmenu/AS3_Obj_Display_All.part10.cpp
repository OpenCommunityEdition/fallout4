#include "f4_common.h"
#include <new>
#include <cstdint>
#include <stdint.h>
#include <algorithm>
#include <string.h>

// @f4 0x142237e50
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,6,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_142237e60 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool AS3_Value_Convert2Boolean(void* buffer);
extern int32_t DAT_146580548;
extern void (*AS3_ThunkFunc1_Method_30)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_24(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_30(target + DAT_146580548, context, flag);
}
}   // namespace f4m_142237e60

// @f4 0x142239b70
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,11,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_142239b80 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool AS3_Value_Convert2Boolean(void* buffer);
extern int32_t DAT_146580598;
extern void (*AS3_ThunkFunc1_Method_38)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_29(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_38(target + DAT_146580598, context, flag);
}
}   // namespace f4m_142239b80

// @f4 0x142239f40
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,12,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_142239f50 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo;
class VM;

class Value {
public:
    unsigned long Flags;
    void* Bonus;
    void* VObj;
};

namespace Instances {
namespace fl_display {

class BaseA {
public:
    virtual ~BaseA();
};

class BaseB {
public:
    virtual ~BaseB();
};

class MovieClip : public BaseA, public BaseB {
public:
};

}  // namespace fl_display
}  // namespace Instances

typedef void (Instances::fl_display::MovieClip::*MovieClipMethod)(Value&, unsigned int, const Value*);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

extern Scaleform::GFx::AS3::MovieClipMethod AS3_ThunkFunc2_Method_17;

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <typename T, int N, typename R, typename A1, typename A2>
struct ThunkFunc2 {
    static void Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x142239f50
template <>
void ThunkFunc2<Instances::fl_display::MovieClip, 12, Value, unsigned int, const Value*>::Func(
    const ThunkInfo&,
    VM&,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    (static_cast<Instances::fl_display::MovieClip*>(obj.VObj)->*AS3_ThunkFunc2_Method_17)(result, argc, argv);
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142239f50

// @f4 0x14223b2f0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,15,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_14223b300 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_1465805d8;
extern void (*AS3_ThunkFunc0_Method_12)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_10(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_12(DAT_1465805d8 + object->unknown010, value, object, value);
}
}   // namespace f4m_14223b300

// @f4 0x14223b580
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,16,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_14223b590 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			struct ThunkInfo;
			class VM;
			namespace Instances { namespace fl_display { class MovieClip; } }

			class Value
			{
			public:
				uint32_t Flags;  // 00
				void* Bonus;     // 08
				void* pObject;   // 10
				void* unk18;     // 18
			};

			template <class T, size_t N, class R>
			struct ThunkFunc0
			{
				static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
			};
		}
	}
}

using namespace Scaleform::GFx::AS3;

extern int32_t DAT_1465805e8;
extern void (*AS3_ThunkFunc0_Method_13)(void* self, Value& result);

// src: PC_PDB_2019 0x14223b590
template <>
void ThunkFunc0<Instances::fl_display::MovieClip, 16, const Value>::Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned, const Value*)
{
	AS3_ThunkFunc0_Method_13(static_cast<char*>(obj.pObject) + DAT_1465805e8, result);
}
}   // namespace f4m_14223b590

// @f4 0x14223b8d0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,17,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_14223b8e0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_1465805f8;
extern void (*AS3_ThunkFunc0_Method_14)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_11(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_14(DAT_1465805f8 + object->unknown010, value, object, value);
}
}   // namespace f4m_14223b8e0

// @f4 0x14223bd00
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,18,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_14223bd10 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580608;
extern void (*AS3_ThunkFunc0_Method_15)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_12(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_15(DAT_146580608 + object->unknown010, value, object, value);
}
}   // namespace f4m_14223bd10

// @f4 0x14223c440
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,19,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_14223c450 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580618;
extern void (*AS3_ThunkFunc0_Method_16)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_13(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_16(DAT_146580618 + object->unknown010, value, object, value);
}
}   // namespace f4m_14223c450

// @f4 0x14223c680
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,20,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_14223c690 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580628;
extern void (*AS3_ThunkFunc0_Method_17)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_14(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_17(DAT_146580628 + object->unknown010, value, object, value);
}
}   // namespace f4m_14223c690

// @f4 0x14223cb50
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::AVM1Movie>   as3_value.h:712
namespace f4m_14223cb60 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cb60

// @f4 0x14223cb70
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::Bitmap>   as3_value.h:712
namespace f4m_14223cb80 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_2(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cb80

// @f4 0x14223cbb0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::BitmapData>   as3_value.h:712
namespace f4m_14223cbc0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_4(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cbc0

// @f4 0x14223cbd0
// Scaleform::Ptr<Scaleform::RefCountNTSImpl>::operator=<Scaleform::GFx::DisplayObject>   sf_refcount.h:438
namespace f4m_14223cbe0 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_op_assign(Holder* destination, Holder* source)
{
    RefCounted* replacement = source->object;
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = destination->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    destination->object = source->object;
    return destination;
}
}   // namespace f4m_14223cbe0

// @f4 0x14223cc10
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>   as3_value.h:712
namespace f4m_14223cc20 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_5(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cc20

// @f4 0x14223cc30
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer>   as3_value.h:712
namespace f4m_14223cc40 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_6(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cc40

// @f4 0x14223cc50
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::FrameLabel>   as3_value.h:712
namespace f4m_14223cc60 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_7(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cc60

// @f4 0x14223cc70
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::Graphics>   as3_value.h:712
namespace f4m_14223cc80 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_8(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cc80

// @f4 0x14223cc90
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath>   as3_value.h:712
namespace f4m_14223cca0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_9(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cca0

// @f4 0x14223ccb0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>   as3_value.h:712
namespace f4m_14223ccc0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_10(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223ccc0

// @f4 0x14223ccd0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::Loader>   as3_value.h:712
namespace f4m_14223cce0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_11(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cce0

// @f4 0x14223ccf0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo>   as3_value.h:712
namespace f4m_14223cd00 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_12(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cd00

// @f4 0x14223cd10
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::MorphShape>   as3_value.h:712
namespace f4m_14223cd20 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_13(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cd20

// @f4 0x14223cd30
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::MovieClip>   as3_value.h:712
namespace f4m_14223cd40 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_14(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cd40

// @f4 0x14223cd50
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::Scene>   as3_value.h:712
namespace f4m_14223cd60 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_15(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cd60

// @f4 0x14223cd70
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::Shape>   as3_value.h:712
namespace f4m_14223cd80 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_16(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cd80

// @f4 0x14223cd90
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton>   as3_value.h:712
namespace f4m_14223cda0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_17(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cda0

// @f4 0x14223cdb0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::Sprite>   as3_value.h:712
namespace f4m_14223cdc0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_18(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cdc0

// @f4 0x14223cdd0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::Stage>   as3_value.h:712
namespace f4m_14223cde0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_19(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cde0

// @f4 0x14223dc50
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Scene> >   as3_marshalling.h:1201
namespace f4m_14223dc60 {
extern void AS3_Value_AssignUnsafe(uint64_t, uint64_t);
extern void AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

void GFx_AS3_ConvertUnsafe_13(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  AS3_Value_AssignUnsafe((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  AS3_RefCountBaseGC_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223dc60

// @f4 0x14223f120
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,13,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_14223f130 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_display { 
class MovieClip
{
};
}}

// src: PC_PDB_2019 0x14223f130
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::MovieClip, 13, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14223f130

// @f4 0x14223f1e0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,14,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_14223f1f0 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_display { 
class MovieClip
{
};
}}

// src: PC_PDB_2019 0x14223f1f0
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::MovieClip, 14, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14223f1f0

// @f4 0x14223f7f0
// Scaleform::Alg::LowerBoundSliced<Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr *,Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr,bool (__cdecl*)(S   sf_alg.h:515
namespace f4m_14223f800 {
// src: reasoned 0x14223f800
struct Descr_x { char pad[40]; };
struct DescrArray_x { Descr_x* data; };
typedef bool (*Less_x)(const Descr_x&, const void*);
unsigned __int64 Scaleform_Alg_LowerBoundSliced(DescrArray_x* arr, unsigned __int64 start, unsigned __int64 end, const void* val, Less_x less) {
    __int64 len = end - start;
    while (len > 0) {
        __int64 half = len >> 1;
        unsigned __int64 mid = start + half;
        if (less(arr->data[mid], val)) {
            start = mid + 1;
            len = len - half - 1;
        } else {
            len = half;
        }
    }
    return start;
}
}   // namespace f4m_14223f800

// @f4 0x14223f890
// Scaleform::Alg::LowerBoundSliced<Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr const *,Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr,bool (__cde   sf_alg.h:515
namespace f4m_14223f8a0 {
// src: PC_PDB_2019 0x14223f8a0 (Scaleform::Alg::LowerBoundSliced<const Descr*, Descr, bool (*)(const Descr&, const Descr&)>,
// Scaleform/GFx/AS3/Obj/Display/AS3_Obj_Display_All.cpp): binary search for the first frame script not less than val.

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    namespace GFx
    {
        namespace AS3
        {
            // src: PC_PDB_2019 (Scaleform::GFx::AS3::Value, 32 bytes)
            class Value
            {
            public:
                unsigned int Flags;     // 00
                unsigned int Bonus;     // 04
                void* VS1;              // 08
                void* VS2;              // 10
                void* VS3;              // 18
            };

            namespace Instances
            {
                namespace fl_display
                {
                    class MovieClip
                    {
                    public:
                        class FrameScript
                        {
                        public:
                            // src: PC_PDB_2019 (MovieClip::FrameScript::Descr)
                            struct Descr
                            {
                                Value Method;          // 00
                                unsigned int Frame;    // 20
                            };
                        };
                    };
                }
            }
        }
    }

    namespace Alg
    {
        // src: Scaleform SDK (Alg::LowerBoundSliced)
        template <class Array, class Value, class Less>
        UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
        {
            SPInt first = (SPInt)start;
            SPInt len = (SPInt)(end - start);
            SPInt half;
            SPInt middle;
            while (len > 0) {
                half = len >> 1;
                middle = first + half;
                if (less(arr[middle], val)) {
                    first = middle + 1;
                    len = len - half - 1;
                } else {
                    len = half;
                }
            }
            return (UPInt)first;
        }
    }
}

typedef Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr FrameScriptDescr;

template Scaleform::UPInt Scaleform::Alg::LowerBoundSliced<const FrameScriptDescr*, FrameScriptDescr,
    bool (*)(const FrameScriptDescr&, const FrameScriptDescr&)>(const FrameScriptDescr* const& arr, Scaleform::UPInt start,
    Scaleform::UPInt end, const FrameScriptDescr& val, bool (*less)(const FrameScriptDescr&, const FrameScriptDescr&));
}   // namespace f4m_14223f8a0

// @f4 0x14223f930
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::AVM1Movie>   as3_value.h:675
namespace f4m_14223f940 {
// src: PC_PDB_2019 0x14223f940
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::BitmapData>

namespace Scaleform {

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx { namespace AS3 {

class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances { namespace fl_display {

class BitmapData : public Object
{
};

} } // namespace Instances::fl_display

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_display::BitmapData>(
    Pickable<GFx::AS3::Instances::fl_display::BitmapData> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace f4m_14223f940

// @f4 0x14223f940
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Bitmap>   as3_value.h:675
namespace f4m_14223f950 {
// src: PC_PDB_2019 0x14223f950
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Bitmap>

namespace Scaleform {

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx { namespace AS3 {

class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances { namespace fl_display {

class Bitmap : public Object
{
};

} } // namespace Instances::fl_display

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_display::Bitmap>(
    Pickable<GFx::AS3::Instances::fl_display::Bitmap> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace f4m_14223f950

// @f4 0x14223f950
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::BitmapData>   as3_value.h:675
namespace f4m_14223f960 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

class Value
{
public:
    void Pick(Object* apObject);
};

}
}
}

struct ScaleformPickable
{
    Scaleform::GFx::AS3::Object* pV;
};

// src: PC_PDB_2019 0x14223f960
void AS3_Value_Pick_2(Scaleform::GFx::AS3::Value* apThis, ScaleformPickable aValue)
{
    apThis->Pick(aValue.pV);
}
}   // namespace f4m_14223f960

// @f4 0x14223f960
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>   as3_value.h:675
namespace f4m_14223f970 {
namespace Scaleform
{

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{

class Object
{
};

namespace Instances
{
namespace fl_display
{
class DisplayObject : public Object
{
};
}
}

class Value
{
public:
    void Pick(Object* v);

    template <class T>
    void Pick(Pickable<T> v);
};

// src: PC_PDB_2019 0x14223f970
template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.GetPtr());
}

template void Value::Pick<Instances::fl_display::DisplayObject>(Pickable<Instances::fl_display::DisplayObject>);

}
}
}
}   // namespace f4m_14223f970

// @f4 0x14223f970
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer>   as3_value.h:675
namespace f4m_14223f980 {
// src: PC_PDB_2019 0x14223f980
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Graphics>

namespace Scaleform {

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx { namespace AS3 {

class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances { namespace fl_display {

class Graphics : public Object
{
};

} } // namespace Instances::fl_display

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_display::Graphics>(
    Pickable<GFx::AS3::Instances::fl_display::Graphics> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace f4m_14223f980

// @f4 0x14223f980
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::FrameLabel>   as3_value.h:675
namespace f4m_14223f990 {
namespace Scaleform
{

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{

class Object
{
};

namespace Instances
{
namespace fl_display
{
class FrameLabel : public Object
{
};
}
}

class Value
{
public:
    void Pick(Object* v);

    template <class T>
    void Pick(Pickable<T> v);
};

// src: PC_PDB_2019 0x14223f990
template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.GetPtr());
}

template void Value::Pick<Instances::fl_display::FrameLabel>(Pickable<Instances::fl_display::FrameLabel>);

}
}
}
}   // namespace f4m_14223f990

// @f4 0x14223f990
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Graphics>   as3_value.h:675
namespace f4m_14223f9a0 {
// src: PC_PDB_2019 0x14223f9a0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>

namespace Scaleform {

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx { namespace AS3 {

class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances { namespace fl_display {

class InteractiveObject : public Object
{
};

} } // namespace Instances::fl_display

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_display::InteractiveObject>(
    Pickable<GFx::AS3::Instances::fl_display::InteractiveObject> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace f4m_14223f9a0

// @f4 0x14223f9a0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath>   as3_value.h:675
namespace f4m_14223f9b0 {
// src: PC_PDB_2019 0x14223f9b0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath>
// Forwards a pickable AS3 instance to the generic Pick.

namespace Scaleform
{

// A pointer wrapper the AS3 instance types are passed in.
template <class T>
class Pickable
{
public:
	Pickable(T* a_ptr) : m_ptr(a_ptr) {}

	T* m_ptr;
};

namespace GFx
{
namespace AS3
{

class Object
{
};

namespace Instances
{
namespace fl_display
{

class GraphicsPath : public Object
{
};

}   // namespace fl_display
}   // namespace Instances

class Value
{
public:
	template <class T>
	void Pick(Pickable<T> v)
	{
		Pick(static_cast<Object*>(v.m_ptr));
	}

	void Pick(Object* p);
};

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath>);
}   // namespace f4m_14223f9b0

// @f4 0x14223f9b0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>   as3_value.h:675
namespace f4m_14223f9c0 {
namespace Scaleform
{
    template<class T>
    class Pickable
    {
    public:
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx { namespace AS3
    {
        class Object
        {
        public:
            virtual ~Object();
        };

        namespace Instances { namespace fl_display
        {
            class LoaderInfo : public Object
            {
            };
        } }

        class Value
        {
        public:
            struct Extra
            {
                void* pWeakProxy;
            };

            struct VU
            {
                void* VS1;
                void* VS2;
            };

            void Pick(Object* v);

            // src: PC_PDB_2019 0x14223f9c0
            template<typename T>
            void Pick(Pickable<T> v)
            {
                Pick(v.GetPtr());
            }

            unsigned long Flags;
            Extra         Bonus;
            VU            value;
        };

        template void Value::Pick<Instances::fl_display::LoaderInfo>(Pickable<Instances::fl_display::LoaderInfo> v);
    } }
}
}   // namespace f4m_14223f9c0

// @f4 0x14223f9c0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Loader>   as3_value.h:675
namespace f4m_14223f9d0 {
// src: PC_PDB_2019 0x14223f9d0

namespace Scaleform
{
    // A pointer to a reference-counted object that is being picked out of a value.
    template <class T>
    class Pickable
    {
    public:
        T* pV;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Object
            {
            };

            namespace Instances
            {
                namespace fl_display
                {
                    class Loader : public Object
                    {
                    };
                }
            }

            class Value
            {
            public:
                void Pick(Object* p);

                template <class T>
                void Pick(Pickable<T> v);
            };

            // src: PC_PDB_2019 0x14223f9d0
            template <class T>
            void Value::Pick(Pickable<T> v)
            {
                Pick(v.pV);
            }

            template void Value::Pick<Instances::fl_display::Loader>(Pickable<Instances::fl_display::Loader> v);
        }
    }
}
}   // namespace f4m_14223f9d0

// @f4 0x14223f9d0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo>   as3_value.h:675
namespace f4m_14223f9e0 {
// src: PC_PDB_2019 0x14223f9e0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

// A by-value wrapper that hands a wrapped instance over to a value.
template <typename T>
class Pickable
{
public:
    T* pV;  // 0x00
};

class Value
{
public:
    template <typename T>
    void Pick(Pickable<T> v)
    {
        Pick(v.pV);
    }

    void Pick(Object* pObject);

    unsigned long Flags;  // 0x00
};

namespace Instances
{
namespace fl_display
{

class MovieClip : public Object
{
};

}  // namespace fl_display
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::MovieClip>(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_display::MovieClip>);
}   // namespace f4m_14223f9e0

// @f4 0x14223f9e0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::MorphShape>   as3_value.h:675
namespace f4m_14223f9f0 {
namespace Scaleform
{
// Smart pointer the script values take by value.
template <class T>
class Pickable
{
public:
    T* pV;   // 0x00
};

namespace GFx
{
namespace AS3
{
class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> p);
};

namespace Instances
{
    namespace fl_display
    {
        class MorphShape : public Object
        {
        };
    }
}

template <class T>
void Value::Pick(Pickable<T> p)
{
    Pick(p.pV);
}

// src: PC_PDB_2019 0x14223f9f0
template void Value::Pick<Instances::fl_display::MorphShape>(Pickable<Instances::fl_display::MorphShape> p);
}
}
}
}   // namespace f4m_14223f9f0

// @f4 0x14223f9f0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::MovieClip>   as3_value.h:675
namespace f4m_14223fa00 {
// src: PC_PDB_2019 0x14223fa00
//
// Scaleform::GFx::AS3::Value::Pick<fl_display::Shape>: a pickable instance is
// forwarded to the Object* overload, which is where the value is stored.

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class Object
			{
			};

			// A reference to an instance of one known AS3 class.
			template <class T>
			class Pickable
			{
			public:
				T* m_pObject;
			};

			class Value
			{
			public:
				void Pick(Object* a_pObject);

				template <class T>
				void Pick(Pickable<T> a_value);
			};

			namespace Instances
			{
				namespace fl_display
				{
					class Shape : public Object
					{
					};
				}
			}

			template <class T>
			void Value::Pick(Pickable<T> a_value)
			{
				Pick(a_value.m_pObject);
			}
		}
	}
}

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Shape>(
	Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_display::Shape> a_value);
}   // namespace f4m_14223fa00

// @f4 0x14223fa00
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Scene>   as3_value.h:675
namespace f4m_14223fa10 {
// src: PC_PDB_2019 0x14223fa10

namespace Scaleform
{

// A thin wrapper the generated accessors use to hand one AS3 object over.
template <class T>
class Pickable
{
public:
    T* pObject;
};

namespace GFx
{
namespace AS3
{

class Object;

class Value
{
public:
    void Pick(Object* pObject);

    template <class T>
    void Pick(Scaleform::Pickable<T> v)
    {
        Pick((Object*)v.pObject);
    }
};

namespace Instances
{
namespace fl_display
{
class Scene;
}
} // namespace Instances

template void Value::Pick(Scaleform::Pickable<Instances::fl_display::Scene>);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223fa10

// @f4 0x14223fa10
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Shape>   as3_value.h:675
namespace f4m_14223fa20 {
// src: PC_PDB_2019 0x14223fa20

namespace Scaleform
{
    // A pointer to a reference-counted object that is being picked out of a value.
    template <class T>
    class Pickable
    {
    public:
        T* pV;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Object
            {
            };

            namespace Instances
            {
                namespace fl_display
                {
                    class Sprite : public Object
                    {
                    };
                }
            }

            class Value
            {
            public:
                void Pick(Object* p);

                template <class T>
                void Pick(Pickable<T> v);
            };

            // src: PC_PDB_2019 0x14223fa20
            template <class T>
            void Value::Pick(Pickable<T> v)
            {
                Pick(v.pV);
            }

            template void Value::Pick<Instances::fl_display::Sprite>(Pickable<Instances::fl_display::Sprite> v);
        }
    }
}
}   // namespace f4m_14223fa20

// @f4 0x14223fa20
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton>   as3_value.h:675
namespace f4m_14223fa30 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

class Value
{
public:
    void Pick(Object* apObject);
};

}
}
}

struct ScaleformPickable
{
    Scaleform::GFx::AS3::Object* pV;
};

// src: PC_PDB_2019 0x14223fa30
void AS3_Value_Pick_3(Scaleform::GFx::AS3::Value* apThis, ScaleformPickable aValue)
{
    apThis->Pick(aValue.pV);
}
}   // namespace f4m_14223fa30

// @f4 0x14223fa30
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Sprite>   as3_value.h:675
namespace f4m_14223fa40 {
// src: PC_PDB_2019 0x14223fa40

namespace Scaleform
{

template<class T>
class Pickable
{
public:
    T *pV;   // 0x00
};

namespace GFx
{
namespace AS3
{

class Object
{
};

class Value
{
public:
    void Pick(Object *pobject);

    template<class T>
    void Pick(Pickable<T> v);
};

namespace Instances
{
namespace fl_display
{

class Stage : public Object
{
};

}   // namespace fl_display
}   // namespace Instances

template<class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.pV);
}

template void Value::Pick<Instances::fl_display::Stage>(Pickable<Instances::fl_display::Stage>);

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace f4m_14223fa40

// @f4 0x14223fa40
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Stage>   as3_value.h:675
namespace f4m_14223fa50 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Object {};

// A wrapper that carries one AS3 object pointer.
template <class T>
class Pickable {
public:
    T* pV;   // +0x00
};

class Value {
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances {
namespace fl_display {

class Stage : public Object {};

} // namespace fl_display
} // namespace Instances

template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.pV);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14223fa50
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Stage>(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_display::Stage>);
}   // namespace f4m_14223fa50

// @f4 0x1422480f0
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>,2>,Scaleform::ArrayDefaultPolicy>
namespace f4m_142248100 {
class Allocator_142248100
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator_142248100* Scaleform_Memory_pGlobalHeap;
inline Allocator_142248100& GetAllocator_142248100() { return *Scaleform_Memory_pGlobalHeap; }

void Scaleform_RefCountNTSImpl_Release(void* object) throw();

struct ArrayBase_142248100
{
    void** Data;
    uint64_t Size;
    uint64_t Policy;
    uint64_t Pad;

    ~ArrayBase_142248100() throw();
};

// src: PC_PDB_2019 0x142248100
ArrayBase_142248100::~ArrayBase_142248100() throw()
{
    void** p = Data + Size - 1;
    for (uint64_t i = Size; i > 0; i--)
    {
        if (*p)
            Scaleform_RefCountNTSImpl_Release(*p);
        p--;
    }
    GetAllocator_142248100().Free(Data);
}
}   // namespace f4m_142248100

// @f4 0x142248260
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Sc   sf_array.h:94
namespace f4m_142248270 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImpl_Release(void*);

void Scaleform_ArrayDataBase_dtor(Object* apArg1)
{
    unsigned __int64 value = apArg1->m8;
    void* value3 = (uint8_t*)apArg1->m0 + (apArg1->m8 - 1) * 8;
    Object2* cur = (Object2*)value3;
    unsigned __int64 cur2 = value;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            Scaleform_RefCountNTSImpl_Release(cur->m0);
        }
        cur = (Object2*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace f4m_142248270

// @f4 0x142248340
// Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataDH<Scalef
namespace f4m_142248350 {
namespace Scaleform {

class RefCountNTSImpl {
public:
    void Release() const;
};

namespace GFx {

class DisplayObjectBase : public RefCountNTSImpl {
};

}  // namespace GFx

template <class T>
class Ptr {
public:
    T* pObject;
};

template <class T, int N>
struct AllocatorDH;

struct ArrayDefaultPolicy;

template <class T, class Allocator, class Policy>
class ArrayDataDH {
public:
    // src: PC_PDB_2019 0x142248350
    ~ArrayDataDH() {
        size_t count = Size;
        T* element = Data + (count - 1);
        while (count != 0) {
            if (element->pObject) {
                element->pObject->Release();
            }
            --element;
            --count;
        }
        void* heap = Scaleform_Memory_pGlobalHeap;
        void** vtable = *reinterpret_cast<void***>(heap);
        reinterpret_cast<void (*)(void*, void*)>(vtable[12])(heap, Data);
    }

    T* Data;
    size_t Size;
};

}  // namespace Scaleform

extern void* Scaleform_Memory_pGlobalHeap;

template class Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>,
                                      Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>, 2>,
                                      Scaleform::ArrayDefaultPolicy>;
}   // namespace f4m_142248350

// @f4 0x142249040
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Scene> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Scene>   as3_marshalling.h:2156
namespace f4m_142249050 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_142249050(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_142249050

// @f4 0x14224bf20
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,328>::operator new   sf_refcount.h:223
namespace f4m_14224bf30 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountBaseStatImpl_op_new(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x148;
    Scaleform_Memory_pGlobalHeap->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_14224bf30

// @f4 0x14224bff0
// Scaleform::Ptr<Scaleform::GFx::AS3::PtrReleaseProxy<328> >::operator=   sf_refcount.h:462
namespace f4m_14224c000 {
// src: PC_PDB_2019 0x14224c000
namespace Scaleform
{
	class Unnamed_14224c000;
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed_14224c000>;
}
}   // namespace f4m_14224c000

// @f4 0x14224c030
// Scaleform::Ptr<Scaleform::GFx::DisplayObject>::operator=   sf_refcount.h:462
namespace f4m_14224c040 {
// src: PC_PDB_2019 0x14224c040
namespace Scaleform
{
	class Unnamed_14224c040;
	void Scaleform_RefCountNTSImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountNTSImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed_14224c040>;
}
}   // namespace f4m_14224c040

// @f4 0x14224c070
// Scaleform::Ptr<Scaleform::GFx::DrawingContext>::operator=   sf_refcount.h:455
namespace f4m_14224c080 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_op_assign_2(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_14224c080

// @f4 0x14224c0c0
// Scaleform::Ptr<Scaleform::Render::Filter>::operator=   sf_refcount.h:455
namespace f4m_14224c0d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign_3(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_14224c0d0

// @f4 0x14224c100
// Scaleform::Ptr<Scaleform::Render::GradientData>::operator=   sf_refcount.h:462
namespace f4m_14224c110 {
// src: PC_PDB_2019 0x14224c110
namespace Scaleform
{
	namespace Render
	{
		class GradientData;
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Render::GradientData>;
}
}   // namespace f4m_14224c110

// @f4 0x14224c140
// Scaleform::Ptr<Scaleform::Render::ImageBase>::operator=   sf_refcount.h:462
namespace f4m_14224c150 {
struct RefTarget_14224c150 {
    virtual void unk00();
    virtual void unk08();
    virtual void Release();
};

struct RefHolder_14224c150 {
    RefTarget_14224c150* target;
};

RefHolder_14224c150* Scaleform_Ptr_op_assign_4(RefHolder_14224c150* holder, RefTarget_14224c150* value)
{
    RefTarget_14224c150* current = holder->target;
    if (current)
        current->Release();
    holder->target = value;
    return holder;
}
}   // namespace f4m_14224c150

// @f4 0x14224c180
// Scaleform::Ptr<Scaleform::Render::ImageBase>::operator=   sf_refcount.h:455
namespace f4m_14224c190 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* Scaleform_Ptr_op_assign_5(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_14224c190

// @f4 0x14224c4b0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Scene>::operator=   as3_abc_type.h:193
namespace f4m_14224c4c0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

RCntPtr** target_14224c4c0(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                AS3_RefCountBaseGC_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_14224c4c0

// @f4 0x14224f3e0
// Scaleform::GFx::AS3::Value::Assign   as3_value.h:519
namespace f4m_14224f3f0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;
void AS3_Value_ReleaseInternal(Value* value);

class Value
{
public:
    void Assign(long v);

private:
    enum Kind
    {
        kInteger = 2,
        kLastPrimitive = 9,
        kKindMask = 0x1f
    };

    union Extra
    {
        void* pointer;
        uint64_t bits;
    };

    union VU
    {
        explicit VU(long v) : VInt(v) {}
        long VInt;
        double VNumber;
        double words[2];
    };

    void ReleaseWeakRef();

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x14224f3f0
void Value::Assign(long v)
{
    const unsigned long flags = Flags;
    const Kind kind = static_cast<Kind>(flags & kKindMask);
    if (kind > kLastPrimitive)
    {
        if (static_cast<unsigned char>(flags >> 9) & 1)
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal(this);
    }
    Flags = (Flags & ~kKindMask) | kInteger;
    const VU number(v);
    value = number;
}
}
}
}
}   // namespace f4m_14224f3f0

// @f4 0x14224f440
// Scaleform::GFx::AS3::Value::Assign   as3_value.h:536
namespace f4m_14224f450 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;
void AS3_Value_ReleaseInternal(Value* value);

class Value
{
public:
    void Assign(unsigned long v);

private:
    enum Kind
    {
        kUnsignedInteger = 3,
        kLastPrimitive = 9,
        kKindMask = 0x1f
    };

    union Extra
    {
        void* pointer;
        uint64_t bits;
    };

    union VU
    {
        explicit VU(unsigned long v) : VUInt(v) {}
        unsigned long VUInt;
        double VNumber;
        double words[2];
    };

    void ReleaseWeakRef();

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x14224f450
void Value::Assign(unsigned long v)
{
    const unsigned long flags = Flags;
    const Kind kind = static_cast<Kind>(flags & kKindMask);
    if (kind > kLastPrimitive)
    {
        if (static_cast<unsigned char>(flags >> 9) & 1)
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal(this);
    }
    Flags = (Flags & ~kKindMask) | kUnsignedInteger;
    const VU number(v);
    value = number;
}
}
}
}
}   // namespace f4m_14224f450

// @f4 0x14224f4a0
// Scaleform::GFx::AS3::Value::Assign   as3_value.h:572
namespace f4m_14224f4b0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;
void AS3_Value_ReleaseInternal(Value* value);

class Value
{
public:
    void Assign(double v);

private:
    enum Kind
    {
        kNumber = 4,
        kLastPrimitive = 9,
        kKindMask = 0x1f
    };

    union Extra
    {
        void* pointer;
        uint64_t bits;
    };

    union VU
    {
        explicit VU(double number) : VNumber(number) {}
        double VNumber;
        double words[2];
    };

    void ReleaseWeakRef();

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x14224f4b0
void Value::Assign(double v)
{
    const VU number(v);
    const unsigned long flags = Flags;
    const Kind kind = static_cast<Kind>(flags & kKindMask);
    if (kind > kLastPrimitive)
    {
        if (static_cast<unsigned char>(flags >> 9) & 1)
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal(this);
    }
    Flags = (Flags & ~kKindMask) | kNumber;
    value = number;
}
}
}
}
}   // namespace f4m_14224f4b0

// @f4 0x142250900
// Scaleform::ConstructorCPP<Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr>::DestructArray   sf_allocator.h:438
namespace f4m_142250910 {
struct Item_142250910
{
    uint32_t flags;               
    uint8_t unk04[0x24];          
};

void AS3_Value_ReleaseWeakRef(Item_142250910* item);
void AS3_Value_ReleaseInternal(Item_142250910* item);

void Scaleform_ConstructorCPP_DestructArray(Item_142250910* items, uint64_t count)
{
    Item_142250910* item = &items[count - 1];

    if (count == 0)
        return;

    while (count != 0)
    {
        uint32_t flags = item->flags;
        if ((int)(flags & 0x1F) > 9)
        {
            if (((uint8_t)(flags >> 9) & 1) != 0)
                AS3_Value_ReleaseWeakRef(item);
            else
                AS3_Value_ReleaseInternal(item);
        }
        --item;
        --count;
    }
}
}   // namespace f4m_142250910

// @f4 0x142251c20
// Scaleform::GFx::AS3::ArrayBase::GetFixed   as3_obj_vec_vectorbase.h:148
namespace f4m_142251c30 {
struct Record_142251c30
{
    unsigned __int64 unk00;
    unsigned char value;
};
unsigned char AS3_ArrayBase_GetFixed(const Record_142251c30* record)
{
    return record->value;
}
}   // namespace f4m_142251c30

// @f4 0x142251ca0
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::GetFrameScript   as3_obj_display_sprite.h:123
namespace f4m_142251cb0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool fl_display_Sprite_GetFrameScript()
{
    return false;
}
}   // namespace f4m_142251cb0

// @f4 0x142251cb0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::GetHeight   as3_obj_geom_rectangle.h:105
namespace f4m_142251cc0 {
// A Rectangle's data: an fl::Object base subobject followed by four doubles.
struct RectangleData {
    char base[0x40];
    double height;
    double width;
    double x;
    double y;
};

// Returns the rectangle's height.
double fl_geom_Rectangle_GetHeight(const RectangleData* self) {
    return self->height;
}
}   // namespace f4m_142251cc0

// @f4 0x142252890
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::HasFrameScript   as3_obj_display_sprite.h:122
namespace f4m_1422528a0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool fl_display_Sprite_HasFrameScript()
{
    return false;
}
}   // namespace f4m_1422528a0

// @f4 0x142252b10
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::IsMovieClip   as3_obj_display_movieclip.h:122
namespace f4m_142252b20 {
// Constant affirmative answer for the interior-cell world location query.
bool fl_display_MovieClip_IsMovieClip()
{
    return true;
}
}   // namespace f4m_142252b20

// @f4 0x142252b20
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::IsMovieClip   as3_obj_display_sprite.h:124
namespace f4m_142252b30 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool fl_display_Sprite_IsMovieClip()
{
    return false;
}
}   // namespace f4m_142252b30

// @f4 0x142253c90
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain>::Pick   as3_abc_type.h:223
namespace f4m_142253ca0 {
// src: PC_PDB_2019 0x142253ca0
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl_system
				{
					class ApplicationDomain : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain>;
		}
	}
}
}   // namespace f4m_142253ca0

// @f4 0x142253cf0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::BitmapData>::Pick   as3_abc_type.h:223
namespace f4m_142253d00 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk00, unk08, unk10, unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {};
template <class T> class Pickable { public: Pickable(T* p) : pV(p) {} T* GetPtr() const { return pV; } T* pV; };
template <class T>
class SPtr {
public:
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() { Release(); }
    SPtr& operator=(const Pickable<T>& v) {
        if (v.GetPtr() != pObject) {
            Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
    SPtr& Pick(Pickable<T> v);
    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* pObject;
private:
    void Release() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
};
namespace Instances { namespace fl_display { class BitmapData : public Object {}; } }
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142253d00
template <>
SPtr<Instances::fl_display::BitmapData>& SPtr<Instances::fl_display::BitmapData>::Pick(Pickable<Instances::fl_display::BitmapData> v) {
    if (v.GetPtr() != pObject) {
        Release();
        pObject = v.GetPtr();
    }
    return *this;
}
}   // namespace f4m_142253d00

// @f4 0x142254f00
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Scene>::Set   as3_abc_type.h:265
namespace f4m_142254f10 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

RCntPtr** target_142254f10(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                AS3_RefCountBaseGC_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_142254f10

// @f4 0x142255d60
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Scene>::SetPtr   as3_abc_type.h:250
namespace f4m_142255d70 {
void AS3_RefCountBaseGC_ReleaseInternal(void);

uint64_t* AS3_SPtr_SetPtr_8(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                AS3_RefCountBaseGC_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_142255d70
