#include "f4_common.h"
#include <new>
#include <cstdint>
#include <stdint.h>
#include <algorithm>
#include <string.h>

// @f4 0x142232ea0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,11,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,Scaleform::GF   as3_marshalling.h:2636
namespace f4m_142232eb0 {
namespace Scaleform
{
	namespace GFx
	{
		class ASStringManager;

		// Shared, reference-counted string data.
		class ASStringNode
		{
		public:
			const char* pData;			// 00
			ASStringManager* pManager;	// 08
			ASStringNode* pNextAlloc;	// 10
			unsigned RefCount;			// 18
			unsigned HashFlags;			// 1C
			unsigned Size;				// 20

			// Scaleform::GFx::ASStringNode::ReleaseNode
			void GFx_ASStringNode_ReleaseNode() throw();

			void AddRef()
			{
				++RefCount;
			}

			void Release()
			{
				if (--RefCount == 0)
					GFx_ASStringNode_ReleaseNode();
			}
		};

		// Owner of all string nodes; holds the empty and null string nodes.
		class ASStringManager
		{
		public:
			char pad00[0x40];
			ASStringNode EmptyStringNode;	// 40
			ASStringNode NullStringNode;	// 68

			ASStringNode* GetEmptyStringNode()
			{
				return &EmptyStringNode;
			}

			ASStringNode* GetNullStringNode()
			{
				return &NullStringNode;
			}
		};

		class ASString
		{
		public:
			ASStringNode* pNode;

			explicit ASString(ASStringNode* node) : pNode(node)
			{
				pNode->AddRef();
			}

			ASString(const ASString& other) : pNode(other.pNode)
			{
				pNode->AddRef();
			}

			void Release()
			{
				pNode->Release();
			}

			ASStringManager* GetManager() const
			{
				return pNode->pManager;
			}

			void AssignNode(ASStringNode* node)
			{
				node->AddRef();
				pNode->Release();
				pNode = node;
			}
		};

		namespace AS3
		{
			struct ThunkInfo;

			namespace Instances
			{
				namespace fl_display
				{
					class DisplayObject;
					class __multiple_inheritance DisplayObjectContainer;
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr() : pObject(0)
				{
				}
			};

			// Holds the built-in strings of the VM.
			class StringManager
			{
			public:
				char pad000[0x208];
				ASStringManager* pStringManager;	// 208

				ASString CreateEmptyString()
				{
					return ASString(pStringManager->GetEmptyStringNode());
				}
			};

			// Result of a conversion.
			struct CheckResult
			{
				bool Result;
			};

			class Value
			{
			public:
				unsigned long Flags;	// 00
				void* Bonus;			// 08
				void* pObject;			// 10

				enum { kKindMask = 0x1f, kString = 10, kObject = 12, kLastObject = 15 };

				unsigned GetKind() const
				{
					return Flags & kKindMask;
				}

				bool IsNull() const
				{
					unsigned kind = GetKind();
					return (kind - kObject <= kLastObject - kObject || kind == kString) && pObject == 0;
				}

				void* GetObject() const
				{
					return pObject;
				}

				// Scaleform::GFx::AS3::Value::Convert2String
				CheckResult AS3_Value_Convert2String(ASString& result) const throw();
			};

			class VM
			{
			public:
				char pad000[0x10];
				StringManager& StringManagerRef;	// 10
				char pad018[0xa8 - 0x18];
				bool HandleException;				// A8

				StringManager& GetStringManager()
				{
					return StringManagerRef;
				}

				bool IsException() const
				{
					return HandleException;
				}
			};

			// Default argument values of a one-argument thunk.
			template <class A0>
			struct DefArgs1
			{
				ASString _0;

				DefArgs1(const ASString& a0) : _0(a0)
				{
				}
			};

			// Unboxed result and first argument of a thunk call.
			template <class R, class A0>
			class UnboxArgV1
			{
			public:
				VM& vm;
				Value& result;
				R r;
				ASString _0;

				UnboxArgV1(VM& v, Value& res, unsigned argc, const Value* argv, const DefArgs1<const ASString&>& da)
					: vm(v), result(res), _0(da._0)
				{
					if (argc > 0)
					{
						const Value& arg = argv[0];
						if (arg.IsNull())
							_0.AssignNode(_0.GetManager()->GetNullStringNode());
						else
							arg.AS3_Value_Convert2String(_0);
					}
				}

				// Destructor: releases the result and the argument.
				void AS3_UnboxArgV1_dtor() throw();
			};

			template <class T, int N, class R, class A0>
			struct ThunkFunc1
			{
				static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv) throw();
			};
		}
	}
}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_display;

// The DisplayObjectContainer method the thunk calls.
extern void (DisplayObjectContainer::*AS3_ThunkFunc1_Method_22)(SPtr<DisplayObject>& result, const ASString& name);

// src: PC_PDB_2019 0x142232eb0
// Calls DisplayObjectContainer method 11 (one string argument, returns a DisplayObject).
template <>
void ThunkFunc1<DisplayObjectContainer, 11, SPtr<DisplayObject>, const ASString&>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv) throw()
{
	DisplayObjectContainer* real_obj = static_cast<DisplayObjectContainer*>(obj.GetObject());
	ASString empty(vm.GetStringManager().pStringManager->GetEmptyStringNode());
	DefArgs1<const ASString&> defaults(empty);
	empty.Release();
	UnboxArgV1<SPtr<DisplayObject>, const ASString&> args(vm, result, argc, argv, defaults);
	if (!vm.IsException())
		(real_obj->*AS3_ThunkFunc1_Method_22)(args.r, args._0);
	args.AS3_UnboxArgV1_dtor();
	defaults._0.Release();
}
}   // namespace f4m_142232eb0

// @f4 0x142244600
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject *,Scaleform::GFx::ASString const &>::UnboxArgV2<Scaleform::GFx::AS3::Val   as3_marshalling.h:2342
namespace f4m_142244610 {
struct AS3Value_142244610;
struct ASStringNode_142244610;
struct ASString_142244610;

extern "C" {
void AS3_Value_ReleaseWeakRef(AS3Value_142244610* v);
void AS3_Value_ReleaseInternal(AS3Value_142244610* v);
void AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, AS3Value_142244610* outVal, const AS3Value_142244610* srcVal);
void GFx_ASStringNode_ReleaseNode(ASStringNode_142244610* node);
struct CheckResult_142244610 { bool ok; };
CheckResult_142244610* AS3_Value_Convert2String(const AS3Value_142244610* self, CheckResult_142244610* out, ASString_142244610& res);
extern uint8_t AS3_fl_display_InteractiveObjectTI;
}

struct ASStringManager_142244610 {
    uint8_t unk00[0x68];
    uint8_t nullNode[0x28];
};

struct ASStringNode_142244610 {
    uint8_t unk00[0x08];
    ASStringManager_142244610* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct ASString_142244610 {
    ASStringNode_142244610* pNode;

    ASString_142244610(ASStringNode_142244610* n) : pNode(n) {}
    ASString_142244610(const ASString_142244610& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    void AssignNode(ASStringNode_142244610* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value_142244610 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_142244610() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
    ~AS3Value_142244610();
};

AS3Value_142244610::~AS3Value_142244610() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct VM_142244610 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct DefPair_142244610 {
    void* d1;
    ASString_142244610 d2;
};

struct UnboxArgV2_142244610 {
    VM_142244610* vm;
    AS3Value_142244610* result;
    void* v1;
    ASString_142244610 v2;

    UnboxArgV2_142244610() : v2(static_cast<ASStringNode_142244610*>(0)) {}
};

// src: PC_PDB_2019 0x142244610
UnboxArgV2_142244610* AS3_UnboxArgV2_ctor_8(UnboxArgV2_142244610* self, VM_142244610& vm_, AS3Value_142244610& r_, uint32_t argc, const AS3Value_142244610* argv, const DefPair_142244610& def) {
    self->vm = &vm_;
    self->result = &r_;
    self->v1 = def.d1;
    if (argc > 0) {
        AS3Value_142244610 conv;
        AS3_Impl_CoerceInternal(&vm_, &AS3_fl_display_InteractiveObjectTI, &conv, &argv[0]);
        self->v1 = reinterpret_cast<void*>(conv.ValLo);
    }
    self->v2.pNode = def.d2.pNode;
    self->v2.pNode->AddRef();
    if (!vm_.ExceptionThrown && argc > 1) {
        if (argv[1].IsNull()) {
            ASStringNode_142244610* nn = reinterpret_cast<ASStringNode_142244610*>(self->v2.pNode->pManager->nullNode);
            self->v2.AssignNode(nn);
        } else {
            CheckResult_142244610 cr;
            AS3_Value_Convert2String(&argv[1], &cr, self->v2);
        }
    }
    return self;
}
}   // namespace f4m_142244610

// @f4 0x142246ec0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::DisplayObject   as3_obj_display_displayobject.cpp:184
namespace f4m_142246ed0 {
extern const void* DAT_142edb130[];
extern const void* DAT_142edc630[];

namespace Scaleform {

struct AllocInfo {
    unsigned int StatId;
};

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info = 0);
};

class RefCountImplCore {
public:
    volatile int RefCount;

    RefCountImplCore() {
        RefCount = 1;
    }

    virtual ~RefCountImplCore();
};

class RefCountVImpl : public RefCountImplCore {
public:
    void Release();
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr() : pObject(0) {}

    Ptr<T>& operator=(T* p) {
        if (pObject)
            pObject->Base.Release();
        pObject = p;
        return *this;
    }
};

namespace GFx {

class DisplayObject;

namespace AS3 {

template <int Stat>
struct PtrReleaseProxy {
    RefCountVImpl Base;
    void* Data;
    size_t Size;
    size_t Capacity;

    PtrReleaseProxy() : Base() {
        *reinterpret_cast<const void**>(&Base) = DAT_142edc630;
        Data = 0;
        Size = 0;
        Capacity = 0;
    }

    void* operator new(size_t sz, const void* thisPtr);
    void operator delete(void*, const void*) {}
};

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr() : pObject(0) {}
};

namespace InstanceTraits {
class Traits;
}

namespace Instances {

namespace fl_events {
class EventDispatcher {
public:
    const void* pVtable;
    uint64_t f08[10];

protected:
    EventDispatcher(InstanceTraits::Traits& t);
};
}

namespace fl_display {

class LoaderInfo;

class DisplayObjectBase : public fl_events::EventDispatcher {
protected:
    DisplayObjectBase(InstanceTraits::Traits& t) : fl_events::EventDispatcher(t) {
        pVtable = DAT_142edb130;
    }
};

class DisplayObject : public DisplayObjectBase {
public:
    SPtr<LoaderInfo> pLoaderInfo;
    Ptr<GFx::DisplayObject> pDispObj;
    Ptr<PtrReleaseProxy<328> > pReleaseProxy;

protected:
    DisplayObject(InstanceTraits::Traits& t);
};

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <int Stat>
inline void* Scaleform::GFx::AS3::PtrReleaseProxy<Stat>::operator new(size_t sz, const void* thisPtr) {
    Scaleform::AllocInfo info;
    info.StatId = Stat;
    return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, sz, &info);
}

// src: PC_PDB_2019 0x142246ed0
Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::DisplayObject(
    Scaleform::GFx::AS3::InstanceTraits::Traits& t)
    : DisplayObjectBase(t)
    , pLoaderInfo()
    , pDispObj()
    , pReleaseProxy()
{
    pReleaseProxy = new (this) PtrReleaseProxy<328>();
}
}   // namespace f4m_142246ed0

// @f4 0x142247400
// Scaleform::GFx::ImageResource::ImageResource   gfx_imageresource.h:91
namespace f4m_142247410 {
// src: PC_PDB_2019 0x142247410
// Scaleform::GFx::ImageResource::ImageResource(Render::ImageBase* pimage, Resource::ResourceUse use)
// (Scaleform/GFx/GFx_ImageResource.cpp): an image resource whose delegate image forwards to the wrapped image;
// an image source is kept as the source, a plain image as the image.

extern const void* const DAT_142eafc20[];   // Scaleform::GFx::Resource vtable
extern const void* const DAT_142eb02b0[];   // Scaleform::GFx::ImageResource vtable
extern const void* const DAT_142eb01e0[];   // Scaleform::GFx::ImageResource::ImageDelegate vtable

namespace Scaleform
{
    // src: Scaleform SDK (AtomicInt: a volatile value)
    template <class T>
    class AtomicInt
    {
    public:
        // Reads the previous value (kept for its volatile access), then stores the new one.
        void Store_Release(T val)
        {
            T old = Value;
            old = Value;
            Value = val;
        }

        volatile T Value;
    };

    // src: Scaleform SDK (AtomicPtr: a volatile pointer)
    template <class T>
    class AtomicPtr
    {
    public:
        AtomicPtr() { Store_Release(0); }

        // Stores the pointer, then reads it back.
        void Store_Release(T* val)
        {
            Value = val;
            T* check = Value;
        }

        T* volatile Value;
    };

    // src: Scaleform SDK (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;   // 08
    };

namespace Render
{
    // src: Scaleform SDK (Render::ImageBase)
    class ImageBase : public RefCountImplCore
    {
    public:
        enum ImageType
        {
            Type_Image = 0
        };

        virtual int GetFormat() const;
        virtual int GetFormatNoConv() const;
        virtual ImageType GetImageType() const;
    };

    class Texture;

    // src: Scaleform SDK (Render::Image, reduced)
    class Image : public ImageBase
    {
    public:
        Image() : pUpdateSync(0), pInverseMatrix(0), pMatrix(0) {}
        virtual ~Image();

        AtomicPtr<Texture> pTexture;   // 10
        void* pUpdateSync;          // 18
        void* pInverseMatrix;       // 20
        void* pMatrix;              // 28
    };

    class ImageSource;
}

namespace GFx
{
    // src: Scaleform SDK (ResourceKey)
    class ResourceKey
    {
    public:
        ResourceKey();

        void* pKeyInterface;   // 00
        void* hKeyData;        // 08
    };

    // src: Scaleform SDK (Resource: ref count and owning library)
    class Resource
    {
    public:
        enum ResourceUse
        {
            Use_None = 0,
            Use_Bitmap = 1
        };

        // The derived class passes its vtable: the base one is in place while the count is set.
        Resource(const void* const* pvtable)
        {
            vfptr = DAT_142eafc20;
            RefCount.Store_Release(1);
            pLib = 0;
            vfptr = pvtable;
        }

        const void* const* vfptr;   // 00
        AtomicInt<int> RefCount;    // 08
        void* pLib;                 // 10
    };

    // src: Scaleform SDK (ImageResource)
    class ImageResource : public Resource
    {
    public:
        // src: Scaleform SDK (ImageResource::ImageDelegate)
        class ImageDelegate : public Render::Image
        {
        public:
            ImageDelegate()
            {
                *reinterpret_cast<const void* const**>(this) = DAT_142eb01e0;
            }
        };

        ImageResource(Render::ImageBase* pimage, ResourceUse use) throw();

        void SetImage(Render::Image* pimage);
        void SetImageSource(Render::ImageSource* pimage);

        Render::ImageBase* pImage;   // 18
        ImageDelegate Delegate;      // 20
        ResourceKey Key;             // 50
        ResourceUse UseType;         // 60
    };

    ImageResource::ImageResource(Render::ImageBase* pimage, ResourceUse use) throw()
        : Resource(DAT_142eb02b0), pImage(0), UseType(use)
    {
        if (pimage) {
            if (pimage->GetImageType() != Render::ImageBase::Type_Image)
                SetImageSource((Render::ImageSource*)pimage);
            else
                SetImage((Render::Image*)pimage);
        }
    }
}
}
}   // namespace f4m_142247410

// @f4 0x142248160
// Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>,2,Scaleform::ArrayDefaultPolicy>::~ArrayDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>,2,Scaleform::ArrayDefaultPolicy>
namespace f4m_142248170 {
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

void Scaleform_ArrayDH_dtor(Object* apArg1)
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
}   // namespace f4m_142248170

// @f4 0x142248520
// Scaleform::GFx::AS3::PtrReleaseProxy<328>::~PtrReleaseProxy<328>
namespace f4m_142248530 {
struct RefCounted_142248530
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

struct Holder_142248530
{
    uint64_t unk00;
    uint64_t unk08;
    void* field10;
    void* field18;
    void* field20;
};

void Scaleform_RefCountImpl_Release(void* p);
void Scaleform_RefCountNTSImpl_Release(void* p);
void Scaleform_RefCountImplCore_dtor(Holder_142248530* self);
void AS3_RefCountBaseGC_ReleaseInternal(void*);

void AS3_PtrReleaseProxy_dtor(Holder_142248530* self)
{
    if (self->field20 != 0)
        Scaleform_RefCountImpl_Release(self->field20);

    void* field18 = self->field18;
    if (field18 != 0)
    {
        if (((uintptr_t)field18 & 1) != 0)
        {
            self->field18 = (void*)((uintptr_t)field18 - 1);
        }
        else
        {
            RefCounted_142248530* ref = (RefCounted_142248530*)field18;
            uint32_t count = ref->refCount;
            if ((count & 0x3fffff) != 0)
            {
                ref->refCount = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal((void*)ref);
            }
        }
    }

    if (self->field10 != 0)
        Scaleform_RefCountNTSImpl_Release(self->field10);

    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace f4m_142248530

// @f4 0x1422496a0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform:
namespace f4m_1422496b0 {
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

void target_1422496b0(UnboxArgV0* self) {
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
}   // namespace f4m_1422496b0

// @f4 0x142249890
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,long>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_dis
namespace f4m_1422498a0 {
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

void target_1422498a0(UnboxArgV0* self) {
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
}   // namespace f4m_1422498a0

// @f4 0x142249930
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::~UnboxArgV1<Scaleform
namespace f4m_142249940 {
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

void target_142249940(UnboxArgV0* self) {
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
}   // namespace f4m_142249940

// @f4 0x142249a70
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object>,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scale
namespace f4m_142249a80 {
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

void target_142249a80(UnboxArgV0* self) {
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
}   // namespace f4m_142249a80

// @f4 0x142249b10
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scale
namespace f4m_142249b20 {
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

void target_142249b20(UnboxArgV0* self) {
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
}   // namespace f4m_142249b20

// @f4 0x142249bb0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Sc
namespace f4m_142249bc0 {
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

void target_142249bc0(UnboxArgV0* self) {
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
}   // namespace f4m_142249bc0

// @f4 0x142249cf0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::~UnboxArgV1<Scaleform::GFx::
namespace f4m_142249d00 {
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

void target_142249d00(UnboxArgV0* self) {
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
}   // namespace f4m_142249d00

// @f4 0x142249d90
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::~UnboxArgV1<Scaleform::GFx::AS3::SP
namespace f4m_142249da0 {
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

void target_142249da0(UnboxArgV0* self) {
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
}   // namespace f4m_142249da0

// @f4 0x142249e30
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D>,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Sc
namespace f4m_142249e40 {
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

void target_142249e40(UnboxArgV0* self) {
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
}   // namespace f4m_142249e40

// @f4 0x142249ed0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::~UnboxArgV1<Scaleform::GFx::AS3::S
namespace f4m_142249ee0 {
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

void target_142249ee0(UnboxArgV0* self) {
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
}   // namespace f4m_142249ee0

// @f4 0x14224aa60
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::~DisplayObject   as3_obj_display_displayobject.cpp:1173
namespace f4m_14224aa70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    void* m28;
    uint8_t pad30[0x28];
    Object7* m58;
    Object2* m60;
    Object6* m68;
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8;
    uint8_t padc[0x61];
    unsigned char m6d;
};

struct Object3
{
    uint8_t pad0[0x30];
    Object4* m30;
    uint8_t pad38[0x48];
    Object4* m80;
};

struct Object4
{
    uint8_t pad0[0x18];
    Object5* m18;
};

struct Object5
{
    uint8_t pad0[0x94];
    unsigned char m94;
};

struct Object6
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object7
{
    uint8_t pad0[0x20];
    int m20;
};

extern unsigned char DAT_142edb130[];
extern "C" void AS3_AvmDisplayObj_ReleaseAS3Obj(void*);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void*);
extern "C" void Scaleform_RefCountImpl_Release(void*);
extern "C" void Scaleform_RefCountNTSImpl_Release(void*);
extern "C" void fl_events_EventDispatcher_dtor(void*);
extern "C" void AS3_RefCountCollector_AddDelayedReleaseProxy(void*, void*);

void fl_display_DisplayObject_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142edb130;
    if (apArg1->m60 != 0)
    {
        AS3_AvmDisplayObj_ReleaseAS3Obj((uint8_t*)apArg1->m60 + ((unsigned __int64)(unsigned int)apArg1->m60->m6d) * 4);
        Object3* sub = (Object3*)(((unsigned __int64)apArg1->m28) & 0xfffffffffffffffe);
        if ((sub->m80->m18->m94 & 4) != 0)
        {
            Object6* value6 = apArg1->m68;
            if (apArg1->m60 != 0)
            {
                ++apArg1->m60->m8;
            }
            if (value6->m10 != 0)
            {
                Scaleform_RefCountNTSImpl_Release(value6->m10);
            }
            value6->m10 = apArg1->m60;
            Object3* sub2 = (Object3*)(((unsigned __int64)apArg1->m28) & 0xfffffffffffffffe);
            AS3_RefCountCollector_AddDelayedReleaseProxy(sub2->m80->m18, apArg1->m68);
        }
    }
    if (apArg1->m68 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m68);
    }
    if (apArg1->m60 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->m60);
    }
    if (apArg1->m58 != 0)
    {
        if ((((unsigned __int64)apArg1->m58) & 1) != 0)
        {
            apArg1->m58 = (Object7*)((uint8_t*)apArg1->m58 - 1);
        }
        else
        {
            if ((apArg1->m58->m20 & 0x3fffff) != 0)
            {
                void* value11 = apArg1->m58;
                apArg1->m58->m20 = apArg1->m58->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value11);
            }
        }
    }
    return fl_events_EventDispatcher_dtor(apArg1);
}
}   // namespace f4m_14224aa70

// @f4 0x14224c8d0
// Scaleform::GFx::AS3::PtrReleaseProxy<328>::`scalar deleting destructor'
namespace f4m_14224c8e0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    Object2* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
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
    virtual void* vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void* AS3_RefCountBaseGC_ReleaseInternal(void*);
void* Scaleform_RefCountImplCore_dtor(void*);
void* Scaleform_RefCountImpl_Release(void*, int);
void* Scaleform_RefCountNTSImpl_Release(void*);

void* AS3_PtrReleaseProxy_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m20, apArg2);
    }
    if (apArg1->m18 != 0)
    {
        if ((((unsigned __int64)apArg1->m18) & 1) != 0)
        {
            apArg1->m18 = (Object2*)((uint8_t*)apArg1->m18 - 1);
        }
        else
        {
            if ((apArg1->m18->m20 & 0x3fffff) != 0)
            {
                void* value3 = apArg1->m18;
                apArg1->m18->m20 = apArg1->m18->m20 - 1;
                AS3_RefCountBaseGC_ReleaseInternal(value3);
            }
        }
    }
    if (apArg1->m10 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->m10);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14224c8e0

// @f4 0x14224f520
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Clear   as3_obj_display_movieclip.cpp:881
namespace f4m_14224f530 {
struct FrameScriptEntry {
    uint32_t flags;
    uint8_t pad04[0x24];
};

struct FrameScriptHandler {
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
    virtual void unk50();
    virtual void unk58();
    virtual void onDone(uint8_t* data);
};

extern "C" FrameScriptHandler* Scaleform_Memory_pGlobalHeap;

extern "C" void AS3_Value_ReleaseInternal(FrameScriptEntry* entry, uint32_t kind) throw();
extern "C" void AS3_Value_ReleaseWeakRef(void* value) throw();

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value_24f530 {
public:
    void ReleaseWeakRef();
};

namespace Instances {
namespace fl_display {
namespace MovieClip {

class FrameScript {
public:
    void Clear();

    uint8_t* pData;
    uint16_t DescrCnt;
    uint16_t FrameCnt;
};

}}}}}}

// src: PC_PDB_2019 0x14224f530
void Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Clear()
{
    uint8_t* data = pData;
    if (data == 0)
        return;

    int offset = ((FrameCnt + 31) / 32) * 4;
    FrameScriptEntry* entries = (FrameScriptEntry*)(data + offset);

    for (uint32_t index = 0; index < DescrCnt; ++index) {
        FrameScriptEntry* entry = &entries[index];
        uint32_t flags = entry->flags;
        uint32_t kind = flags & 31;
        if ((signed char)kind > 9) {
            uint8_t bit = (uint8_t)(flags >> 9);
            if ((bit & 1) != 0)
                AS3_Value_ReleaseWeakRef(entry);
            else
                AS3_Value_ReleaseInternal(entry, kind);
        }
    }

    Scaleform_Memory_pGlobalHeap->onDone(pData);
    pData = 0;
}
}   // namespace f4m_14224f530

// @f4 0x14224f5f0
// Scaleform::Alg::OperatorLess<Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr>::Compare   sf_alg.h:151
namespace f4m_14224f600 {
struct Entry_14224f600 { unsigned char unknown[0x20]; unsigned key; };

bool Alg_OperatorLess_Compare(const Entry_14224f600* left, const Entry_14224f600* right)
{
    return left->key < right->key;
}
}   // namespace f4m_14224f600

// @f4 0x14224f6f0
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::CreateFakeScene   as3_obj_display_movieclip.cpp:628
namespace f4m_14224f700 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    uint8_t pad30[0x30];
    Object5* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x1a0];
    void* m1a0; // +0x1a0
};

struct Object4
{
    Object6* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};

struct StackObj30
{
    void* m0; // +0x0
    __int64 m8; // +0x8
};

extern unsigned char DAT_142ede080[];
void* AS3_VM_GetClass(void*, void*, void*);
void* AS3_ASVM_constructInstance(void*, void*, void*, int, __int64);
void* Scaleform_RefCountNTSImpl_Release(void*);

void* fl_display_MovieClip_CreateFakeScene(Object* apArg1, Object4* apArg2)
{
    StackObj30 tmp;
    Object2* value = apArg1->m28;
    tmp.m8 = 0x13;
    Object3* value2 = value->m80;
    tmp.m0 = DAT_142ede080;
    void* result = AS3_VM_GetClass(value2, &tmp, value2->m1a0);
    apArg2->m0 = 0;
    AS3_ASVM_constructInstance(value2, apArg2, result, 0, 0);
    void* value7 = apArg1->m60;
    Object6* value8 = apArg2->m0;
    if (apArg1->m60 != 0)
    {
        void* value5 = apArg1->m60;
        void* value6 = apArg2->m0;
        ++apArg1->m60->m8;
        value7 = value5;
        value8 = (Object6*)value6;
    }
    if (value8->m48 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(value8->m48);
    }
    value8->m48 = value7;
    return apArg2;
}
}   // namespace f4m_14224f700

// @f4 0x142250340
// Scaleform::GFx::AS3::Instances::fl_display::Loader::CreateStageObject   as3_obj_display_loader.cpp:246
namespace f4m_142250350 {
struct RefCounted_142255760;

struct Result_142250350;
struct Source_142250350;
struct Worker_142250350;
struct Owner_142250350;

struct Factory_142250350 {
    virtual void unk00_142250350() = 0; 
    virtual void unk08_142250350() = 0; 
    virtual void unk10_142250350() = 0; 
    virtual void unk18_142250350() = 0; 
    virtual void unk20_142250350() = 0; 
    virtual void unk28_142250350() = 0; 
    virtual void unk30_142250350() = 0; 
    virtual void unk38_142250350() = 0; 
    virtual void unk40_142250350() = 0; 
    virtual void unk48_142250350() = 0; 
    virtual void* create_142250350(uint32_t size, int zero) = 0; 
};

struct Accessor_142250350 {
    uint8_t unk00_142250350[0x40]; 
    Factory_142250350* factory; 
    void* parameter; 
};

struct Worker_142250350 {
    uint8_t unk00_142250350[0x10]; 
    Accessor_142250350* accessor; 
};

struct Subsystem_142250350 {
    uint8_t unk00_142250350[0x2d0]; 
    Worker_142250350* worker; 
};

struct Source_142250350 {
    uint8_t unk00_142250350[0x80]; 
    Subsystem_142250350* subsystem; 
};

struct Result_142250350 {
    uint32_t entries[1]; 
    uint8_t unk04_142250350[0x69]; 
    uint8_t selector; 
};

struct Owner_142250350 {
    uint8_t unk00_142250350[0x28]; 
    Source_142250350* source; 
    uint8_t unk30_142250350[0x30]; 
    Result_142250350* cached; 
};

Result_142250350* AS3_AvmLoader_ctor(void* created, Worker_142250350* context, void* parameter, int zero, uint32_t* flags);
void Scaleform_RefCountNTSImpl_Release(RefCounted_142255760*);
void AS3_AvmDisplayObj_AssignAS3Obj(void* target, Owner_142250350* owner);
void* AS3_Traits_GetAppDomain(Source_142250350* source);
void AS3_AvmDisplayObj_SetAppDomain(void* target, void* value);
void AS3_MovieRoot_AddScriptableMovieClip(Worker_142250350* worker, Result_142250350* cached);

Result_142250350* fl_display_Loader_CreateStageObject(Owner_142250350* owner)
{
    if (owner->cached != 0)
        goto done;

    Worker_142250350* worker = owner->source->subsystem->worker;

    void* target;
    Result_142250350* result;

    void* created = worker->accessor->factory->create_142250350(0x160, 0);

    target = 0;
    if (created != 0) {
        uint32_t flags = 0x40000;
        void* parameter = worker->accessor->parameter;
        result = AS3_AvmLoader_ctor(created, worker, parameter, 0, &flags);
    } else {
        result = (Result_142250350*)target;
    }

    Result_142250350* previous = owner->cached;
    if (previous != 0)
        Scaleform_RefCountNTSImpl_Release((RefCounted_142255760*)previous);
    owner->cached = result;

    if (result != 0)
        target = &result->entries[result->selector];

    AS3_AvmDisplayObj_AssignAS3Obj(target, owner);
    AS3_AvmDisplayObj_SetAppDomain(target, AS3_Traits_GetAppDomain(owner->source));
    AS3_MovieRoot_AddScriptableMovieClip(worker, owner->cached);

done:
    return owner->cached;
}
}   // namespace f4m_142250350

// @f4 0x142250430
// Scaleform::GFx::AS3::Instances::fl_display::Shape::CreateStageObject   as3_obj_display_shape.cpp:97
namespace f4m_142250440 {
namespace Scaleform {

class RefCountNTSImpl {
public:
    void Release() const;
};

namespace GFx {

class ResourceId {
public:
    ResourceId(uint32_t id) : Id(id) {}
    ResourceId(const ResourceId& other) : Id(other.Id) {}
    uint32_t Id;
};

struct CharacterCreateInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class DisplayObject : public RefCountNTSImpl {
public:
    uint32_t unk00[0x1b];
    uint8_t unk6c;
    uint8_t AvmObjOffset;
};

class MovieDefImpl {
public:
    CharacterCreateInfo GetCharacterCreateInfo(ResourceId id);
};

class MovieImpl {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    MovieDefImpl* pMainMovieDef;
};

class ASSupport {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual DisplayObject* CreateCharacterInstance(MovieImpl* pmovieImpl, const CharacterCreateInfo& ccinfo, void* pparent, ResourceId rid, uint32_t type) = 0;
};

class ASMovieRootBase {
public:
    uint64_t unk00;
    uint64_t unk08;
    MovieImpl* pMovieImpl;
    ASSupport* pASSupport;
};

namespace AS3 {

class VMAppDomain;
class Traits {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    struct VM {
        uint64_t unk00[0x5a];
        ASMovieRootBase* pMovieRoot;
    };
    VM* pVM;

    VMAppDomain& GetAppDomain() const;
};

namespace Instances {
namespace fl_display {

class DisplayObject {
public:
    virtual GFx::DisplayObject* CreateStageObject();
    uint64_t unk08, unk10, unk18, unk20;
    Traits* pTraits;
    uint64_t unk30, unk38, unk40, unk48, unk50, unk58;
    GFx::DisplayObject* pDispObj;
};

class Shape : public DisplayObject {
protected:
    virtual GFx::DisplayObject* CreateStageObject();
};

} // namespace fl_display
} // namespace Instances

class AvmDisplayObj {
public:
    void AssignAS3Obj(Instances::fl_display::DisplayObject* pas3obj);
    void SetAppDomain(VMAppDomain& appDomain);
};

namespace Instances {
namespace fl_display {

// src: PC_PDB_2019 0x142250440
GFx::DisplayObject* Shape::CreateStageObject() {
    if (!pDispObj) {
        ASMovieRootBase* proot = pTraits->pVM->pMovieRoot;
        CharacterCreateInfo ccinfo = proot->pMovieImpl->pMainMovieDef->GetCharacterCreateInfo(ResourceId(0x10004));
        GFx::DisplayObject* pobj = proot->pASSupport->CreateCharacterInstance(
            proot->pMovieImpl, ccinfo, 0, ResourceId(0x10001), 1);

        if (pDispObj) {
            pDispObj->Release();
        }
        pDispObj = pobj;

        AvmDisplayObj* pavm = reinterpret_cast<AvmDisplayObj*>(pobj);
        if (pobj) {
            pavm = reinterpret_cast<AvmDisplayObj*>(&pobj->unk00[pobj->AvmObjOffset]);
        }
        pavm->AssignAS3Obj(this);
        pavm->SetAppDomain(pTraits->GetAppDomain());
    }
    return pDispObj;
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142250440

// @f4 0x1422506e0
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::CreateStageObject   as3_obj_display_sprite.cpp:381
namespace f4m_1422506f0 {
// src: PC_PDB_2019 0x1422506f0 (function name, local name)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, base classes, virtual
// slots, the header helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, the destructor in slot 0)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void Release() const;
    };

    // src: PDB 1.10.155 (member, the assignment that takes over a reference, operator*, the conversion to a pointer)
    template <class Pointee>
    class Ptr
    {
    public:
        const Ptr& operator=(Pointee& object)
        {
            if (pObject)
                pObject->Release();
            pObject = &object;
            return *this;
        }

        Pointee& operator*() const { return *pObject; }
        operator Pointee*() const { return pObject; }

    private:
        Pointee* pObject;
    };

    // src: PDB 1.10.155 (class); its range is a gap here
    template <class Element, int Id>
    class AllocatorPagedCC
    {
    private:
        uint8_t unknown000[0x8];
    };

    // src: PDB 1.10.155 (base, members, GetSize, At, Back)
    template <class Element, int Shift, int Growth, class Allocation>
    class ArrayPagedBase : public Allocation
    {
    public:
        unsigned __int64 GetSize() const { return Size; }

        const Element& At(unsigned __int64 index) const
        {
            return Pages[index >> Shift][index & ((1 << Shift) - 1)];
        }

        const Element& Back() const { return At(Size - 1); }

    private:
        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        Element** Pages;
    };

    // src: PDB 1.10.155 (base)
    template <class Element, int Shift, int Growth, int Id>
    class ArrayPagedCC : public ArrayPagedBase<Element, Shift, Growth, AllocatorPagedCC<Element, Id> >
    {
    };

    namespace GFx
    {
        class MovieImpl;
        class MovieDefImpl;
        class CharacterDef;
        class Resource;
        class InteractiveObject;

        // src: PDB 1.10.155 (member, constructors)
        class ResourceId
        {
        public:
            // InvalidId (src: PDB 1.10.155)
            ResourceId() { Id = 0x40000; }
            explicit ResourceId(unsigned long id) { Id = id; }
            ResourceId(const ResourceId& source) { Id = source.Id; }

        private:
            unsigned long Id;
        };

        // src: PDB 1.10.155 (enumerator)
        class CharacterDef
        {
        public:
            enum CharacterDefType
            {
                Sprite = 3
            };
        };

        // src: PDB 1.10.155 (members, constructor)
        struct CharacterCreateInfo
        {
            CharacterCreateInfo() : pCharDef(0), pBindDefImpl(0), pResource(0) {}

            CharacterDef* pCharDef;
            MovieDefImpl* pBindDefImpl;
            Resource* pResource;
        };

        // src: PDB 1.10.155 (GetCharacterCreateInfo and its parameter)
        class MovieDefImpl
        {
        public:
            CharacterCreateInfo GetCharacterCreateInfo(ResourceId rid);
        };

        class AvmDisplayObjBase;

        // src: PDB 1.10.155 (base, member, GetAvmObjImpl): the Avm object sits AvmObjOffset 32-bit words into the
        // display object; the range this function does not touch is a gap
        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned long*>(this) + AvmObjOffset);
            }

        private:
            uint8_t unknown010[0x5d];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (the destructor in slot 0, slot 4 CreateCharacterInstance); the other slots are named by
        // their vtable offsets
        class ASSupport
        {
        public:
            virtual ~ASSupport();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual DisplayObjectBase* CreateCharacterInstance(MovieImpl* movie, const CharacterCreateInfo& createInfo,
                                                               InteractiveObject* parent, ResourceId resourceId,
                                                               CharacterDef::CharacterDefType defType) = 0;
        };

        // src: PDB 1.10.155 (members, GetMovieImpl, GetASSupport); the base class's range is a gap here
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }
            ASSupport* GetASSupport() const { return pASSupport; }

        private:
            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
            Ptr<ASSupport> pASSupport;
        };

        // src: PDB 1.10.155 (the destructor in slot 0)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
        };

        namespace AS3
        {
            class VMAppDomain;

            namespace Abc
            {
                // src: PDB 1.10.155 (class)
                class File
                {
                };
            }

            // src: PDB 1.10.155 (member, GetAbcFile); the range this function does not touch is a gap
            class VMAbcFile
            {
            public:
                const Abc::File& GetAbcFile() const { return *File; }

            private:
                uint8_t unknown000[0x98];
                Ptr<Abc::File> File;
            };

            // src: PDB 1.10.155 (member, GetFile); the ranges this function does not touch are gaps
            class CallFrame
            {
            public:
                VMAbcFile& GetFile() const { return *pFile; }

            private:
                uint8_t unknown000[0x28];
                VMAbcFile* pFile;
                uint8_t unknown030[0x58];
            };

            // src: PDB 1.10.155 (slots, member); the slots are named by their vtable offsets
            template <int Id> class RefCountBaseGC;

            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

            private:
                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, operator*)
            template <class Pointee>
            class SPtr
            {
            public:
                Pointee& operator*() const { return *pObject; }

            private:
                mutable Pointee* pObject;
            };

            class VM;

            // src: PDB 1.10.155 (base, member, GetVM, GetAppDomain); the range this function does not touch is a gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }
                VMAppDomain& GetAppDomain() const;

            private:
                uint8_t unknown028[0x58];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (base)
                class Traits : public AS3::Traits
                {
                };
            }

            // src: PDB 1.10.155 (base, member, both GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                const Traits& GetTraits() const { return *pTraits; }
                Traits& GetTraits() { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

            private:
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (base, GetInstanceTraits)
            class Instance : public Object
            {
            public:
                InstanceTraits::Traits& GetInstanceTraits() { return static_cast<InstanceTraits::Traits&>(GetTraits()); }
            };

            // src: PDB 1.10.155 (member, GetCallStack, GetCurrCallFrame); the range this function does not touch is a
            // gap
            class VM
            {
            public:
                typedef ArrayPagedCC<CallFrame, 6, 64, 329> CallStackType;

                const CallStackType& GetCallStack() const { return CallStack; }
                const CallFrame& GetCurrCallFrame() const { return CallStack.Back(); }

            private:
                uint8_t unknown000[0xe8];
                CallStackType CallStack;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (base)
                    class EventDispatcher : public fl::Object
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, member, FindLibarySymbol and its parameters, virtual slot 20); the
                    // slots this function does not call are named by their vtable offsets, the range it does not
                    // touch is a gap
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        virtual void unknown018();
                        virtual void unknown020();
                        virtual void unknown028();
                        virtual void unknownVirtual030();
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
                        virtual void unknown090();
                        virtual void unknown098();
                        virtual GFx::DisplayObject* CreateStageObject();

                        bool FindLibarySymbol(CharacterCreateInfo* pccinfo, MovieDefImpl* pdefImpl) const;

                    protected:
                        uint8_t unknown030[0x30];
                        Ptr<GFx::DisplayObject> pDispObj;
                    };

                    // src: PDB 1.10.155 (base)
                    class InteractiveObject : public DisplayObject
                    {
                    };

                    // src: PDB 1.10.155 (base)
                    class DisplayObjectContainer : public InteractiveObject
                    {
                    };

                    // src: PDB 1.10.155 (base, CreateStageObject)
                    class Sprite : public DisplayObjectContainer
                    {
                    public:
                        virtual GFx::DisplayObject* CreateStageObject();
                    };
                }
            }

            // src: PDB 1.10.155 (base, FindLibrarySymbolInAllABCs and its parameters)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                bool FindLibrarySymbolInAllABCs(const Instances::fl_display::DisplayObject* dobj,
                                                CharacterCreateInfo* pccinfo);
            };

            // src: PDB 1.10.155 (base, member, the nested AbcFileWithMovieDef, GetMovieRoot, GetResourceMovieDef and
            // its parameter); the base class's range is a gap here
            class ASVM : public VM
            {
            public:
                // src: PDB 1.10.155 (base, member); the base class's range is a gap here
                class AbcFileWithMovieDef : public Abc::File
                {
                public:
                    uint8_t unknown000[0x170];
                    Ptr<MovieDefImpl> pDefImpl;
                };

                MovieRoot* GetMovieRoot() const { return pMovieRoot; }
                MovieDefImpl* GetResourceMovieDef(Instances::fl::Object* instance) const;

            private:
                uint8_t unknown110[0x1c0];
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (base, AssignAS3Obj, SetAppDomain and their parameters)
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                void AssignAS3Obj(Instances::fl_display::DisplayObject* pas3obj);
                void SetAppDomain(VMAppDomain& appDomain);
            };

            // src: PDB 1.10.155 (ToAvmDisplayObj and its parameter)
            inline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* po)
            {
                if (!po)
                    return 0;
                return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
            }

            namespace Instances
            {
                namespace fl_display
                {
                    // The display object of this sprite, created on first use: the library symbol linked to its
                    // class, from its movie or from any movie's code, or else an empty movie clip bound to the movie
                    // of the code now running. It is then tied to this sprite and its application domain.
                    GFx::DisplayObject* Sprite::CreateStageObject()
                    {
                        if (!pDispObj)
                        {
                            ASVM& vm = static_cast<ASVM&>(GetVM());
                            MovieRoot* root = vm.GetMovieRoot();

                            MovieDefImpl* movieDef = vm.GetResourceMovieDef(this);

                            if (movieDef)
                            {
                                CharacterCreateInfo ccinfo;
                                ccinfo.pCharDef = 0;

                                FindLibarySymbol(&ccinfo, movieDef);

                                if (!ccinfo.pCharDef)
                                {
                                    if (!root->FindLibrarySymbolInAllABCs(this, &ccinfo))
                                    {
                                        // the empty movie clip's internal character id
                                        ccinfo = movieDef->GetCharacterCreateInfo(ResourceId(0x10001));
                                        if (GetVM().GetCallStack().GetSize() > 0)
                                        {
                                            const VMAbcFile& file = GetVM().GetCurrCallFrame().GetFile();
                                            ccinfo.pBindDefImpl = static_cast<const ASVM::AbcFileWithMovieDef&>(
                                                file.GetAbcFile()).pDefImpl;
                                        }
                                        else
                                        {
                                            ccinfo.pBindDefImpl = movieDef;
                                        }
                                    }
                                }

                                pDispObj = *static_cast<GFx::DisplayObject*>(root->GetASSupport()->CreateCharacterInstance(
                                    root->GetMovieImpl(), ccinfo, 0, ResourceId(), CharacterDef::Sprite));
                                AvmDisplayObj* avmObject = ToAvmDisplayObj(pDispObj);
                                avmObject->AssignAS3Obj(this);
                                avmObject->SetAppDomain(GetInstanceTraits().GetAppDomain());
                            }
                        }
                        return pDispObj;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422506f0

// @f4 0x142250a50
// Scaleform::GFx::AS3::Instances::fl_display::ExecuteCompleteEventCFunc   as3_obj_display_loader.cpp:276
namespace f4m_142250a60 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {
class URLLoader_1422509b0 { public: void ExecuteCompleteEvent(); };
}}}}}
struct LoaderContext { unsigned char unknown[0x78]; Scaleform::GFx::AS3::Instances::fl_net::URLLoader_1422509b0* loader; };
struct LoaderTask { unsigned char unknown[0x18]; LoaderContext* context; };

void Instances_fl_display_ExecuteCompleteEventCFunc(LoaderTask* task)
{
    if (task->context->loader)
        task->context->loader->ExecuteCompleteEvent();
}
}   // namespace f4m_142250a60

// @f4 0x142250ca0
// Scaleform::GFx::AS3::Instances::fl_display::ExecuteInitEventCFunc   as3_obj_display_loader.cpp:296
namespace f4m_142250cb0 {
namespace Scaleform {
namespace GFx {

class DisplayObject;

namespace AS3 {
namespace Instances {
namespace fl_display {

class LoaderInfo {
public:
    void ExecuteInitEvent(DisplayObject* obj);
};

struct CallbackObject {
    virtual void vfunc0() = 0;
    virtual void vfunc1() = 0;
    virtual void Invoke() = 0;
};

struct LoaderHost {
    char pad_00[0x78];
    LoaderInfo* loaderInfo;
};

struct ActionEntry {
    char pad_00[0x10];
    DisplayObject* displayObj;
    LoaderHost* host;
    char pad_20[0x40];
    CallbackObject* callback;
};

// src: PC_PDB_2019 0x142250cb0
void ExecuteInitEventCFunc(ActionEntry* ae) {
    LoaderInfo* loaderInfo = ae->host->loaderInfo;
    if (loaderInfo) {
        loaderInfo->ExecuteInitEvent(ae->displayObj);
    }
    if (ae->callback) {
        ae->callback->Invoke();
    }
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142250cb0

// @f4 0x142251090
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::ForEachChild_GC   as3_obj_display_displayobjectcontainer.cpp:497
namespace f4m_1422510a0 {
// src: PC_PDB_2019 0x1422510a0

namespace Scaleform
{
    namespace GFx
    {
        class DisplayObjectBase;
        class DisplayObjContainer;

        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC;

            template <int Stat>
            class RefCountCollector
            {
            public:
                char          m_pad00[0x94];    // +0x00
                unsigned char Flags;            // +0x94
            };

            enum
            {
                CollectorFlag_SkipChildren = 4
            };

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                static void ReleaseCall(RefCountCollector<Stat>* prcc,
                    const RefCountBaseGC<Stat>** ppobj);
            };

            typedef void (*ForEachChildFn)(RefCountCollector<328>*,
                const RefCountBaseGC<328>**);

            namespace Instances
            {
                namespace fl_events
                {
                    class EventDispatcher
                    {
                    protected:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            ForEachChildFn pfnForEach) const;

                    private:
                        char m_padEvent[0x50];  // +0x08
                    };

                    typedef ForEachChildFn ForEachChildFnAlias;
                }
            }

            namespace Instances
            {
                namespace fl_display
                {
                    class DisplayObjectContainer : public fl_events::EventDispatcher
                    {
                    protected:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            ForEachChildFn pfnForEach) const;

                    private:
                        const RefCountBaseGC<328>* m_pChild58;      // +0x58
                        GFx::DisplayObjContainer*  m_pContainer60;  // +0x60
                        char                       m_pad68[0x08];   // +0x68
                        const RefCountBaseGC<328>* m_pChild70;      // +0x70
                    };
                }
            }
        }

        // The player side object an AS3 display object stands for.
        class DisplayObjectBase
        {
        public:
            // The slot in which this object is registered while it takes part
            // in collection.
            const AS3::RefCountBaseGC<328>** GetGCRef() const
            {
                return (const AS3::RefCountBaseGC<328>**)
                    ((const unsigned int*)this + 2 + (unsigned int)m_gcRefIndex);
            }

            char          m_pad00[0x6b];    // +0x00
            unsigned char m_bCollectable;   // +0x6b
            char          m_pad6c;          // +0x6c
            unsigned char m_gcRefIndex;     // +0x6d
        };

        // The container that holds the child display objects.
        class DisplayObjContainer
        {
        public:
            DisplayObjectBase* GetChildAt(unsigned int index) const;

            unsigned int GetNumChildren() const
            {
                return m_numChildren;
            }

            char         m_pad00[0xe0];     // +0x00
            unsigned int m_numChildren;     // +0xe0
        };
    }
}

extern "C" const char AS3_RefCountBaseGC_DisableCall[];

// Hands the object references this container owns to the collector, after the
// references of the base class, and then walks the child display objects.
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    Scaleform::GFx::AS3::ForEachChildFn pfnForEach) const
{
    typedef Scaleform::GFx::AS3::ForEachChildFn ForEachChildFn;

    fl_events::EventDispatcher::ForEachChild_GC(prcc, pfnForEach);

    if (m_pChild58)
        pfnForEach(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild58);

    if (m_pChild70)
        pfnForEach(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild70);

    Scaleform::GFx::DisplayObjContainer* pcontainer = m_pContainer60;
    if (!pcontainer)
        return;

    unsigned int count = pcontainer->GetNumChildren();
    for (unsigned int i = 0; i < count; ++i)
    {
        Scaleform::GFx::DisplayObjectBase* pchild = pcontainer->GetChildAt(i);

        // Only the children that take part in collection carry a slot.
        Scaleform::GFx::DisplayObjectBase* ptarget =
            (pchild->m_bCollectable & 1) ? pchild : 0;
        if (!ptarget)
            continue;

        const Scaleform::GFx::AS3::RefCountBaseGC<328>** pslot = ptarget->GetGCRef();
        if (!pslot)
            continue;

        if ((prcc->Flags & Scaleform::GFx::AS3::CollectorFlag_SkipChildren) != 0 ||
            (pfnForEach != (ForEachChildFn)(const void*)AS3_RefCountBaseGC_DisableCall &&
             pfnForEach != Scaleform::GFx::AS3::RefCountBaseGC<328>::ReleaseCall))
        {
            if (*pslot)
                pfnForEach(prcc, pslot);
        }
    }
}
}   // namespace f4m_1422510a0

// @f4 0x142251170
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::ForEachChild_GC   as3_obj_display_movieclip.cpp:897
namespace f4m_142251180 {
// src: PC_PDB_2019 0x142251180
namespace Scaleform { namespace GFx { namespace AS3 {

template <int Stat> class RefCountBaseGC;
template <int Stat> class RefCountCollector;

class Value
{
public:
    enum KindType { kNamespace = 10 };
    unsigned int Flags;
    char pad04[4];
    void* Bonus;
    char value[0x18];
    KindType GetKind() const { return (KindType)(Flags & 0x1f); }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    bool IsGarbageCollectable() const { return GetKind() > kNamespace && !IsWeakRef(); }
};

void ForEachChild_GC_Internal(RefCountCollector<328>* prcc, const Value& v, void (*op)(RefCountCollector<328>*, const RefCountBaseGC<328>**));

namespace Instances { namespace fl_display {

class MovieClip
{
public:
    class FrameScript
    {
    public:
        void* pData;
        unsigned short Count;      // +0x08
        unsigned short BitCount;   // +0x0a

        const Value* GetValues() const { return (const Value*)((char*)pData + ((BitCount + 31) / 32) * 4); }
        void ForEachChild_GC(RefCountCollector<328>* prcc, void (*op)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;
    };
};

void MovieClip::FrameScript::ForEachChild_GC(RefCountCollector<328>* prcc, void (*op)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const
{
    if (pData)
    {
        const Value* values = GetValues();
        for (unsigned int i = 0; i < Count; ++i)
        {
            const Value& v = values[i];
            if (v.IsGarbageCollectable())
                ForEachChild_GC_Internal(prcc, v, op);
        }
    }
}

} }
} } }
}   // namespace f4m_142251180

// @f4 0x142251520
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Get   as3_obj_display_movieclip.cpp:866
namespace f4m_142251530 {
// src: PC_PDB_2019 0x142251530 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (LowerBoundSized)
        // the first position in a sorted run whose element is not less than the key
        template <class Items, class Key>
        unsigned __int64 LowerBoundSized(const Items& items, unsigned __int64 count, const Key& key)
        {
            __int64 first = 0;
            __int64 remaining = count;
            while (remaining > 0)
            {
                __int64 half = remaining >> 1;
                __int64 middle = first + half;
                if (items[middle] < key)
                {
                    first = middle + 1;
                    remaining = remaining - half - 1;
                }
                else
                {
                    remaining = half;
                }
            }
            return first;
        }
    }

    namespace GFx
    {
        namespace AS3
        {
            class WeakProxy;

            // src: PDB 1.10.155 (members, unions, copy constructor, destructor, kind helpers, reference helpers, GetUndefined)
            class Value
            {
            public:
                enum KindType
                {
                    kClassTraits = 9
                };

                union Extra
                {
                    WeakProxy* pWeakProxy;
                    uint8_t unknown000[0x8];
                };

                // the value slot is two 8-byte halves
                struct VStruct
                {
                    uint64_t unknown000;
                    uint64_t unknown008;
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                    {
                        other.AddRef();
                    }
                }
                ~Value() { Release(); }

                static const Value& GetUndefined();

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            AS3_Value_ReleaseInternal();
                        }
                    }
                }

                void AS3_Value_ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void AddRef() const
                {
                    if (IsWeakRef())
                    {
                        AddRefWeakRef();
                    }
                    else
                    {
                        AddRefInternal();
                    }
                }

                void AddRefWeakRef() const;
                void AddRefInternal() const;
                void ReleaseWeakRef();
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (nested FrameScript with members, GetDescs, Get; Descr with members, constructor, operator<)
                    class MovieClip
                    {
                    public:
                        class FrameScript
                        {
                        public:
                            struct Descr
                            {
                                Descr(unsigned int frame, const Value& method) : Method(method), Frame(frame) {}

                                bool operator<(const Descr& other) const { return Frame < other.Frame; }

                                Value Method;
                                unsigned int Frame;
                            };

                            // the descriptors follow the frame bit set, which is padded to whole 32-bit words
                            Descr* GetDescs() const { return reinterpret_cast<Descr*>(pData + (FrameCnt + 31) / 32 * 4); }

                            const Descr* Get(unsigned int frameNum);

                            unsigned char* pData;
                            unsigned short DescrCnt;
                            unsigned short FrameCnt;
                        };
                    };

                    const MovieClip::FrameScript::Descr* MovieClip::FrameScript::Get(unsigned int frameNum)
                    {
                        // one bit per frame says whether the frame has a script; the scripts are sorted by frame
                        if (frameNum < FrameCnt && (pData[frameNum >> 3] & (1 << (frameNum & 7))))
                        {
                            const Descr* descs = GetDescs();
                            unsigned __int64 index = Alg::LowerBoundSized(descs, DescrCnt, Descr(frameNum, Value::GetUndefined()));
                            if (descs[index].Frame == frameNum)
                            {
                                return &descs[index];
                            }
                        }
                        return 0;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142251530

// @f4 0x1422517f0
// Scaleform::GFx::AS3::Classes::fl_display::BlendMode::GetBlendMode   as3_obj_display_blendmode.cpp:55
namespace f4m_142251800 {
// src: blend mode name strings
int GetBlendMode(const char*** self)
{
    const char* name = **self;
    int mode = 0;
    if (strcmp(name, "normal") == 0)
        mode = 1;
    else if (strcmp(name, "add") == 0)
        mode = 8;
    else if (strcmp(name, "alpha") == 0)
        mode = 11;
    else if (strcmp(name, "multiply") == 0)
        mode = 3;
    else if (strcmp(name, "subtract") == 0)
        mode = 9;
    else if (strcmp(name, "layer") == 0)
        mode = 2;
    else if (strcmp(name, "screen") == 0)
        mode = 4;
    else if (strcmp(name, "lighten") == 0)
        mode = 5;
    else if (strcmp(name, "darken") == 0)
        mode = 6;
    else if (strcmp(name, "difference") == 0)
        mode = 7;
    else if (strcmp(name, "invert") == 0)
        mode = 10;
    else if (strcmp(name, "erase") == 0)
        mode = 12;
    else if (strcmp(name, "overlay") == 0)
        mode = 13;
    else if (strcmp(name, "hardlight") == 0)
        mode = 14;
    return mode;
}
}   // namespace f4m_142251800

// @f4 0x142252b40
// Scaleform::GFx::AS3::IsSprite   as3_object.h:464
namespace f4m_142252b50 {
bool GFx_AS3_IsSprite(uint32_t value)
{
    return value - 0x19 <= 1;
}
}   // namespace f4m_142252b50

// @f4 0x1422540f0
// Scaleform::GFx::AS3::Instances::fl_display::Loader::QueueCompleteEvent   as3_obj_display_loader.cpp:283
namespace f4m_142254100 {
extern uint8_t Instances_fl_display_ExecuteCompleteEventCFunc_2;

namespace Scaleform
{

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void Release() const;

    int32_t RefCount;
};

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void Release();
};

template <class T>
class Ptr
{
public:
    T* pObject;

    Ptr& operator=(T* p)
    {
        if (p)
            ++p->RefCount;
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }

    void Clear()
    {
        if (pObject)
            pObject->Release();
        pObject = 0;
    }
};

namespace GFx
{
namespace AS3
{

class Value
{
private:
    void ReleaseWeakRef();
    void ReleaseInternal();

public:
    uint32_t Flags;
    uint32_t Unk04;
    uint64_t Unk08;
    uint64_t Unk10;
    uint64_t Unk18;

    void SetUndefined()
    {
        uint32_t f = Flags;
        if (static_cast<int>(f & 0x1f) > 9)
        {
            if (static_cast<uint8_t>(f >> 9) & 1)
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
        Flags &= ~0x1fu;
    }
};

namespace Instances
{
namespace fl_display
{

class DisplayObject;
class LoaderInfo;

}
}

template <class T>
class SPtr
{
public:
    T* pObject;

    SPtr& SetPtr(T* p);
};

class MovieRoot
{
public:
    enum ActionLevel
    {
        AL_Frame = 6
    };

    struct ActionEntry
    {
        uint64_t Unk00;
        uint32_t Type;
        uint32_t Unk0c;
        Ptr<RefCountNTSImpl> pCharacter;
        SPtr<Instances::fl_display::DisplayObject> pAS3Obj;
        uint64_t Unk20;
        uint64_t Unk28;
        uint64_t Unk30;
        Value Function;
        void* pCFunction;
        Ptr<RefCountVImpl> pEvent;
    };

    struct ActionQueueType
    {
        ActionEntry* InsertEntry(ActionLevel level);
    };

    uint8_t Unk00[0x88];
    ActionQueueType ActionQueue;
};

struct VM
{
    uint8_t Unk00[0x2d0];
    MovieRoot* pMovieRoot;
};

struct Traits
{
    uint8_t Unk00[0x80];
    VM* pVM;
};

namespace Instances
{
namespace fl_display
{

class DisplayObject
{
public:
    uint8_t Unk00[0x28];
    Traits* pTraits;
    uint8_t Unk30[0x30];
    RefCountNTSImpl* pDispObj;
    uint8_t Unk68[0x10];
};

class DisplayObjectContainer : public DisplayObject
{
};

class Loader : public DisplayObjectContainer
{
public:
    SPtr<LoaderInfo> pContentLoaderInfo;

    void QueueCompleteEvent();
};

// src: PC_PDB_2019 0x142254100
void Loader::QueueCompleteEvent()
{
    if (pContentLoaderInfo.pObject)
    {
        MovieRoot::ActionEntry* pEntry = pTraits->pVM->pMovieRoot->ActionQueue.InsertEntry(MovieRoot::AL_Frame);
        if (pEntry)
        {
            RefCountNTSImpl* pChar = pDispObj;
            pEntry->Type = 3;
            pEntry->pCharacter = pChar;
            pEntry->pAS3Obj.SetPtr(this);
            pEntry->pCFunction = &Instances_fl_display_ExecuteCompleteEventCFunc_2;
            pEntry->Function.SetUndefined();
            pEntry->pEvent.Clear();
        }
    }
}

}
}
}
}
}
}   // namespace f4m_142254100

// @f4 0x142254b10
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Resize   as3_obj_vec_vectorbase.h:402
namespace f4m_142254b20 {
struct Array_142254b20 {
    uint32_t* data;
    uint64_t count;
};

struct Object_142254b20 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Array_142254b20 array;
};

uint8_t* AS3_ArrayBase_CheckFixed(Object_142254b20* object, uint8_t* local, uint64_t count);
void Scaleform_ArrayDataDH_Resize(Array_142254b20* array, uint64_t count);

bool* AS3_VectorBase_Resize(Object_142254b20* object, bool* result, uint64_t count)
{
    uint8_t local;
    uint8_t* status = AS3_ArrayBase_CheckFixed(object, &local, count);
    if (*status != 0)
    {
        uint64_t oldCount = object->array.count;
        Scaleform_ArrayDataDH_Resize(&object->array, count);
        for (uint64_t index = oldCount; index < count; ++index)
            object->array.data[index] = 0;
        *result = true;
    }
    else
    {
        *result = false;
    }
    return result;
}
}   // namespace f4m_142254b20

// @f4 0x142255050
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Set   as3_obj_vec_vectorbase.h:422
namespace f4m_142255060 {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    unsigned char reserved[0x18];
    unsigned long RefCount;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult() {}
    CheckResult(bool value) : Result(value) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}

    bool Result;
};

// Q14: Reserve pointer-sized storage for a returned check result.
struct CheckResultBuffer
{
    CheckResult result;
    unsigned char storage[7];
};

struct Value
{
    union Extra
    {
        void* pWeakProxy;
    };

    union FirstValue
    {
        bool VBool;
        int VInt;
        unsigned int VUInt;
        void* pointer;
    };

    union SecondValue
    {
        void* pTraits;
    };

    struct ValueStruct
    {
        FirstValue _1;
        SecondValue _2;
    };

    union ValueUnion
    {
        ValueStruct VS;
        unsigned __int64 words[2];
    };

    unsigned long Flags;
    unsigned long reserved;
    Extra Bonus;
    ValueUnion value;

    Value() : Flags(0) { Bonus.pWeakProxy = nullptr; }
    inline ~Value();
};

namespace ClassTraits {
struct Traits {};
}

class VM
{
public:
    struct Error
    {
        unsigned __int64 reserved;
        struct MessageType
        {
            GFx::ASStringNode* pNode;
        } Message;
    };
};

struct ArrayBase
{
    void* reserved;
    bool Fixed;
    unsigned char padding[7];
    VM* VMRef;
};

struct ArrayData
{
    unsigned long* Data;
    unsigned __int64 Size;
    unsigned __int64 allocatedSize;
    unsigned __int64 reserved;
};

struct Array
{
    ArrayData Data;
};

template <typename Element>
class VectorBase;

template <>
class VectorBase<unsigned long> : public ArrayBase
{
public:
    Array ValueA;

    CheckResult Set(unsigned long ind, const Value& v, const ClassTraits::Traits& tr);
};

}}
}

extern "C" {
Scaleform::GFx::AS3::VM::Error* VM_Error_ctor(Scaleform::GFx::AS3::VM::Error* error, int code, Scaleform::GFx::AS3::VM* vm);
void AS3_VM_ThrowRangeError(Scaleform::GFx::AS3::VM* vm, Scaleform::GFx::AS3::VM::Error* error);
void GFx_ASStringNode_ReleaseNode(Scaleform::GFx::ASStringNode* node);
void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* value);
void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* value);
void Scaleform_ArrayDataDH_Resize(Scaleform::GFx::AS3::ArrayData* data, unsigned long size);
Scaleform::GFx::AS3::CheckResult* AS3_ArrayBase_CheckFixed(Scaleform::GFx::AS3::ArrayBase* array, Scaleform::GFx::AS3::CheckResult* result);
Scaleform::GFx::AS3::CheckResult* AS3_ArrayBase_CheckCoerce(Scaleform::GFx::AS3::ArrayBase* array, Scaleform::GFx::AS3::CheckResult* result, const Scaleform::GFx::AS3::ClassTraits::Traits* traits, const Scaleform::GFx::AS3::Value* value, Scaleform::GFx::AS3::Value* converted);
}

inline Scaleform::GFx::AS3::Value::~Value()
{
    // Q14: Preserve the signed value-kind and shifted weak-reference tests.
    if (static_cast<int>(Flags & 0x1F) > 9)
    {
        unsigned char weakFlags = static_cast<unsigned char>(Flags >> 9);
        if (weakFlags & 1)
            AS3_Value_ReleaseWeakRef(this);
        else
            AS3_Value_ReleaseInternal(this);
    }
}

// src: PC_PDB_2019 0x142255060
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<unsigned long>::Set(
    unsigned long ind,
    const Scaleform::GFx::AS3::Value& v,
    const Scaleform::GFx::AS3::ClassTraits::Traits& tr)
{
    using namespace Scaleform::GFx::AS3;

    unsigned long elementIndex = ind;
    VM::Error error;
    if (Fixed && elementIndex >= static_cast<unsigned long>(ValueA.Data.Size))
    {
        VM* vm = VMRef;
        VM::Error* errorResult = VM_Error_ctor(&error, 1125, vm);
        AS3_VM_ThrowRangeError(vm, errorResult);
        ASStringNode* messageNode = error.Message.pNode;
        if (--messageNode->RefCount == 0)
            GFx_ASStringNode_ReleaseNode(messageNode);
        return false;
    }

    {
        unsigned long size = static_cast<unsigned long>(ValueA.Data.Size);
        if (static_cast<unsigned long>(elementIndex) > size)
        {
            VM* vm = VMRef;
            VM::Error* errorResult = VM_Error_ctor(&error, 1125, vm);
            AS3_VM_ThrowRangeError(vm, errorResult);
            ASStringNode* messageNode = error.Message.pNode;
            if (--messageNode->RefCount == 0)
                GFx_ASStringNode_ReleaseNode(messageNode);
            return false;
        }

        CheckResultBuffer checkResult;
        if (static_cast<unsigned long>(elementIndex) == size)
        {
            unsigned __int64 newSize = elementIndex + 1;
            if (AS3_ArrayBase_CheckFixed(this, &checkResult.result)->Result)
            {
                unsigned __int64 currentSize = ValueA.Data.Size;
                Scaleform_ArrayDataDH_Resize(&ValueA.Data, static_cast<unsigned long>(newSize));
                for (; currentSize < newSize; ValueA.Data.Data[currentSize - 1] = 0)
                    ++currentSize;
            }
            else
            {
                return false;
            }
        }

        Value converted;
        if (!AS3_ArrayBase_CheckCoerce(this, &checkResult.result, &tr, &v, &converted)->Result)
        {
            return false;
        }
        ValueA.Data.Data[elementIndex] = converted.value.VS._1.VInt;
        return true;
    }
}
}   // namespace f4m_142255060

// @f4 0x142255890
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::SetAppDomain   as3_obj_display_loaderinfo.cpp:410
namespace f4m_1422558a0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
class RefCountBaseGC
{
public:
    uint32_t RefCount;
    char pad[0x20 - 4];
    uint32_t refCountFlags;             // 0x20
    void Release() const throw()
    {
        uint32_t c = refCountFlags;
        if (c & 0x3FFFFF)
        {
            const_cast<RefCountBaseGC*>(this)->refCountFlags = c - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const throw();
};

class VM;
template <class T> class SPtr;

class VMAppDomain : public RefCountBaseGC<328>
{
public:
    char pad2[0x40 - 0x24];
    SPtr<VMAppDomain> AddNewChild(VM& vm) throw();
};

template <class T>
class SPtr
{
public:
    SPtr() throw() : pObject(0) {}
    ~SPtr() throw()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }
    SPtr& operator=(const SPtr& other) throw();
    SPtr& SetPtr(T* p) throw();
    T* pObject;
};

class VM
{
public:
    VMAppDomain& GetFrameAppDomain() const throw();
};


namespace Instances {
namespace fl_system {
class ApplicationDomain
{
public:
    char pad[0x40];
    SPtr<VMAppDomain> VMDomain;
};
}
namespace fl_display {

struct VMHolder { char pad[0x80]; VM* pVM; };

class LoaderInfo
{
public:
    char pad[0x28];
    VMHolder* pHolder;
    char pad2[0x70 - 0x30];
    SPtr<VMAppDomain> AppDomain;
    void SetAppDomain(fl_system::ApplicationDomain* appDomain) throw();
};

// src: PC_PDB_2019 0x1422558a0
void LoaderInfo::SetAppDomain(fl_system::ApplicationDomain* appDomain) throw()
{
    if (appDomain)
    {
        AppDomain.SetPtr(appDomain->VMDomain.pObject);
    }
    else
    {
        VM& vm = *pHolder->pVM;
        AppDomain = vm.GetFrameAppDomain().AddNewChild(vm);
    }
}
}
}
}
}
}
}   // namespace f4m_1422558a0

// @f4 0x142255a10
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::SetLoaderInfo   as3_obj_display_displayobject.cpp:1197
namespace f4m_142255a20 {
extern void AS3_RefCountBaseGC_ReleaseInternal(uint64_t);
extern void AS3_SPtr_SetPtr_3(uint64_t);

void fl_display_DisplayObject_SetLoaderInfo_2(uint64_t argument1)
{
  if (argument1 != 0) {
    *(uint32_t *)(argument1 + 0x20) = *(int *)(argument1 + 0x20) + 1U & 0x8fbfffff;
  }
  AS3_SPtr_SetPtr_3((uint64_t)(argument1 + 0x58));
  if (((argument1 == 0) || ((argument1 & 1) != 0)) || ((*(uint32_t *)(argument1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(argument1 + 0x20) = *(uint32_t *)(argument1 + 0x20) - 1;
  AS3_RefCountBaseGC_ReleaseInternal((uint64_t)(argument1));
  return;
}
}   // namespace f4m_142255a20

// @f4 0x142256260
// Scaleform::GFx::AS3::Instances::fl_display::Bitmap::String2PixelSnapping   as3_obj_display_bitmap.cpp:254
namespace f4m_142256270 {
struct Local_142257e00;
struct RefCounted_142257e00;

struct Object_142256270 {
    uint64_t unk00;       
    uint64_t unk08;       
    uint64_t unk10;       
    uint32_t refCount;    
};

struct LookupResult_142256270 {
    void* unk00;                      
    Object_142256270* ptr;  
};

struct ConfigNode_142256270 {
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
    void* unk80;     
};

struct Owner_142256270 {
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    ConfigNode_142256270* unk28;    
};
void* VM_Error_ctor(Local_142257e00*,int,void*);
void AS3_VM_ThrowArgumentError(void* table, void* value);
void GFx_ASStringNode_ReleaseNode(RefCounted_142257e00*);

int fl_display_Bitmap_String2PixelSnapping(Owner_142256270* owner, const char* value)
{
    if (strcmp(value, "never") == 0)
        return 0;
    if (strcmp(value, "always") == 0)
        return 1;
    if (strcmp(value, "auto") == 0)
        return 2;

    LookupResult_142256270 result;
    ConfigNode_142256270* node = owner->unk28;
    void* table = node->unk80;
    void* found = VM_Error_ctor((Local_142257e00*)&result, 0x7d8, table);
    AS3_VM_ThrowArgumentError(table, found);
    Object_142256270* object = result.ptr;
    if (--object->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_142257e00*)object);
    return 0;
}
}   // namespace f4m_142256270

// @f4 0x1422563a0
// Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo::VerifyAppDomain   as3_obj_display_loaderinfo.cpp:422
namespace f4m_1422563b0 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class VMAppDomain
			{
			public:
				bool IsEmpty() const;
			};

			class VM
			{
			public:
				bool RemoveAppDomain(VMAppDomain& appDomain);
			};

			struct Traits
			{
				uint8_t unk00[0x80];
				VM* pVM;  // 80
			};

			namespace Instances
			{
				namespace fl_display
				{
					class LoaderInfo
					{
					public:
						void VerifyAppDomain();
						VM& GetVM() const { return *pTraits->pVM; }

						uint8_t unk00[0x28];
						Traits* pTraits;          // 28
						uint8_t unk30[0x40];
						VMAppDomain* pAppDomain;  // 70
					};

					// src: PC_PDB_2019 0x1422563b0
					void LoaderInfo::VerifyAppDomain()
					{
						if (pAppDomain->IsEmpty())
							GetVM().RemoveAppDomain(*pAppDomain);
					}
				}
			}
		}
	}
}
}   // namespace f4m_1422563b0

// @f4 0x1422563f0
// Scaleform::GFx::AS3::AS3ByteArray_DIPixelProvider::WriteNextPixel   as3_obj_display_bitmapdata.cpp:57
namespace f4m_142256400 {
extern uint64_t AS3_Value_GetUndefined(void);
extern void fl_utils_ByteArray_writeUnsignedInt(uint64_t, uint64_t, uint64_t);

void AS3_AS3ByteArray_DIPixelProvider_WriteNextPixel(int64_t argument1,uint32_t argument2)
{
  uint64_t value1;
  uint64_t value2;

  value1 = *(uint64_t *)(argument1 + 8);
  value2 = AS3_Value_GetUndefined();
  fl_utils_ByteArray_writeUnsignedInt((uint64_t)(value1), (uint64_t)(value2), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_142256400

// @f4 0x142256870
// Scaleform::GFx::AS3::Instances::fl_display::Stage::addEventListener   as3_obj_display_stage.cpp:538
namespace f4m_142256880 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    uint8_t pad30[0x30];
    Object6* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x2d0];
    Object4* m2d0; // +0x2d0
};

struct Object4
{
    uint8_t pad0[0x2d0];
    void* m2d0; // +0x2d0
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    uint8_t pad0[0x128];
    int m128; // +0x128
};

void fl_events_EventDispatcher_addEventListener(void*, void*, void*, void*, unsigned char, int, unsigned char);

void fl_display_Stage_addEventListener(Object* apArg1, void* apArg2, Object5* apArg3, void* apArg4, unsigned char apArg5, int apArg6, unsigned char apArg7)
{
    fl_events_EventDispatcher_addEventListener(apArg1, apArg2, apArg3, apArg4, apArg5, apArg6, apArg7);
    if (apArg3->m0 == apArg1->m28->m80->m2d0->m2d0)
    {
        ++apArg1->m60->m128;
    }
}
}   // namespace f4m_142256880

// @f4 0x142257490
// Scaleform::GFx::AS3::Instances::fl_display::Bitmap::bitmapDataSet   as3_obj_display_bitmap.cpp:67
namespace f4m_1422574a0 {
struct SubObject_1422574a0 {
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
    void* unk60;
    uint64_t unk68;
    void* unk70;
};

void AS3_SPtr_SetPtr_15(void* target, void* arg);
void AS3_AvmBitmap_SetResourceMovieDef(void* a, void* b);
void AS3_AvmBitmap_RecreateRenderNode(void* p);

void fl_display_Bitmap_bitmapDataSet(SubObject_1422574a0* obj, void* unused, void* arg)
{
    AS3_SPtr_SetPtr_15((char*)obj + 0x70, arg);

    void* p60 = obj->unk60;
    if (p60) {
        void* p70 = obj->unk70;
        if (p70)
            p70 = *(void**)((char*)p70 + 0x50);
        AS3_AvmBitmap_SetResourceMovieDef(p60, p70);
    }

    void* p60b = obj->unk60;
    if (p60b)
        AS3_AvmBitmap_RecreateRenderNode(p60b);
}
}   // namespace f4m_1422574a0

// @f4 0x1422574e0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::blendModeGet   as3_obj_display_displayobject.cpp:220
namespace f4m_1422574f0 {
namespace Scaleform
{

typedef unsigned __int64 UPInt;
typedef unsigned int     UInt32;
typedef int              SInt32;

namespace GFx
{

struct ASStringNode;
class ASStringManager;

// One buffer of the interned string table: the node's own bookkeeping comes
// first, its reference count sits at 0x18.
struct ASStringNode
{
    char   Pad00[0x18];
    SInt32 RefCount;        // 18

    void ReleaseNode();
};

// The interned string table: hands out the node that holds a constant string's
// bytes, and keeps a reference on it.
class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* pstr, UPInt size, unsigned long flags);
};

class ASStringNodeHolder
{
public:
    ASStringNode* pNode;    // 00
};

// A counted string: the node it points at is released once its last user lets go.
class ASConstString : public ASStringNodeHolder
{
};

class ASString : public ASConstString
{
public:
    // Points str at the node of the constant bytes: the table's reference and the
    // string's own are taken before the previous node is let go.
    __forceinline static void SetConstString(ASString& str, ASStringManager* pmgr,
                                             const char* text, UPInt size)
    {
        ASStringNode* pnode = pmgr->CreateConstStringNode(text, size, 0);
        pnode->RefCount += 2;
        ASStringNode* pold = str.pNode;
        if (--pold->RefCount == 0)
            pold->ReleaseNode();
        str.pNode = pnode;
        if (--pnode->RefCount == 0)
            pnode->ReleaseNode();
    }
};

template<class T>
class Ptr
{
public:
    T* pObject;             // 00

    T* operator->() const { return pObject; }
};

// The display object a movie character draws: the virtual table is the one the
// AS side reads the mode through.
class DisplayObject
{
public:
    enum BlendModeType
    {
        Blend_None = 0,
        Blend_Normal,
        Blend_Layer,
        Blend_Multiply,
        Blend_Screen,
        Blend_Lighten,
        Blend_Darken,
        Blend_Difference,
        Blend_Add,
        Blend_Subtract,
        Blend_Invert,
        Blend_Alpha,
        Blend_Erase,
        Blend_Overlay,
        Blend_HardLight
    };

    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void vf20(); virtual void vf28(); virtual void vf30(); virtual void vf38();
    virtual void vf40(); virtual void vf48(); virtual void vf50(); virtual void vf58();
    virtual void vf60(); virtual void vf68(); virtual void vf70();

    virtual BlendModeType GetBlendMode() const;     // 78
};

namespace AS3
{

class VM;

// The AS3 string manager of a movie: the interned string table hangs off it.
class StringManager
{
public:
    ASStringManager* GetASStringManager() const { return pASStringManager; }

    char             Pad00[0x208];
    ASStringManager* pASStringManager;      // 208
};

// The AS3 virtual machine: keeps the string manager the movie was made with.
class VM
{
public:
    char            Pad00[0x10];
    StringManager&  StringManagerRef;       // 10
};

// The AS3 runtime of one movie: owns the VM.
class ASVM
{
public:
    char Pad00[0x80];
    VM*  pVM;                               // 80
};

namespace Instances
{
namespace fl_events
{

// Base of every AS3 object that can dispatch an event: the movie's runtime comes
// first, then the class traits.
class EventDispatcher
{
public:
    char  Pad00[0x28];
    ASVM* pASVM;                            // 28
    char  Pad30[0x28];
};

} // namespace fl_events

namespace fl_display
{

class DisplayObject : public fl_events::EventDispatcher
{
public:
    char                     Pad58[0x08];   // pLoaderInfo
    Ptr<GFx::DisplayObject>  pDispObj;      // 60
    char                     Pad68[0x08];   // pReleaseProxy

    // The string manager of the movie this object lives in.
    ASStringManager* GetStringManager() const
    {
        return pASVM->pVM->StringManagerRef.GetASStringManager();
    }

    void blendModeGet(ASString& result);
};

// src: PC_PDB_2019 0x1422574f0
// The blend mode of the character as the AS3 name of that mode. A mode outside the
// enumerated set leaves the result untouched.
void DisplayObject::blendModeGet(ASString& result)
{
    const char* text;
    UPInt       size;

    switch (pDispObj->GetBlendMode())
    {
    case GFx::DisplayObject::Blend_None:
    case GFx::DisplayObject::Blend_Normal:
        size = 6;
        text = "normal";
        break;
    case GFx::DisplayObject::Blend_Layer:
        size = 5;
        text = "layer";
        break;
    case GFx::DisplayObject::Blend_Multiply:
        size = 8;
        text = "multiply";
        break;
    case GFx::DisplayObject::Blend_Screen:
        size = 6;
        text = "screen";
        break;
    case GFx::DisplayObject::Blend_Lighten:
        size = 7;
        text = "lighten";
        break;
    case GFx::DisplayObject::Blend_Darken:
        size = 6;
        text = "darken";
        break;
    case GFx::DisplayObject::Blend_Difference:
        size = 10;
        text = "difference";
        break;
    case GFx::DisplayObject::Blend_Add:
        size = 3;
        text = "add";
        break;
    case GFx::DisplayObject::Blend_Subtract:
        size = 8;
        text = "subtract";
        break;
    case GFx::DisplayObject::Blend_Invert:
        size = 6;
        text = "invert";
        break;
    case GFx::DisplayObject::Blend_Alpha:
        size = 5;
        text = "alpha";
        break;
    case GFx::DisplayObject::Blend_Erase:
        size = 5;
        text = "erase";
        break;
    case GFx::DisplayObject::Blend_Overlay:
        size = 7;
        text = "overlay";
        break;
    case GFx::DisplayObject::Blend_HardLight:
        size = 9;
        text = "hardlight";
        break;
    default:
        return;
    }

    ASString::SetConstString(result, GetStringManager(), text, size);
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422574f0

// @f4 0x142257690
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::blendModeSet   as3_obj_display_displayobject.cpp:275
namespace f4m_1422576a0 {
struct Table_1422576a0
{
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
    void (*unk80)(void* inner, int value);
};

struct Inner_1422576a0
{
    Table_1422576a0* table;
};

struct Owner_1422576a0
{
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
    Inner_1422576a0* inner;
};

uint32_t fl_display_BlendMode_GetBlendMode(void* arg);

void fl_display_DisplayObject_blendModeSet(Owner_1422576a0* owner, void* arg1, void* arg2)
{
    Inner_1422576a0* inner = owner->inner;
    Table_1422576a0* table = inner->table;

    uint32_t value = fl_display_BlendMode_GetBlendMode(arg2);
    table->unk80(inner, (int)value);
}
}   // namespace f4m_1422576a0

// @f4 0x142258910
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::currentSceneGet   as3_obj_display_movieclip.cpp:181
namespace f4m_142258920 {
struct SceneInfo;

extern const char DAT_142ede080[]; // "flash.display.Scene"
extern void* AS3_VM_GetClass(void* vm, const void* name, void* domain);
extern void AS3_RefCountBaseGC_ReleaseInternal(void* object);
extern void AS3_ASVM_constructInstance(void* vm, void* result, void* cls, unsigned int flags, const void* args);
extern void Scaleform_RefCountNTSImpl_Release(void* obj);
extern SceneInfo* MovieDataDef_LoadTaskData_GetScenes(void* loadData, unsigned __int64* cnt);

// src: PDB 1.10.155 Scaleform::GFx::AS3::SPtr
template <class T>
struct SPtr
{
    T* pObject;
};

struct DisplayObject;
struct ScrollRectInfo;

// src: PDB 1.10.155 Scaleform::GFx::DisplayObject vtable slots used here
struct DisplayObjectVtbl
{
    char pad00[0x210];
    DisplayObject* (__fastcall* GetMovie)(DisplayObject* self); // +0x210
    char pad218[0x140];
    unsigned int (__fastcall* GetFrame)(DisplayObject* self);   // +0x358
};

// src: PDB 1.10.155 Scaleform::GFx::DisplayObject::ScrollRectInfo
struct ScrollRectInfoVtbl
{
    char pad00[0x20];
    unsigned int (__fastcall* GetKind)(ScrollRectInfo* self); // +0x20
};
struct ScrollRectInfo
{
    ScrollRectInfoVtbl* vftable;
};

// src: PDB 1.10.155 Scaleform::GFx::DisplayObject
struct DisplayObject
{
    DisplayObjectVtbl* vftable; // +0x00
    unsigned int RefCount;      // +0x08
    char pad0c[0x104];
    ScrollRectInfo* pScrollRect; // +0x110
};

// src: PDB 1.10.155 Scaleform::GFx::MovieDataDef::SceneInfo
struct SceneInfo
{
    char pad00[0x10];
    unsigned int Offset;    // +0x10
    unsigned int NumFrames; // +0x14
    char pad18[0x20];
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl_display::Scene
struct Scene
{
    char pad00[0x20];
    unsigned int RefCount;         // +0x20
    char pad24[0x1c];
    SceneInfo* pSceneInfo;         // +0x40
    DisplayObject* pDisplayObject; // +0x48
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Traits
struct Traits
{
    char pad00[0x80];
    void* pVM; // +0x80
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::VM
struct VM
{
    char pad00[0x1a0];
    void* CurrentDomain; // +0x1a0
};

// src: PDB 1.10.155 Scaleform::GFx::MovieDataDef::LoadTaskData
struct LoadTaskData {};
struct LoadTaskHolder
{
    char pad00[0x40];
    LoadTaskData* pLoadTaskData; // +0x40
};
struct MovieDefHolder
{
    char pad00[0x18];
    LoadTaskHolder* pHolder; // +0x18
};
struct MovieRoot
{
    char pad00[0x38];
    MovieDefHolder* pDefHolder; // +0x38
};

// src: PDB 1.10.155 Scaleform::GFx::StringDataPtr
struct StringDataPtr
{
    const char* pStr;
    unsigned __int64 Size;
};

// src: PDB 1.10.155 Scaleform::GFx::AS3::Instances::fl_display::MovieClip
struct MovieClip
{
    char pad00[0x28];
    Traits* pTraits;      // +0x28
    char pad30[0x30];
    DisplayObject* pDispObj; // +0x60
};

// fl_display_MovieClip_currentSceneGet: MovieClip::currentSceneGet, reads the scene at the current frame.
// src: PC_PDB_2019 0x142258920
void fl_display_MovieClip_currentSceneGet(MovieClip* self, SPtr<Scene>& result)
{
    Scene* pObject = result.pObject;
    if (pObject != nullptr)
    {
        if ((reinterpret_cast<unsigned __int64>(pObject) & 1) != 0)
        {
            result.pObject = reinterpret_cast<Scene*>(reinterpret_cast<char*>(pObject) - 1);
        }
        else
        {
            unsigned int refCount = pObject->RefCount;
            if ((refCount & 0x3FFFFF) != 0)
            {
                pObject->RefCount = refCount - 1;
                AS3_RefCountBaseGC_ReleaseInternal(pObject);
            }
        }
        result.pObject = nullptr;
    }

    unsigned __int64 cnt;
    DisplayObject* dispObj = self->pDispObj;
    Traits* traits = self->pTraits;
    VM* vm = (VM*)traits->pVM;
    ScrollRectInfo* scrollRect = dispObj->pScrollRect;

    if (scrollRect->vftable->GetKind(scrollRect) == 2)
    {
        unsigned int frame = dispObj->vftable->GetFrame(dispObj);
        DisplayObjectVtbl* movieVtbl = dispObj->vftable;
        cnt = 0;
        MovieRoot* movie = (MovieRoot*)movieVtbl->GetMovie(dispObj);
        void* loadData = movie->pDefHolder->pHolder->pLoadTaskData;
        SceneInfo* scenes = MovieDataDef_LoadTaskData_GetScenes(loadData, &cnt);
        unsigned __int64 index = 0;
        if (cnt != 0)
        {
            unsigned int* pOffset = &scenes->Offset;
            while (frame < pOffset[0] || frame >= pOffset[0] + pOffset[1])
            {
                ++index;
                pOffset += 14;
                if (index >= cnt)
                    goto after_search;
            }
            Traits* foundTraits = self->pTraits;
            StringDataPtr gname;
            gname.pStr = DAT_142ede080;
            gname.Size = 19;
            VM* vmForClass = (VM*)foundTraits->pVM;
            void* cls = AS3_VM_GetClass(vmForClass, &gname, vmForClass->CurrentDomain);
            AS3_ASVM_constructInstance(vm, &result, cls, 0, nullptr);
            result.pObject->pSceneInfo = &scenes[index];
        }
    }
after_search:

    if (result.pObject == nullptr)
    {
        StringDataPtr gname;
        gname.pStr = DAT_142ede080;
        gname.Size = 19;
        VM* vm2 = (VM*)self->pTraits->pVM;
        void* cls = AS3_VM_GetClass(vm2, &gname, vm2->CurrentDomain);
        SPtr<Scene>* tmp = reinterpret_cast<SPtr<Scene>*>(&cnt);
        tmp->pObject = nullptr;
        AS3_ASVM_constructInstance(vm2, tmp, cls, 0, nullptr);
        DisplayObject* newDisp = self->pDispObj;
        Scene* newScene = tmp->pObject;
        if (newDisp != nullptr)
            ++newDisp->RefCount;
        void* oldDisp = newScene->pDisplayObject;
        if (oldDisp != nullptr)
            Scaleform_RefCountNTSImpl_Release(oldDisp);
        newScene->pDisplayObject = newDisp;

        Scene* v25 = tmp->pObject;
        if (tmp != &result)
        {
            if (v25 != nullptr)
            {
                ++v25->RefCount;
                v25->RefCount &= 0x8FBFFFFF;
            }
            Scene* oldResult = result.pObject;
            if (oldResult != nullptr)
            {
                if ((reinterpret_cast<unsigned __int64>(oldResult) & 1) != 0)
                {
                    result.pObject = reinterpret_cast<Scene*>(reinterpret_cast<char*>(oldResult) - 1);
                }
                else
                {
                    unsigned int refCount = oldResult->RefCount;
                    if ((refCount & 0x3FFFFF) != 0)
                    {
                        oldResult->RefCount = refCount - 1;
                        AS3_RefCountBaseGC_ReleaseInternal(oldResult);
                    }
                }
            }
            v25 = tmp->pObject;
            result.pObject = v25;
        }
        Scene* finalScene = v25;
        if (finalScene != nullptr && (reinterpret_cast<unsigned __int64>(finalScene) & 1) == 0)
        {
            unsigned int refCount = finalScene->RefCount;
            if ((refCount & 0x3FFFFF) != 0)
            {
                finalScene->RefCount = refCount - 1;
                AS3_RefCountBaseGC_ReleaseInternal(finalScene);
            }
        }
    }
}
}   // namespace f4m_142258920

// @f4 0x142258bd0
// Scaleform::GFx::AS3::Instances::fl_display::Graphics::curveTo   as3_obj_display_graphics.h:194
namespace f4m_142258be0 {
extern const float DAT_142c5b754;

void AS3_Value_GetUndefined(void* self);
void GFx_DrawingContext_CurveTo(void* target, float x, float y, float z, float w);
void GFx_DisplayObjectBase_InvalidateHitResult(void* target);

struct Object_142258be0 {
    uint8_t unk00[0x40];
    void* field40;
    void* field48;
};

void fl_display_Graphics_curveTo(Object_142258be0* self, double x, double y, double z, double w)
{
    AS3_Value_GetUndefined(self);

    float scale = DAT_142c5b754;
    float fx = (float)x * scale;
    float fy = (float)y * scale;
    float fz = (float)z * scale;
    float fw = (float)w * scale;

    GFx_DrawingContext_CurveTo(self->field40, fx, fy, fz, fw);
    GFx_DisplayObjectBase_InvalidateHitResult(self->field48);
}
}   // namespace f4m_142258be0

// @f4 0x142258e30
// Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject::doubleClickEnabledGet   as3_obj_display_interactiveobject.cpp:91
namespace f4m_142258e40 {
namespace Scaleform { namespace GFx {
class AvmInteractiveObjBase;
class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};
class AvmInteractiveObjBase {
public:
    virtual ~AvmInteractiveObjBase();
};
class DisplayObject {
public:
    bool IsInteractiveObject() const {
        return (*reinterpret_cast<const uint16_t*>(reinterpret_cast<const char*>(this) + 0x6a) & 0x80) != 0;
    }
};
class InteractiveObject : public DisplayObject {
public:
    AvmInteractiveObjBase* GetAvmIntObj() {
        const size_t avmOffset = *(reinterpret_cast<const unsigned char*>(this) + 0x6d);
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<char*>(this) + avmOffset * 4)->ToAvmInteractiveObjBase();
    }
};
namespace AS3 {
class VMAppDomain;
namespace Instances { namespace fl_display { class DisplayObject; }}
template<class T> class SPtr {
public:
    T* pointer;
};
class AvmDisplayObj : public AvmDisplayObjBase {
protected:
    typedef Instances::fl_display::DisplayObject ASObject;
    SPtr<ASObject> collectible;
    ASObject* raw;
    GFx::DisplayObject* displayObject;
    char* className;
    VMAppDomain* appDomain;
    unsigned char flags;
};
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase {
public:
    bool DoubleClickEnabled() const { return (*(reinterpret_cast<const unsigned char*>(this) + 0x41) & 2) != 0; }
};
namespace Instances { namespace fl_display {
class DisplayObject {
protected:
    GFx::DisplayObject* GetDisplayObject() const {
        return *reinterpret_cast<GFx::DisplayObject* const*>(reinterpret_cast<const char*>(this) + 0x60);
    }
};
class InteractiveObject : public DisplayObject {
public:
    void doubleClickEnabledGet(bool& result);
};

// src: PC_PDB_2019 0x142258e40
void InteractiveObject::doubleClickEnabledGet(bool& result)
{
    GFx::DisplayObject* display = GetDisplayObject();
    GFx::InteractiveObject* interactive = display->IsInteractiveObject() ? static_cast<GFx::InteractiveObject*>(display) : 0;
    AvmInteractiveObj* avm = interactive ? static_cast<AvmInteractiveObj*>(interactive->GetAvmIntObj()) : 0;
    result = avm->DoubleClickEnabled();
}
}}}}}
}   // namespace f4m_142258e40

// @f4 0x142258e90
// Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject::doubleClickEnabledSet   as3_obj_display_interactiveobject.cpp:99
namespace f4m_142258ea0 {
// src: PC_PDB_2019 0x142258ea0 (declaration types; members are read and written at byte offsets)

struct Value142258ea0 { uint64_t Flags; void* Bonus; uint64_t v; };

struct AvmInteractiveObjBase142258ea0
{
    virtual void Unk0();
};

struct AvmDisplayObjBase142258ea0
{
    virtual void Unk0();
    virtual AvmInteractiveObjBase142258ea0* ToAvmInteractiveObjBase();
};

struct AvmDisplayObj142258ea0 : AvmDisplayObjBase142258ea0
{
    uint8_t pad08[0x30];
};

struct AvmInteractiveObj142258ea0 : AvmDisplayObj142258ea0, AvmInteractiveObjBase142258ea0
{
    uint8_t pad40;
    uint8_t Flags;
    void SetDoubleClickEnabled(bool v)
    {
        if (v) Flags |= 2;
        else Flags &= ~2;
    }
};

struct InteractiveObject142258ea0;

struct DisplayObjectBase142258ea0
{
    uint8_t pad00[0x6a];
    uint16_t Flags;
    uint8_t pad6c;
    uint8_t AvmObjOffset;

    bool IsInteractiveObject() const { return (Flags & 0x80) != 0; }
    InteractiveObject142258ea0* CharToInteractiveObject()
    {
        return IsInteractiveObject() ? (InteractiveObject142258ea0*)this : 0;
    }
    AvmDisplayObjBase142258ea0* GetAvmObjImpl() const
    {
        return (AvmDisplayObjBase142258ea0*)((size_t)this + (size_t)AvmObjOffset * 4);
    }
};

struct InteractiveObject142258ea0 : DisplayObjectBase142258ea0
{
    AvmInteractiveObjBase142258ea0* GetAvmIntObj() const
    {
        return GetAvmObjImpl()->ToAvmInteractiveObjBase();
    }
};

static inline AvmInteractiveObj142258ea0* ToAvmInteractiveObj(InteractiveObject142258ea0* po)
{
    return po ? static_cast<AvmInteractiveObj142258ea0*>(po->GetAvmIntObj()) : 0;
}

class AS3InteractiveObject142258ea0
{
public:
    uint8_t pad00[0x60];
    DisplayObjectBase142258ea0* pDispObj;

    InteractiveObject142258ea0* GetIntObj() const { return pDispObj->CharToInteractiveObject(); }
    AvmInteractiveObj142258ea0* GetAvmIntObj() const { return ToAvmInteractiveObj(GetIntObj()); }

    void fl_display_InteractiveObject_doubleClickEnabledSet(const Value142258ea0& result, bool value);
};

void AS3InteractiveObject142258ea0::fl_display_InteractiveObject_doubleClickEnabledSet(const Value142258ea0& result, bool value)
{
    (void)result;
    GetAvmIntObj()->SetDoubleClickEnabled(value);
}
}   // namespace f4m_142258ea0

// @f4 0x142259400
// Scaleform::GFx::AS3::Instances::fl_display::Graphics::drawCircle   as3_obj_display_graphics.cpp:196
namespace f4m_142259410 {
namespace Scaleform {
    template <class T>
    class Ptr {
    public:
        T* pObject;
    };

    namespace GFx {
        class DrawingContext {
        public:
            void MoveTo(float x, float y);
            void CurveTo(float cx, float cy, float ax, float ay);
        };

        class DisplayObjectBase {
        public:
            void InvalidateHitResult() const;
        };

        class DisplayObject : public DisplayObjectBase {
        };

        namespace AS3 {
            class Value {
            public:
                unsigned long Flags;
                uint64_t Bonus;
                uint64_t ValueLo;
                uint64_t ValueHi;
            };

            namespace Instances {
                namespace fl {
                    class Object {
                    public:
                        uint64_t vtablePtr;
                        uint64_t refCountInfo;
                        uint64_t traitsPtr;
                        uint64_t dynamicAttrs;
                        uint64_t objectData4;
                        uint64_t objectData5;
                        uint64_t objectData6;
                        uint64_t objectData7;
                    };
                }

                namespace fl_display {
                    class Graphics : public fl::Object {
                    public:
                        void drawCircle(const Value& result, double x, double y, double radius);

                        Ptr<DrawingContext> pDrawing;
                        DisplayObject* pDispObj;
                    };
                }
            }
        }
    }
}

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_display;

static inline float PixelsToTwips(float v) {
    return v * 20.0f;
}

// src: PC_PDB_2019 0x142259410
void Graphics::drawCircle(const Value&, double x, double y, double radius) {
    float fx = static_cast<float>(x);
    float fy = static_cast<float>(y);
    float fr = static_cast<float>(radius);

    pDrawing.pObject->MoveTo(PixelsToTwips(fx) + PixelsToTwips(fr), PixelsToTwips(fy));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx) + PixelsToTwips(fr),
        PixelsToTwips(fy) + PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fx) + PixelsToTwips(fr * 0.70710678118654752440f),
        PixelsToTwips(fy) + PixelsToTwips(fr * 0.70710678118654752440f));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx) + PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fy) + PixelsToTwips(fr),
        PixelsToTwips(fx),
        PixelsToTwips(fy) + PixelsToTwips(fr));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx) - PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fy) + PixelsToTwips(fr),
        PixelsToTwips(fx) - PixelsToTwips(fr * 0.70710678118654752440f),
        PixelsToTwips(fy) + PixelsToTwips(fr * 0.70710678118654752440f));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx - fr),
        PixelsToTwips(fy) + PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fx - fr),
        PixelsToTwips(fy));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx - fr),
        PixelsToTwips(fy) - PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fx) - PixelsToTwips(fr * 0.70710678118654752440f),
        PixelsToTwips(fy) - PixelsToTwips(fr * 0.70710678118654752440f));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx) - PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fy - fr),
        PixelsToTwips(fx),
        PixelsToTwips(fy - fr));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx) + PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fy - fr),
        PixelsToTwips(fx) + PixelsToTwips(fr * 0.70710678118654752440f),
        PixelsToTwips(fy) - PixelsToTwips(fr * 0.70710678118654752440f));
    pDrawing.pObject->CurveTo(
        PixelsToTwips(fx) + PixelsToTwips(fr),
        PixelsToTwips(fy) - PixelsToTwips(fr * 0.41421356237309504880f),
        PixelsToTwips(fx) + PixelsToTwips(fr),
        PixelsToTwips(fy));

    pDispObj->InvalidateHitResult();
}
}   // namespace f4m_142259410

// @f4 0x1422596b0
// Scaleform::GFx::AS3::Instances::fl_display::Graphics::drawEllipse   as3_obj_display_graphics.cpp:244
namespace f4m_1422596c0 {
struct Graphics {
  char pad[64];
  void* pDrawing; // src: PDB 1.10.155
  void* pDispObj; // src: PDB 1.10.155
};

void GFx_DrawingContext_MoveTo(void* pDrawing, float x1, float y1);
void GFx_DrawingContext_CurveTo(void* pDrawing, float x1, float y1, float x2, float y2);
void GFx_DisplayObjectBase_InvalidateHitResult(void* pDispObj);

void fl_display_Graphics_drawEllipse(Graphics* thisPtr, const void* result, double x, double y, double width, double height)
{
  const float tanPIover8 = 0.41421356f, sinPIover4 = 0.70710678f;
  const float twips = 20.0f;
  float fxradius = (float)width * 0.5f;
  float fx = (float)x;
  float fyradius = (float)height * 0.5f;
  float fy = (float)y;

  fx = fx + fxradius;
  fy = fy + fyradius;
  GFx_DrawingContext_MoveTo(thisPtr->pDrawing, fxradius * twips + fx * twips, fy * twips);
  GFx_DrawingContext_CurveTo(thisPtr->pDrawing,
    fxradius * twips + fx * twips,
    tanPIover8 * fyradius * twips + fy * twips,
    sinPIover4 * fxradius * twips + fx * twips,
    sinPIover4 * fyradius * twips + fy * twips);
  GFx_DrawingContext_CurveTo(thisPtr->pDrawing,
    tanPIover8 * fxradius * twips + fx * twips,
    fyradius * twips + fy * twips,
    fx * twips,
    fyradius * twips + fy * twips);
  GFx_DrawingContext_CurveTo(thisPtr->pDrawing,
    fx * twips - tanPIover8 * fxradius * twips,
    fyradius * twips + fy * twips,
    fx * twips - sinPIover4 * fxradius * twips,
    sinPIover4 * fyradius * twips + fy * twips);
  GFx_DrawingContext_CurveTo(thisPtr->pDrawing,
    (fx - fxradius) * twips,
    tanPIover8 * fyradius * twips + fy * twips,
    (fx - fxradius) * twips,
    fy * twips);
  GFx_DrawingContext_CurveTo(thisPtr->pDrawing,
    (fx - fxradius) * twips,
    fy * twips - tanPIover8 * fyradius * twips,
    fx * twips - sinPIover4 * fxradius * twips,
    fy * twips - sinPIover4 * fyradius * twips);
  GFx_DrawingContext_CurveTo(thisPtr->pDrawing,
    fx * twips - tanPIover8 * fxradius * twips,
    (fy - fyradius) * twips,
    fx * twips,
    (fy - fyradius) * twips);
  GFx_DrawingContext_CurveTo(thisPtr->pDrawing,
    tanPIover8 * fxradius * twips + fx * twips,
    (fy - fyradius) * twips,
    sinPIover4 * fxradius * twips + fx * twips,
    fy * twips - sinPIover4 * fyradius * twips);
  GFx_DrawingContext_CurveTo(thisPtr->pDrawing,
    fx * twips + fxradius * twips,
    fy * twips - tanPIover8 * fyradius * twips,
    fx * twips + fxradius * twips,
    fy * twips);

  GFx_DisplayObjectBase_InvalidateHitResult(thisPtr->pDispObj);
}
}   // namespace f4m_1422596c0

// @f4 0x14225af20
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::dropTargetGet   as3_obj_display_sprite.cpp:99
namespace f4m_14225af30 {
namespace Scaleform {
namespace Render {

template <class T>
class Point {
public:
    Point(T px, T py) : x(px), y(py) {}

    T x;
    T y;
};

}  // namespace Render

namespace GFx {

class InteractiveObject;

class MovieImpl {
public:
    InteractiveObject* GetTopMostEntity(const Render::Point<float>& pt, unsigned int flags, bool includeHidden,
                                        const InteractiveObject* exclude);
};

namespace AS3 {

template <class T>
class SPtr {
public:
    T* pObject;
    SPtr& SetPtr(T* p);
};

template <int N>
class RefCountBaseGC {
public:
    void Release() const {
        unsigned int& refCount = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(const_cast<RefCountBaseGC*>(this)) + 0x20);
        if (refCount & 0x3fffff) {
            refCount--;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
};

namespace Instances {
namespace fl_display {

class DisplayObject;

class DisplayObjectContainer {};

class Sprite : public DisplayObjectContainer {
public:
    void dropTargetGet(SPtr<DisplayObject>& result);
};

}  // namespace fl_display
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x14225af30
void Scaleform::GFx::AS3::Instances::fl_display::Sprite::dropTargetGet(SPtr<DisplayObject>& result)
{
    char* const self = reinterpret_cast<char*>(this);
    char* const renderObj = *reinterpret_cast<char**>(self + 0x60);
    char* const renderRoot = *reinterpret_cast<char**>(renderObj + 0x20);
    Scaleform::GFx::MovieImpl* const movie = *reinterpret_cast<Scaleform::GFx::MovieImpl**>(renderRoot + 0x10);

    Scaleform::Render::Point<float> mousePos(*reinterpret_cast<float*>(reinterpret_cast<char*>(movie) + 0x2208),
                                             *reinterpret_cast<float*>(reinterpret_cast<char*>(movie) + 0x220c));

    Scaleform::GFx::InteractiveObject* const top = movie->GetTopMostEntity(
        mousePos, 0, true, reinterpret_cast<const Scaleform::GFx::InteractiveObject*>(renderObj));
    if (top) {
        char* const topBytes = reinterpret_cast<char*>(top);
        char* sub = topBytes + static_cast<uintptr_t>(*reinterpret_cast<unsigned char*>(topBytes + 0x6d)) * 4;
        void** vtbl = *reinterpret_cast<void***>(sub);
        void* base = reinterpret_cast<void* (*)(void*)>(vtbl[1])(sub);
        DisplayObject* first = base ? reinterpret_cast<DisplayObject*>(reinterpret_cast<char*>(base) - 0x38) : nullptr;
        void** firstVtbl = *reinterpret_cast<void***>(first);
        reinterpret_cast<void (*)(void*, bool)>(firstVtbl[14])(first, true);

        sub = topBytes + static_cast<uintptr_t>(*reinterpret_cast<unsigned char*>(topBytes + 0x6d)) * 4;
        vtbl = *reinterpret_cast<void***>(sub);
        base = reinterpret_cast<void* (*)(void*)>(vtbl[1])(sub);
        DisplayObject* second = base ? reinterpret_cast<DisplayObject*>(reinterpret_cast<char*>(base) - 0x38) : nullptr;
        char* const secondBytes = reinterpret_cast<char*>(second);
        uintptr_t target = *reinterpret_cast<uintptr_t*>(secondBytes + 0x10);
        if (target == 0) {
            target = *reinterpret_cast<uintptr_t*>(secondBytes + 0x8);
        }
        if (target & 1) {
            target -= 1;
        }
        result.SetPtr(reinterpret_cast<DisplayObject*>(target));
    } else {
        DisplayObject* cur = result.pObject;
        if (cur != nullptr) {
            if (reinterpret_cast<uintptr_t>(cur) & 1) {
                result.pObject = reinterpret_cast<DisplayObject*>(reinterpret_cast<uintptr_t>(cur) - 1);
            } else {
                reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(cur)->Release();
            }
            result.pObject = nullptr;
        }
    }
}
}   // namespace f4m_14225af30

// @f4 0x14225b9b0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::focusSet   as3_obj_display_stage.cpp:272
namespace f4m_14225b9c0 {
// Scaleform::GFx::AS3::Instances::fl_display::Stage::focusSet
// src: PC_PDB_2019 0x14225b9c0

class MemoryManager_14225b9c0 {
public:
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
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

struct RefObject_14225b9c0 {
    uint64_t unk00;
    int32_t refCount;
    uint32_t unk0c;
};

struct RefBase_14225b9c0 {
    uint64_t unk00;
    int32_t refCount;
};

struct RefCounted_14225b9c0 {
    uint64_t unk00;
    int32_t refCount;
    uint32_t unk0c;
};

struct Handle_14225b9c0 {
    int32_t refCount;
    uint32_t unk04;
    union {
        RefObject_14225b9c0* object;
        RefObject_14225b9c0* target;
    };
};

struct FocusSlot_14225b9c0 {
    Handle_14225b9c0* handle;
    uint8_t pad[0x58];
};

struct Table_14225b9c0 {
    uint8_t pad0[0x2978];
    FocusSlot_14225b9c0 slots[15];
    uint8_t pad1[0x3c];
    uint8_t index;
};

struct ObjectC_14225b9c0 {
    uint8_t unk00[0x10];
    Table_14225b9c0* table;
};

struct ObjectB_14225b9c0 {
    uint8_t unk00[0x2d0];
    ObjectC_14225b9c0* ptr2d0;
};

struct ObjectA_14225b9c0 {
    uint8_t unk00[0x80];
    ObjectB_14225b9c0* ptr80;
};

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
};

namespace Instances {
namespace fl_display {

class InteractiveObject {
public:
    uint8_t unk00[0x60];
    RefObject_14225b9c0* focusObject;
};

class Stage {
public:
    void focusSet(const Value& result, InteractiveObject* value);

private:
    uint8_t unk00[0x28];
    ObjectA_14225b9c0* objectA;
};

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern MemoryManager_14225b9c0* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountNTSImpl_Release(RefObject_14225b9c0* object);
void GFx_MovieImpl_SetKeyboardFocusTo(Table_14225b9c0* table, RefObject_14225b9c0* object, int arg, int flags);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_display {

void Stage::focusSet(const Value& result, InteractiveObject* value)
{
    RefObject_14225b9c0* newObject = 0;
    ObjectB_14225b9c0* holder = objectA->ptr80;

    if (value != 0) {
        newObject = value->focusObject;
        if (newObject != 0)
            ++newObject->refCount;
    }

    Table_14225b9c0* table = holder->ptr2d0->table;
    RefObject_14225b9c0* oldObject = 0;

    uint64_t index = table->index;
    FocusSlot_14225b9c0* slot = &table->slots[index];
    Handle_14225b9c0* handle = slot->handle;

    if (handle != 0) {
        RefObject_14225b9c0* current = handle->object;
        if (current != 0) {
            oldObject = handle->target;
            int32_t count = current->refCount;
            if (count == 0) {
                oldObject = 0;
            } else {
                oldObject->refCount = ++count;
                int32_t* pBaseCount = &((RefBase_14225b9c0*)oldObject)->refCount;
                ++*pBaseCount;
                Scaleform_RefCountNTSImpl_Release(oldObject);
            }
        } else {
            if (--handle->refCount == 0)
                Scaleform_Memory_pGlobalHeap->unk60(handle);
            slot->handle = 0;
        }
    }

    if (oldObject != newObject)
        GFx_MovieImpl_SetKeyboardFocusTo(holder->ptr2d0->table, newObject, 0, 3);

    if (oldObject != 0)
        Scaleform_RefCountNTSImpl_Release(oldObject);
    if (newObject != 0)
        Scaleform_RefCountNTSImpl_Release(newObject);
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14225b9c0

// @f4 0x14225dc90
// Scaleform::GFx::AS3::Instances::fl_display::Shape::graphicsGet   as3_obj_display_shape.cpp:50
namespace f4m_14225dca0 {
// src: PC_PDB_2019 0x14225dca0 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, destructor)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { RefCount++; }
        void Release() const;
    };

    // src: PDB 1.10.155 (base)
    template <class Type, int StatId>
    class RefCountBaseNTS : public RefCountNTSImpl
    {
    };

    // src: PDB 1.10.155 (member, operator->, conversion, assignment); the library declares the assignment forced inline (SF_INLINE)
    template <class Type>
    class Ptr
    {
    public:
        __forceinline Type* operator->() const { return pObject; }
        __forceinline operator Type*() const { return pObject; }

        __forceinline const Ptr& operator=(Type* object)
        {
            if (object)
            {
                object->AddRef();
            }
            if (pObject)
            {
                pObject->Release();
            }
            pObject = object;
            return *this;
        }

        Type* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (base)
        class DrawingContext : public RefCountBaseNTS<DrawingContext, 322>
        {
        };

        // src: PDB 1.10.155 (virtual slot 83; the rest are unnamed placeholders)
        class DisplayObject
        {
        public:
            virtual ~DisplayObject();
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
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual void unknown1e8();
            virtual void unknown1f0();
            virtual void unknown1f8();
            virtual void unknown200();
            virtual void unknown208();
            virtual void unknown210();
            virtual void unknown218();
            virtual void unknown220();
            virtual void unknown228();
            virtual void unknown230();
            virtual void unknown238();
            virtual void unknown240();
            virtual void unknown248();
            virtual void unknown250();
            virtual void unknown258();
            virtual void unknown260();
            virtual void unknown268();
            virtual void unknown270();
            virtual void unknown278();
            virtual void unknown280();
            virtual void unknown288();
            virtual void unknown290();
            virtual DrawingContext* GetDrawingContext();
        };

        namespace AS3
        {
            class Value;
            template <int Id> class RefCountCollector;

            // src: PDB 1.10.155 (members, AddRef, Release, ReleaseInternal)
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>* collector,
                                             void (*visit)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffff; }
                void Release() const
                {
                    if ((RefCount & 0x3fffff) == 0)
                    {
                        return;
                    }
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            protected:
                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (member, AddRef, Release, Set, operator=, operator->, GetPtr)
            template <class T>
            class SPtr
            {
            public:
                SPtr& Set(const SPtr& source)
                {
                    if (&source != this)
                    {
                        source.AddRef();
                        Release();
                        pObject = source.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(const SPtr& source) { return Set(source); }
                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }
                operator T*() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                    {
                        pObject->AddRef();
                    }
                }
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                mutable T* pObject;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class Traits;
            class VM;
            class Class;

            // src: PDB 1.10.155 (members, GetVM, virtual slots 3-19)
            class Object : public GASRefCountBase
            {
            public:
                virtual void unknownSlot018();
                virtual void unknownSlot020();
                virtual void unknownSlot028();
                virtual void unknownSlot030();
                virtual void unknownSlot038();
                virtual void unknownSlot040();
                virtual void unknownSlot048();
                virtual void unknownSlot050();
                virtual void unknownSlot058();
                virtual void unknownSlot060();
                virtual void unknownSlot068();
                virtual void unknownSlot070();
                virtual void unknownSlot078();
                virtual void unknownSlot080();
                virtual void unknownSlot088();
                virtual void unknownSlot090();
                virtual void unknownSlot098();

                VM& GetVM() const;

                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            // src: PDB 1.10.155 (members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            inline VM& Object::GetVM() const { return pTraits.GetPtr()->GetVM(); }

            class VM
            {
            };

            // src: PDB 1.10.155 (member, ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& object, Object* classObject, unsigned int argCount = 0,
                                       const Value* args = 0)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(object), classObject, argCount, args);
                }

                uint8_t unknown000[0x2d8];
                SPtr<Class> GraphicsClass;

            private:
                bool _constructInstance(SPtr<Object>& object, Object* classObject, unsigned int argCount,
                                        const Value* args);
            };

            class Class : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (size)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        uint8_t unknown040[0x18];
                    };
                }

                namespace fl_display
                {
                    class LoaderInfo;

                    // src: PDB 1.10.155 (base, members, virtual slot 20)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        virtual GFx::DisplayObject* CreateStageObject();

                        SPtr<LoaderInfo> pLoaderInfo;
                        Ptr<GFx::DisplayObject> pDispObj;
                        uint8_t unknown068[0x8];
                    };

                    // src: PDB 1.10.155 (base, members)
                    class Graphics : public fl::Object
                    {
                    public:
                        Ptr<GFx::DrawingContext> pDrawing;
                        GFx::DisplayObject* pDispObj;
                    };

                    // src: PDB 1.10.155 (base, member, graphicsGet)
                    class Shape : public DisplayObject
                    {
                    public:
                        virtual GFx::DisplayObject* CreateStageObject();

                        void graphicsGet(SPtr<Graphics>& result);

                        SPtr<Graphics> pGraphics;
                    };

                    // the drawing object is made on first use and tied to the stage object's drawing context
                    void Shape::graphicsGet(SPtr<Graphics>& result)
                    {
                        if (!pDispObj)
                        {
                            CreateStageObject();
                        }
                        if (!pGraphics)
                        {
                            ASVM& vm = static_cast<ASVM&>(GetVM());
                            if (vm.ConstructInstance(pGraphics, vm.GraphicsClass))
                            {
                                pGraphics->pDrawing = pDispObj->GetDrawingContext();
                                pGraphics->pDispObj = pDispObj;
                            }
                        }
                        result = pGraphics;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14225dca0

// @f4 0x14225e6c0
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::hitAreaGet   as3_obj_display_sprite.cpp:140
namespace f4m_14225e6d0 {
// src: PC_PDB_2019 0x14225e6d0
namespace Scaleform { namespace GFx {

namespace AS3 {
template <int Stat> class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3FFFFF) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
public:
    char pad[0x20];
    mutable unsigned int RefCount; // 0x20
};

template <class T> class SPtr
{
public:
    SPtr& SetPtr(T* p);
    void SetNull()
    {
        if (pObject)
        {
            if ((unsigned __int64)pObject & 1)
                pObject = (T*)((unsigned __int64)pObject - 1);
            else
                pObject->Release();
            pObject = 0;
        }
    }
    T* pObject;
};

class Traits_14225e6d0 { public: char pad[0x78]; int TraitsType; };
namespace Instances { namespace fl_display {
class DisplayObject : public RefCountBaseGC<328>
{
public:
    char pad24[4];
    Traits_14225e6d0* pTraits; // +0x28
    int GetTraitsType() const { return pTraits->TraitsType; }
};
class Sprite;
} }

class AvmDisplayObj
{
public:
    void* vtbl;
    Instances::fl_display::DisplayObject* pAS3Obj;     // +0x08 (SPtr)
    Instances::fl_display::DisplayObject* pAS3RawPtr;  // +0x10
    Instances::fl_display::DisplayObject* GetAS3Obj() const
    {
        Instances::fl_display::DisplayObject* p = pAS3RawPtr;
        if (!p)
            p = pAS3Obj;
        if ((unsigned __int64)p & 1)
            p = (Instances::fl_display::DisplayObject*)((unsigned __int64)p - 1);
        return p;
    }
};
}

class DisplayObject
{
public:
    char pad[0x6d];
    unsigned char AvmObjOffset; // +0x6d
    AS3::AvmDisplayObj* GetAvmObj() { return (AS3::AvmDisplayObj*)((char*)this + (unsigned __int64)AvmObjOffset * 4); }
};

class Sprite
{
public:
    virtual void V0();
    DisplayObject* GetHitArea() const;
};

struct SpriteVT_14225e6d0 { void* slots[120]; DisplayObject* (*GetHitArea)(void* self); }; // +0x3c0

namespace AS3 { namespace Instances { namespace fl_display {

class Sprite : public DisplayObject
{
public:
    char pad30[0x30];
    void* pDispObj; // +0x60
    void hitAreaGet(SPtr<Sprite>& result);
};

void Sprite::hitAreaGet(SPtr<Sprite>& result)
{
    void* sprite = pDispObj;
    if (sprite)
    {
        GFx::DisplayObject* hitArea = (*(SpriteVT_14225e6d0**)sprite)->GetHitArea(sprite);
        if (hitArea)
        {
            DisplayObject* obj = hitArea->GetAvmObj()->GetAS3Obj();
            if (obj)
            {
                switch (obj->GetTraitsType())
                {
                case 25:
                case 26:
                    result.SetPtr((Sprite*)obj);
                    return;
                default:
                    break;
                }
            }
        }
    }
    result.SetNull();
}

} } }

} }
}   // namespace f4m_14225e6d0

// @f4 0x14225f280
// Scaleform::GFx::AS3::Instances::fl_display::Stage::invalidate   as3_obj_display_stage.cpp:568
namespace f4m_14225f290 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_14225f290;
struct Object2_14225f290;
struct Object3_14225f290;
struct Object4_14225f290;

struct Object_14225f290
{
    uint8_t pad0[0x28];
    Object2_14225f290* m28; // +0x28
};

struct Object2_14225f290
{
    uint8_t pad0[0x80];
    Object3_14225f290* m80; // +0x80
};

struct Object3_14225f290
{
    uint8_t pad0[0x2d0];
    Object4_14225f290* m2d0; // +0x2d0
};

struct Object4_14225f290
{
    uint8_t pad0[0x460];
    unsigned char m460; // +0x460
};


void* fl_display_Stage_invalidate(Object_14225f290* apArg1)
{
    void* value = apArg1->m28->m80->m2d0;
    apArg1->m28->m80->m2d0->m460 = 1;
    return value;
}
}   // namespace f4m_14225f290

// @f4 0x14225fc00
// Scaleform::GFx::AS3::Instances::fl_display::Graphics::lineTo   as3_obj_display_graphics.h:226
namespace f4m_14225fc10 {
namespace Scaleform { namespace GFx {
class DrawingContext { public: void LineTo(float x, float y); };
class DisplayObjectBase { public: void InvalidateHitResult() const; };
namespace AS3 {
class Value { public: static const Value& GetUndefined(); };
namespace Instances { namespace fl_display {
class Graphics {
public:
    void lineTo(double x, double y);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    DrawingContext* pDrawing;      // 40
    DisplayObjectBase* pDispObj;   // 48
};
}}
}
}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x14225fc10
void Instances::fl_display::Graphics::lineTo(double x, double y) {
    const Value& result = Value::GetUndefined();
    (void)result;
    pDrawing->LineTo(static_cast<float>(x * 20.0), static_cast<float>(y * 20.0));
    pDispObj->InvalidateHitResult();
}
}   // namespace f4m_14225fc10

// @f4 0x142260080
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::loaderInfoGet   as3_obj_display_displayobject.cpp:411
namespace f4m_142260090 {
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* obj);
extern "C" void* AS3_AvmDisplayObj_GetRoot(void* obj);
extern "C" void AS3_SPtr_op_assign(void* self, const void* src);

namespace Scaleform {
namespace GFx {
struct DisplayObject;
namespace AS3 {

template <class T> class SPtr { public: T* pObject; };

namespace Instances {
namespace fl_display {

class LoaderInfo;
class DisplayObject
{
public:
    char m_pad58[0x58];
    SPtr<LoaderInfo> pLoaderInfo;
    void* pDispObj;
    char m_pad70[8];

    void loaderInfoGet(SPtr<LoaderInfo>& result);
};

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

struct Node
{
    char m_pad6d[0x6d];
    unsigned char m_6d;
};

// src: PC_PDB_2019 0x142260090
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::loaderInfoGet(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo>& result)
{
    void* ptr = result.pObject;
    if (ptr)
    {
        if ((unsigned __int64)ptr & 1)
        {
            result.pObject = (LoaderInfo*)((char*)ptr - 1);
        }
        else
        {
            unsigned int* refs = (unsigned int*)((char*)ptr + 0x20);
            if ((*refs & 0x3fffff) != 0)
            {
                --*refs;
                AS3_RefCountBaseGC_ReleaseInternal(ptr);
            }
        }
        result.pObject = 0;
    }

    void* src;
    if (pLoaderInfo.pObject)
    {
        src = &pLoaderInfo;
    }
    else
    {
        void* owner = pDispObj;
        void* basis = 0;
        if (owner)
        {
            unsigned __int64 shift = ((Node*)owner)->m_6d;
            basis = (char*)owner + shift * 4;
        }
        void* root = AS3_AvmDisplayObj_GetRoot(basis);
        if (!root)
            return;
        unsigned __int64 shift2 = ((Node*)root)->m_6d;
        void* node = (char*)root + shift2 * 4;
        if (!node)
            return;
        src = *(void**)((char*)node + 0x10);
        if (!src)
            src = *(void**)((char*)node + 8);
        if ((unsigned __int64)src & 1)
            src = (void*)((unsigned __int64)src - 1);
        if (!src)
            return;
        src = (char*)src + 0x58;
    }
    AS3_SPtr_op_assign(&result, src);
}
}   // namespace f4m_142260090

// @f4 0x142260840
// Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject::mouseEnabledGet   as3_obj_display_interactiveobject.cpp:132
namespace f4m_142260850 {
namespace Scaleform {
namespace GFx {

class InteractiveObject;

// The object on the stage that belongs to the ActionScript object.
class DisplayObject
{
public:
    bool IsInteractiveObject() const { return (objectFlags >> 7) & 1; }
    InteractiveObject* ToInteractiveObject();

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint16_t unk68;
    uint16_t objectFlags;
    uint32_t unk6C;
};

class InteractiveObject : public DisplayObject
{
public:
    enum { Flag_MouseDisabled = 0x1000 };

    bool IsMouseDisabled() const { return (interactiveFlags >> 12) & 1; }
    void SetMouseDisabled(bool disabled)
    {
        if (disabled)
            interactiveFlags |= Flag_MouseDisabled;
        else
            interactiveFlags &= ~Flag_MouseDisabled;
    }

    uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unkA0, unkA8;
    uint64_t unkB0;
    uint32_t interactiveFlags;
};

inline InteractiveObject* DisplayObject::ToInteractiveObject()
{
    return IsInteractiveObject() ? static_cast<InteractiveObject*>(this) : 0;
}

namespace AS3 {

namespace Instances {
namespace fl_display {

class InteractiveObject
{
public:
    void mouseEnabledGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    DisplayObject* pDispObj;
};

// src: STRING "mouseEnabled" (property getter of the ActionScript class flash.display.InteractiveObject)
void InteractiveObject::mouseEnabledGet(bool& result)
{
    result = !pDispObj->ToInteractiveObject()->IsMouseDisabled();
}

}
}
}
}
}
}   // namespace f4m_142260850

// @f4 0x142260870
// Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject::mouseEnabledSet   as3_obj_display_interactiveobject.cpp:138
namespace f4m_142260880 {
template <class Enum, class Storage>
class EnumFlags
{
public:
    bool IsSet(Enum mask) const { return (Bits & mask) != 0; }

private:
    Storage Bits;
};

namespace Scaleform { namespace GFx {
class InteractiveObject;

class DisplayObjectBase
{
public:
    enum TypeMask { Mask_InteractiveObject = 0x80 };
    bool IsInteractiveObject() const { return TypeFlags.IsSet(Mask_InteractiveObject); }
    InteractiveObject* CharToInteractiveObject() { return IsInteractiveObject() ? reinterpret_cast<InteractiveObject*>(this) : 0; }

protected:
    unsigned char gap_00[0x6a];
    EnumFlags<TypeMask, unsigned short> TypeFlags;   // 0x6a
};

class InteractiveObject : public DisplayObjectBase
{
public:
    enum { Mask_MouseDisabled = 0x1000 };
    void SetMouseEnabled(bool enabled)
    {
        if (!enabled)
            Flags |= Mask_MouseDisabled;
        else
            Flags &= ~Mask_MouseDisabled;
    }

private:
    unsigned char gap_6c[0x4c];
    unsigned int Flags;   // 0xb8
};

namespace AS3 {
class Value;
namespace Instances { namespace fl_display {
class InteractiveObject
{
public:
    void mouseEnabledSet(const Value& result, bool value);

private:
    unsigned char gap_00[0x60];
    GFx::DisplayObjectBase* pDispObj;   // 0x60
};

// src: reasoned name, the setter of InteractiveObject.mouseEnabled
void InteractiveObject::mouseEnabledSet(const Value&, bool value)
{
    pDispObj->CharToInteractiveObject()->SetMouseEnabled(value);
}
}} // namespace Instances::fl_display
}}} // namespace Scaleform::GFx::AS3
}   // namespace f4m_142260880

// @f4 0x142260b30
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::nameSet   as3_obj_display_displayobject.cpp:492
namespace f4m_142260b40 {
struct RefCounted_142264f20;

struct FlagObject_142260b40 {
    uint8_t unk00[0x88];                 
    uint16_t flags;                      
};

struct HolderObject_142260b40 {
    uint8_t unk00[0x80];                 
    void* item;                          
};

struct RefCounted_142260b40 {
    uint8_t unk00[0x18];                 
    uint32_t refCount;                   
};

struct LocalResult_142260b40 {
    uint64_t unk00;                      
    RefCounted_142260b40* refObj;        
};

struct Self_142260b40 {
    uint8_t unk00[0x28];                 
    HolderObject_142260b40* holder;      
    uint8_t unk30[0x30];                 
    FlagObject_142260b40* flagObj;       
};

void* VM_Error_ctor(LocalResult_142260b40* out, uint32_t code, void* item);
void AS3_VM_ThrowTypeError(void* item, void* result);
void GFx_ASStringNode_ReleaseNode(RefCounted_142264f20*);
void GFx_DisplayObject_SetName(FlagObject_142260b40* flagObj, void* arg);

void fl_display_DisplayObject_nameSet(Self_142260b40* self, void* arg2, void* arg3)
{
    FlagObject_142260b40* flagObj = self->flagObj;
    if ((flagObj->flags & 1) != 0)
    {
        HolderObject_142260b40* holder = self->holder;
        LocalResult_142260b40 local;
        void* item = holder->item;
        void* result = VM_Error_ctor(&local, 0x432, item);
        AS3_VM_ThrowTypeError(item, result);
        RefCounted_142260b40* refObj = local.refObj;
        if (--refObj->refCount == 0)
            GFx_ASStringNode_ReleaseNode((RefCounted_142264f20*)refObj);
    }
    else
    {
        GFx_DisplayObject_SetName(flagObj, arg3);
        self->flagObj->flags &= 0xfffd;
    }
}
}   // namespace f4m_142260b40

// @f4 0x142260c40
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::nextScene   as3_obj_display_movieclip.cpp:501
namespace f4m_142260c50 {
namespace Scaleform {
typedef size_t UPInt;

// Scaleform's reference-counting smart pointer.  src: PC_PDB_2019 (class name)
template <class C>
class Ptr {
public:
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }

    C* pObject;
};

namespace GFx {
    // A scene of a movie: name, then its first frame and frame count (0x38 bytes).  src: PC_PDB_2019 (class name)
    struct SceneInfo {
        uint8_t unk00[0x10];
        unsigned Offset;
        unsigned NumFrames;
        uint8_t unk18[0x38 - 0x18];
    };

    // src: PC_PDB_2019 (class and member names)
    class MovieDataDef {
    public:
        class LoadTaskData;
    };

    // MovieDataDef::LoadTaskData::GetScenes (bound in the shared symbol map)
    const SceneInfo* MovieDataDef_LoadTaskData_GetScenes(const MovieDataDef::LoadTaskData* data, UPInt* pcount);

    // The movie definition data chain a sprite reaches its scenes through.  Reasoned layout.
    struct MovieDataDefData {
        uint8_t unk00[0x40];
        Ptr<MovieDataDef::LoadTaskData> pData;
    };
    struct MovieDefImpl {
        MovieDataDefData* GetDataDef() const { return pDataDef.GetPtr(); }

        uint8_t unk00[0x18];
        Ptr<MovieDataDefData> pDataDef;
    };
    struct DefImpl {
        uint8_t unk00[0x38];
        MovieDefImpl* pDefImpl;
    };

    // The movie root's ActionScript side.  src: PC_PDB_2019 (class name)
    class ASMovieRootBase {
    public:
        virtual void vf000();
        virtual void vf008();
        virtual void vf010();
        virtual void vf018();
        virtual int GetAVMVersion() const;
    };

    // src: PC_PDB_2019 (class name).  Virtual slots this unit does not call are placeholders.
    class Sprite {
    public:
        virtual void vf000();
        virtual void vf008();
        virtual void vf010();
        virtual void vf018();
        virtual void vf020();
        virtual void vf028();
        virtual void vf030();
        virtual void vf038();
        virtual void vf040();
        virtual void vf048();
        virtual void vf050();
        virtual void vf058();
        virtual void vf060();
        virtual void vf068();
        virtual void vf070();
        virtual void vf078();
        virtual void vf080();
        virtual void vf088();
        virtual void vf090();
        virtual void vf098();
        virtual void vf0A0();
        virtual void vf0A8();
        virtual void vf0B0();
        virtual void vf0B8();
        virtual void vf0C0();
        virtual void vf0C8();
        virtual void vf0D0();
        virtual void vf0D8();
        virtual void vf0E0();
        virtual void vf0E8();
        virtual void vf0F0();
        virtual void vf0F8();
        virtual void vf100();
        virtual void vf108();
        virtual void vf110();
        virtual void vf118();
        virtual void vf120();
        virtual void vf128();
        virtual void vf130();
        virtual void vf138();
        virtual void vf140();
        virtual void vf148();
        virtual void vf150();
        virtual void vf158();
        virtual void vf160();
        virtual void vf168();
        virtual void vf170();
        virtual void vf178();
        virtual void vf180();
        virtual void vf188();
        virtual void vf190();
        virtual void vf198();
        virtual void vf1A0();
        virtual void vf1A8();
        virtual void vf1B0();
        virtual void vf1B8();
        virtual void vf1C0();
        virtual void vf1C8();
        virtual void vf1D0();
        virtual void vf1D8();
        virtual void vf1E0();
        virtual void vf1E8();
        virtual void vf1F0();
        virtual void vf1F8();
        virtual void vf200();
        virtual void vf208();
        virtual DefImpl* GetResourceMovieDef() const;
        virtual void vf218();
        virtual void vf220();
        virtual void vf228();
        virtual void vf230();
        virtual void vf238();
        virtual void vf240();
        virtual void vf248();
        virtual void vf250();
        virtual void vf258();
        virtual void vf260();
        virtual void vf268();
        virtual void vf270();
        virtual void vf278();
        virtual void vf280();
        virtual void vf288();
        virtual void vf290();
        virtual void vf298();
        virtual void vf2A0();
        virtual void vf2A8();
        virtual void vf2B0();
        virtual void vf2B8();
        virtual void vf2C0();
        virtual void vf2C8();
        virtual void vf2D0();
        virtual void vf2D8();
        virtual void vf2E0();
        virtual void vf2E8();
        virtual void vf2F0();
        virtual void vf2F8();
        virtual void vf300();
        virtual void vf308();
        virtual void vf310();
        virtual void vf318();
        virtual void vf320();
        virtual void vf328();
        virtual void vf330();
        virtual void vf338();
        virtual void vf340();
        virtual void vf348();
        virtual void vf350();
        virtual unsigned GetCurrentFrame() const;
        virtual void vf360();
        virtual void vf368();
        virtual void GotoFrame(unsigned targetFrameNumber);
        virtual unsigned GetFrameCount() const;
        virtual void vf380();
        virtual void vf388();
        virtual void SetPlayState(int s);

        uint8_t unk008[0x110 - 0x08];
        ASMovieRootBase* pASRoot;
    };

    namespace AS3 {
        class Value;

        namespace Instances {
            namespace fl_display {
                // src: PC_PDB_2019 (class name and member)
                class MovieClip {
                public:
                    void nextScene(const Value& result);

                    uint8_t unk00[0x60];
                    Sprite* pDispObj;
                };
            }
        }
    }
}
}

// src: PC_PDB_2019 0x142260c50
void Scaleform::GFx::AS3::Instances::fl_display::MovieClip::nextScene(const Value& result)
{
    Sprite* sprite = pDispObj;
    if (sprite->pASRoot->GetAVMVersion() == 2) {
        UPInt cnt = 0;
        const SceneInfo* scenes = MovieDataDef_LoadTaskData_GetScenes(sprite->GetResourceMovieDef()->pDefImpl->GetDataDef()->pData.GetPtr(), &cnt);
        const unsigned curFrame = sprite->GetCurrentFrame();
        for (UPInt i = 0; i < cnt; ++i) {
            if (curFrame >= scenes[i].Offset && curFrame < scenes[i].Offset + scenes[i].NumFrames && i + 1 < cnt) {
                const unsigned frameCount = sprite->GetFrameCount();
                if (scenes[i + 1].Offset < frameCount) {
                    sprite->GotoFrame(scenes[i + 1].Offset);
                    sprite->SetPlayState(0);
                }
            }
        }
    }
}
}   // namespace f4m_142260c50

// @f4 0x142260e70
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::opaqueBackgroundSet   as3_obj_display_displayobject.cpp:516
namespace f4m_142260e80 {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

class Value
{
public:
    enum { Kind_Mask = 0x1F, Kind_Undefined = 0, Kind_Null = 10, Kind_FirstObject = 12, Kind_LastObject = 15 };

    uint32_t GetKind() const { return flags & Kind_Mask; }
    bool IsObject() const { return GetKind() >= Kind_FirstObject && GetKind() <= Kind_LastObject; }
    bool IsUndefined() const { return GetKind() == Kind_Undefined; }
    bool IsNull() const { return (IsObject() || GetKind() == Kind_Null) && !pObject; }
    bool IsNullOrUndefined() const { return IsNull() || IsUndefined(); }

    uint32_t flags;
    uint64_t unk08;
    void* pObject;          // 0x10
    uint64_t unk18;
};

namespace Instances {
namespace fl_display {

class DisplayObject
{
public:
    void opaqueBackgroundSet(const Value& result, const Value& value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "opaqueBackground" (property setter of the ActionScript class flash.display.DisplayObject)
void DisplayObject::opaqueBackgroundSet(const Value&, const Value& value)
{
    if (!value.IsNullOrUndefined())
        pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method DisplayObject::opaqueBackgroundSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace f4m_142260e80

// @f4 0x142261370
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::parentGet   as3_obj_display_displayobject.cpp:524
namespace f4m_142261380 {
namespace Scaleform
{
template <typename T>
class Ptr
{
public:
    T* pObject;
};

namespace GFx
{
class DisplayObject;

class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmDisplayObjBase* ToAvmDispObj();
};

class DisplayObjectBase
{
public:
    void* vftable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    DisplayObjectBase* pParent;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t unk68;
    uint8_t unk6c;
    uint8_t AvmObjOffset;

    const AvmDisplayObjBase* GetAvmObjImpl() const
    {
        return reinterpret_cast<const AvmDisplayObjBase*>(
            reinterpret_cast<const char*>(this) + static_cast<size_t>(AvmObjOffset) * 4);
    }
};

class DisplayObject : public DisplayObjectBase
{
};

namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void* vftable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t RefCount;
    uint32_t unk24;

    void Release()
    {
        if (RefCount & 0x3fffff)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
};

template <typename T>
class SPtr
{
public:
    T* pObject;

    T* GetPtr() const
    {
        return ((uintptr_t)pObject & 1) ? (T*)((uintptr_t)pObject - 1) : pObject;
    }

    SPtr<T>& SetPtr(T* p);

    void Release()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
            {
                pObject = (T*)((uintptr_t)pObject - 1);
            }
            else
            {
                pObject->Release();
            }
            pObject = 0;
        }
    }
};

class PtrReleaseProxyBase
{
public:
    uint64_t unk00;
};

template <int Stat>
class PtrReleaseProxy : public PtrReleaseProxyBase
{
};

class Traits
{
public:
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
    int32_t TraitsType;
};

namespace Instances
{
namespace fl_events
{
class EventDispatcher : public RefCountBaseGC<328>
{
public:
    Traits* pTraits;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};
}  // namespace fl_events

namespace fl_display
{
class LoaderInfo;
class DisplayObjectContainer;

class DisplayObject : public fl_events::EventDispatcher
{
public:
    SPtr<LoaderInfo> pLoaderInfo;
    Ptr<GFx::DisplayObject> pDispObj;
    Ptr<PtrReleaseProxy<328> > pReleaseProxy;

    void parentGet(SPtr<DisplayObjectContainer>& result);
};

class DisplayObjectContainer : public DisplayObject
{
};
}  // namespace fl_display
}  // namespace Instances

class AvmDisplayObjBasePad
{
public:
    virtual ~AvmDisplayObjBasePad();
    Instances::fl_display::DisplayObject* pAS3RawPtr;
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

class AvmDisplayObj : public AvmDisplayObjBasePad, public GFx::AvmDisplayObjBase
{
public:
    Instances::fl_display::DisplayObject* GetAS3Obj() const
    {
        if (pAS3CollectiblePtr.pObject)
        {
            return pAS3CollectiblePtr.GetPtr();
        }
        return ((uintptr_t)pAS3RawPtr & 1) ? (Instances::fl_display::DisplayObject*)((uintptr_t)pAS3RawPtr - 1) : pAS3RawPtr;
    }
};
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x142261380
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::parentGet(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer>& result)
{
    GFx::DisplayObjectBase* parent = pDispObj.pObject->pParent;
    if (parent)
    {
        AS3::AvmDisplayObj* avmParent = static_cast<AS3::AvmDisplayObj*>(
            const_cast<GFx::AvmDisplayObjBase*>(parent->GetAvmObjImpl())->ToAvmDispObj());
        Instances::fl_display::DisplayObject* as3Parent = avmParent->GetAS3Obj();
        if (as3Parent && as3Parent->pTraits->TraitsType >= 0x18)
        {
            result.SetPtr(static_cast<DisplayObjectContainer*>(as3Parent));
            return;
        }
    }
    result.Release();
}
}   // namespace f4m_142261380

// @f4 0x142261bd0
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::prevScene   as3_obj_display_movieclip.cpp:564
namespace f4m_142261be0 {
namespace Scaleform {
typedef size_t UPInt;

// Scaleform's reference-counting smart pointer.  src: PC_PDB_2019 (class name)
template <class C>
class Ptr {
public:
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }

    C* pObject;
};

namespace GFx {
    // A scene of a movie: name, then its first frame and frame count (0x38 bytes).  src: PC_PDB_2019 (class name)
    struct SceneInfo {
        uint8_t unk00[0x10];
        unsigned Offset;
        unsigned NumFrames;
        uint8_t unk18[0x38 - 0x18];
    };

    // src: PC_PDB_2019 (class and member names)
    class MovieDataDef {
    public:
        class LoadTaskData;
    };

    // MovieDataDef::LoadTaskData::GetScenes (bound in the shared symbol map)
    const SceneInfo* MovieDataDef_LoadTaskData_GetScenes(const MovieDataDef::LoadTaskData* data, UPInt* pcount);

    // The movie definition data chain a sprite reaches its scenes through.  Reasoned layout.
    struct MovieDataDefData {
        uint8_t unk00[0x40];
        Ptr<MovieDataDef::LoadTaskData> pData;
    };
    struct MovieDefImpl {
        MovieDataDefData* GetDataDef() const { return pDataDef.GetPtr(); }

        uint8_t unk00[0x18];
        Ptr<MovieDataDefData> pDataDef;
    };
    struct DefImpl {
        uint8_t unk00[0x38];
        MovieDefImpl* pDefImpl;
    };

    // The movie root's ActionScript side.  src: PC_PDB_2019 (class name)
    class ASMovieRootBase {
    public:
        virtual void vf000();
        virtual void vf008();
        virtual void vf010();
        virtual void vf018();
        virtual int GetAVMVersion() const;
    };

    // src: PC_PDB_2019 (class name).  Virtual slots this unit does not call are placeholders.
    class Sprite {
    public:
        virtual void vf000();
        virtual void vf008();
        virtual void vf010();
        virtual void vf018();
        virtual void vf020();
        virtual void vf028();
        virtual void vf030();
        virtual void vf038();
        virtual void vf040();
        virtual void vf048();
        virtual void vf050();
        virtual void vf058();
        virtual void vf060();
        virtual void vf068();
        virtual void vf070();
        virtual void vf078();
        virtual void vf080();
        virtual void vf088();
        virtual void vf090();
        virtual void vf098();
        virtual void vf0A0();
        virtual void vf0A8();
        virtual void vf0B0();
        virtual void vf0B8();
        virtual void vf0C0();
        virtual void vf0C8();
        virtual void vf0D0();
        virtual void vf0D8();
        virtual void vf0E0();
        virtual void vf0E8();
        virtual void vf0F0();
        virtual void vf0F8();
        virtual void vf100();
        virtual void vf108();
        virtual void vf110();
        virtual void vf118();
        virtual void vf120();
        virtual void vf128();
        virtual void vf130();
        virtual void vf138();
        virtual void vf140();
        virtual void vf148();
        virtual void vf150();
        virtual void vf158();
        virtual void vf160();
        virtual void vf168();
        virtual void vf170();
        virtual void vf178();
        virtual void vf180();
        virtual void vf188();
        virtual void vf190();
        virtual void vf198();
        virtual void vf1A0();
        virtual void vf1A8();
        virtual void vf1B0();
        virtual void vf1B8();
        virtual void vf1C0();
        virtual void vf1C8();
        virtual void vf1D0();
        virtual void vf1D8();
        virtual void vf1E0();
        virtual void vf1E8();
        virtual void vf1F0();
        virtual void vf1F8();
        virtual void vf200();
        virtual void vf208();
        virtual DefImpl* GetResourceMovieDef() const;
        virtual void vf218();
        virtual void vf220();
        virtual void vf228();
        virtual void vf230();
        virtual void vf238();
        virtual void vf240();
        virtual void vf248();
        virtual void vf250();
        virtual void vf258();
        virtual void vf260();
        virtual void vf268();
        virtual void vf270();
        virtual void vf278();
        virtual void vf280();
        virtual void vf288();
        virtual void vf290();
        virtual void vf298();
        virtual void vf2A0();
        virtual void vf2A8();
        virtual void vf2B0();
        virtual void vf2B8();
        virtual void vf2C0();
        virtual void vf2C8();
        virtual void vf2D0();
        virtual void vf2D8();
        virtual void vf2E0();
        virtual void vf2E8();
        virtual void vf2F0();
        virtual void vf2F8();
        virtual void vf300();
        virtual void vf308();
        virtual void vf310();
        virtual void vf318();
        virtual void vf320();
        virtual void vf328();
        virtual void vf330();
        virtual void vf338();
        virtual void vf340();
        virtual void vf348();
        virtual void vf350();
        virtual unsigned GetCurrentFrame() const;
        virtual void vf360();
        virtual void vf368();
        virtual void GotoFrame(unsigned targetFrameNumber);
        virtual void vf378();
        virtual void vf380();
        virtual void vf388();
        virtual void SetPlayState(int s);

        uint8_t unk008[0x110 - 0x08];
        ASMovieRootBase* pASRoot;
    };

    namespace AS3 {
        class Value;

        namespace Instances {
            namespace fl_display {
                // src: PC_PDB_2019 (class name and member)
                class MovieClip {
                public:
                    void prevScene(const Value& result);

                    uint8_t unk00[0x60];
                    Sprite* pDispObj;
                };
            }
        }
    }
}
}

// src: PC_PDB_2019 0x142261be0
void Scaleform::GFx::AS3::Instances::fl_display::MovieClip::prevScene(const Value& result)
{
    Sprite* sprite = pDispObj;
    if (sprite->pASRoot->GetAVMVersion() == 2) {
        UPInt cnt = 0;
        const SceneInfo* scenes = MovieDataDef_LoadTaskData_GetScenes(sprite->GetResourceMovieDef()->pDefImpl->GetDataDef()->pData.GetPtr(), &cnt);
        const unsigned curFrame = sprite->GetCurrentFrame();
        for (UPInt i = 0; i < cnt; ++i) {
            if (curFrame >= scenes[i].Offset && curFrame < scenes[i].Offset + scenes[i].NumFrames && i > 0) {
                sprite->GotoFrame(scenes[i - 1].Offset);
                sprite->SetPlayState(0);
            }
        }
    }
}
}   // namespace f4m_142261be0

// @f4 0x142262240
// Scaleform::GFx::AS3::Instances::fl_display::Stage::removeEventListener   as3_obj_display_stage.cpp:589
namespace f4m_142262250 {
struct WatchedValue_142262250 {
    uint8_t unk00[0x2d0];     
    uint64_t value;           
};

struct Link_142262250 {
    uint8_t unk00[0x2d0];     
    WatchedValue_142262250* watched;  
};

struct Holder_142262250 {
    uint8_t unk00[0x80];      
    Link_142262250* link;     
};

struct CounterOwner_142262250 {
    uint8_t unk00[0x128];     
    uint32_t counter;         
};

struct Context_142262250 {
    uint8_t unk00[0x28];      
    Holder_142262250* holder; 
    uint8_t unk30[0x30];      
    CounterOwner_142262250* counterOwner; 
};

void fl_events_EventDispatcher_removeEventListener(Context_142262250* context, void* data, uint64_t* observed, void* userData, bool flag);

void fl_display_Stage_removeEventListener(Context_142262250* context, void* data, uint64_t* observed, void* userData, bool flag)
{
    fl_events_EventDispatcher_removeEventListener(context, data, observed, userData, flag);

    if (*observed == context->holder->link->watched->value)
        --context->counterOwner->counter;
}
}   // namespace f4m_142262250

// @f4 0x1422622a0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::rootGet   as3_obj_display_displayobject.cpp:549
namespace f4m_1422622b0 {
namespace Scaleform {
namespace GFx {

class DisplayObject;

namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    char pad00[0x20];
    mutable unsigned int RefCount;

private:
    void ReleaseInternal() const;

public:
    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr<T>& SetPtr(T* p);

    void Clear() {
        if (pObject) {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            } else {
                pObject->Release();
            }
            pObject = 0;
        }
    }
};

namespace Instances {
namespace fl_display {

class DisplayObject : public RefCountBaseGC<328> {};

}
}

class AvmDisplayObj {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d();
    virtual void CreateASInstance(bool b); // +0x70 = 0xE * 8

    Instances::fl_display::DisplayObject* f08;
    Instances::fl_display::DisplayObject* f10;

    GFx::DisplayObject* GetRoot();
};

}

class DisplayObject {
public:
    char pad00[0x6D];
    unsigned char AvmObjOffset;

    AS3::AvmDisplayObj* GetAvmObj() {
        return reinterpret_cast<AS3::AvmDisplayObj*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
    }
};

namespace AS3 {

struct DisplayObjInstance {
    char pad00[0x60];
    GFx::DisplayObject* pDispObj;

    void rootGet(SPtr<Instances::fl_display::DisplayObject>& result);
};

void DisplayObjInstance::rootGet(SPtr<Instances::fl_display::DisplayObject>& result) {
    AvmDisplayObj* avm = !pDispObj ? 0 : pDispObj->GetAvmObj();
    GFx::DisplayObject* root = avm->GetRoot();
    if (root) {
        AvmDisplayObj* rootAvm = root->GetAvmObj();
        if (rootAvm) {
            rootAvm->CreateASInstance(true);
            Instances::fl_display::DisplayObject* obj = rootAvm->f10;
            if (!obj)
                obj = rootAvm->f08;
            if (reinterpret_cast<unsigned __int64>(obj) & 1)
                obj = reinterpret_cast<Instances::fl_display::DisplayObject*>(reinterpret_cast<unsigned __int64>(obj) - 1);
            result.SetPtr(obj);
            return;
        }
    }
    result.Clear();
}

}
}
}
}   // namespace f4m_1422622b0

// @f4 0x142262fa0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::setChildIndex   as3_obj_display_displayobjectcontainer.cpp:393
namespace f4m_142262fb0 {
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

class DisplayObjectBase
{
public:
    char pad00[0x60];
};

class DisplayObject : public DisplayObjectBase
{
};

class DisplayObjContainer : public DisplayObject
{
public:
    char pad60[0xd];                    // 0x60
    unsigned char AvmOffset;            // 0x6d
    char pad6e[0xe0 - 0x6e];
    int NumChildren;                    // 0xe0
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eRangeError = 2006, eNullError = 2007 };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw()
        {
            ASStringNode* node = Message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        int ID;
        ASStringNode* Message;   // 0x08
    };

    void ThrowSecurityError(const Error& err) throw();
    void ThrowUninitializedError(const Error& err) throw();
};

class AvmDisplayObjBase
{
public:
    virtual void v0();
    char pad08[0x40];
};

class AvmInterface
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual AvmInterface* GetAvmObj();     // 0x28
};

class AvmDisplayObjContainer : public AvmDisplayObjBase, public AvmInterface
{
public:
    bool SetChildIndex(DisplayObjectBase* child, unsigned int index) throw();
};

class Value;

struct Traits_
{
    char pad00[0x80];
    VM* pVM;                // 0x80
};

namespace Instances { namespace fl_display {

class DisplayObject
{
public:
    char pad00[0x60];
    GFx::DisplayObject* pDispObj;   // 0x60
};

class DisplayObjectContainer
{
public:
    void setChildIndex(const Value& result, DisplayObject* child, long index);

    char pad00[0x28];
    Traits_* pTraits;                   // 0x28
    char pad30[0x30];
    GFx::DisplayObjContainer* pDispObj; // 0x60
};

// src: PC_PDB_2019 0x142262fb0
void DisplayObjectContainer::setChildIndex(const Value& result, DisplayObject* child, long index)
{
    if (!child)
    {
        VM& vm = *pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eNullError, vm));
    }
    else
    {
        GFx::DisplayObjContainer* container = pDispObj;
        if (index < 0 || index >= container->NumChildren)
        {
            VM& vm = *pTraits->pVM;
            vm.ThrowSecurityError(VM::Error(VM::eRangeError, vm));
        }
        else if (child->pDispObj)
        {
            AvmInterface* iface = reinterpret_cast<AvmInterface*>(reinterpret_cast<char*>(container) + (size_t)container->AvmOffset * 4)->GetAvmObj();
            AvmDisplayObjContainer* avm = static_cast<AvmDisplayObjContainer*>(iface);
            avm->SetChildIndex(child->pDispObj, index);
        }
    }
}

}}

} } }
}   // namespace f4m_142262fb0

// @f4 0x1422630a0
// Scaleform::GFx::AS3::Instances::fl_display::Stage::setOrientation   as3_obj_display_stage.cpp:607
namespace f4m_1422630b0 {
namespace Scaleform { namespace GFx { class ASString; namespace AS3 {
class Stage { public: void SetOrientation(const ASString&); };
}}}
struct StageBinding { unsigned char unknown[0x60]; Scaleform::GFx::AS3::Stage* stage; };

void fl_display_Stage_setOrientation(StageBinding* self, void*, const Scaleform::GFx::ASString& orientation)
{
    self->stage->SetOrientation(orientation);
}
}   // namespace f4m_1422630b0

// @f4 0x142263950
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::startDrag   as3_obj_display_sprite.cpp:210
namespace f4m_142263960 {
namespace Scaleform
{
namespace GFx
{
struct InteractiveObject;
struct MovieImpl;

struct ASMovieRootBase
{
    uint8_t pad00[0x10];
    MovieImpl* pMovieImpl; // +0x10
};

struct InteractiveObject
{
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
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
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
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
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
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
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
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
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
    virtual void v4a();
    virtual void v4b();
    virtual void v4c();
    virtual void v4d();
    virtual void v4e();
    virtual void v4f();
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
    virtual void v5a();
    virtual void v5b();
    virtual void v5c();
    virtual void v5d();
    virtual void v5e();
    virtual void v5f();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual int CheckAdvanceStatus(bool playingNow); // +0x338

    uint8_t pad08[0x18];
    ASMovieRootBase* pASRoot; // +0x20
    uint8_t pad28[0x90];
    uint32_t Flags;           // +0xb8

    void GFx_InteractiveObject_AddToOptimizedPlayList(); // AddToOptimizedPlayList

    bool IsOptAdvListFlagSet() const { return (static_cast<uint8_t>(Flags >> 21) & 1) != 0; }
    bool IsNoAdvanceLocalFlagSet() const { return (static_cast<uint8_t>(Flags >> 22) & 1) != 0; }

    void ModifyOptimizedPlayListLocal()
    {
        bool playingNow = IsOptAdvListFlagSet() && !IsNoAdvanceLocalFlagSet();
        int res = CheckAdvanceStatus(playingNow);
        if (res == -1)
            Flags |= 0x400000u;
        else if (res == 1)
            GFx_InteractiveObject_AddToOptimizedPlayList();
    }
};

struct MovieImpl
{
    struct DragState
    {
        InteractiveObject* pCharacter; // +0x00
        void* pUnk08;                  // +0x08
        bool LockCenter;               // +0x10
        bool Bound;                    // +0x11
        float BoundLT_x;               // +0x14
        float BoundLT_y;               // +0x18
        float BoundRB_x;               // +0x1c
        float BoundRB_y;               // +0x20
        float CenterDelta_x;           // +0x24
        float CenterDelta_y;           // +0x28
        uint32_t MouseIndex;           // +0x2c

        DragState()
            : pUnk08(0)
            , LockCenter(false)
            , Bound(false)
            , BoundLT_x(0.0f)
            , BoundLT_y(0.0f)
            , BoundRB_x(0.0f)
            , BoundRB_y(0.0f)
            , CenterDelta_x(0.0f)
            , CenterDelta_y(0.0f)
            , MouseIndex(~0u)
        {
        }

        void MovieImpl_DragState_InitCenterDelta(bool lockCenter, uint32_t mouseIndex); // InitCenterDelta
    };

    bool GFx_MovieImpl_IsDragging(uint32_t mouseIndex) const; // IsDragging
    void GFx_MovieImpl_SetDragState(const DragState& st);       // SetDragState
};

namespace AS3
{
class Value;

namespace Instances
{
namespace fl_geom
{
struct Rectangle
{
    uint8_t pad00[0x40];
    double height; // +0x40
    double width;  // +0x48
    double x;      // +0x50
    double y;      // +0x58
};
} // namespace fl_geom

namespace fl_display
{
struct Sprite
{
    uint8_t pad00[0x60];
    InteractiveObject* pDispObj; // +0x60

    void startDrag(const Value& result, bool lockCenter, fl_geom::Rectangle* bounds);
};

// src: PC_PDB_2019 0x142263960
void Sprite::startDrag(const Value&, bool lockCenter, fl_geom::Rectangle* bounds)
{
    MovieImpl* pmovie = pDispObj->pASRoot->pMovieImpl;
    if (!pmovie->GFx_MovieImpl_IsDragging(0))
    {
        MovieImpl::DragState st;
        if (bounds)
        {
            float x = static_cast<float>(bounds->x);
            float y = static_cast<float>(bounds->y);
            st.Bound = true;
            st.BoundLT_x = x * 20.0f;
            st.BoundLT_y = y * 20.0f;
            st.BoundRB_x = static_cast<float>(x + bounds->width) * 20.0f;
            st.BoundRB_y = static_cast<float>(y + bounds->height) * 20.0f;
        }
        st.pCharacter = pDispObj;
        st.MovieImpl_DragState_InitCenterDelta(lockCenter, 0);
        pmovie->GFx_MovieImpl_SetDragState(st);
        InteractiveObject* obj = pDispObj;
        int res = obj->CheckAdvanceStatus(obj->IsOptAdvListFlagSet() && !obj->IsNoAdvanceLocalFlagSet());
        switch (res)
        {
        case -1:
            obj->Flags |= 0x400000u;
            break;
        case 1:
            obj->GFx_InteractiveObject_AddToOptimizedPlayList();
            break;
        }
    }
}
} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142263960

// @f4 0x142263bb0
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::swapChildren   as3_obj_display_displayobjectcontainer.cpp:415
namespace f4m_142263bc0 {
struct ASStringNode_142263bc0
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint32_t refCount;                    
};

struct Error_142263bc0
{
    uint64_t unk00;                       
    ASStringNode_142263bc0* stringNode;   
};

struct VMHolder_142263bc0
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
    void* vm;                             
};

struct Slot_142263bc0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void* getObject();
};

struct Thing_142263bc0
{
    uint32_t entries[0x1b];               
    uint8_t unk6c;                        
    uint8_t index;                        
};

struct AvmContainer_142263bc0;

struct Child_142263bc0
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
    void* displayObject;                  
};

struct Container_142263bc0
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint64_t unk18;                       
    uint64_t unk20;                       
    VMHolder_142263bc0* vmHolder;         
    uint64_t unk30;                       
    uint64_t unk38;                       
    uint64_t unk40;                       
    uint64_t unk48;                       
    uint64_t unk50;                       
    uint64_t unk58;                       
    Thing_142263bc0* thing;               
};

extern Error_142263bc0* VM_Error_ctor(Error_142263bc0* error, uint32_t id, void* vm);
extern void AS3_VM_ThrowTypeError(void* vm, Error_142263bc0* error);
extern void GFx_ASStringNode_ReleaseNode(ASStringNode_142263bc0* node);
extern bool AS3_AvmDisplayObjContainer_SwapChildren(AvmContainer_142263bc0* container, void* child1, void* child2);

static inline void throwUninitialized_142263bc0(Container_142263bc0* container)
{
    VMHolder_142263bc0* holder = container->vmHolder;
    void* vm = holder->vm;
    Error_142263bc0 error;
    Error_142263bc0* errorPtr = VM_Error_ctor(&error, 0x7d7, vm);
    AS3_VM_ThrowTypeError(vm, errorPtr);
    ASStringNode_142263bc0* node = error.stringNode;
    if (--node->refCount == 0)
        GFx_ASStringNode_ReleaseNode(node);
}

// src: PC_PDB_2019 0x142263bc0
void fl_display_DisplayObjectContainer_swapChildren(Container_142263bc0* container, uint32_t result, Child_142263bc0* child1, Child_142263bc0* child2)
{
    Thing_142263bc0* thing = container->thing;

    if (child1 == 0)
    {
        throwUninitialized_142263bc0(container);
        return;
    }

    if (child2 == 0)
    {
        throwUninitialized_142263bc0(container);
        return;
    }

    if (child1->displayObject == 0 || child2->displayObject == 0)
        return;

    AvmContainer_142263bc0* avm;
    if (thing != 0)
    {
        uint8_t index = thing->index;
        Slot_142263bc0* slot = reinterpret_cast<Slot_142263bc0*>(&thing->entries[index]);
        void* obj = slot->getObject();
        if (obj != 0)
            avm = reinterpret_cast<AvmContainer_142263bc0*>(reinterpret_cast<char*>(obj) - 0x48);
        else
            avm = 0;
    }
    else
        avm = 0;

    AS3_AvmDisplayObjContainer_SwapChildren(avm, child1->displayObject, child2->displayObject);
}
}   // namespace f4m_142263bc0

// @f4 0x142263c60
// Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::swapChildrenAt   as3_obj_display_displayobjectcontainer.cpp:434
namespace f4m_142263c70 {
// src: PC_PDB_2019 0x142263c70

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

    void ReleaseNode() throw();
    void Release() throw() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

namespace AS3 {

class Value {
public:
    unsigned long Flags;
    uint32_t pad04;
    uint64_t Bonus;
    uint64_t value[2];
};

class VM {
public:
    enum ErrorID {
        eParamRangeError = 2006
    };

    class Error {
    public:
        uint64_t ID;
        ASStringNode* pNode;

        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() {
            pNode->Release();
        }
    };

    void ThrowSecurityError(const Error& err) throw();
};

class Traits {
public:
    uint8_t pad00[0x80];
    VM* pVM;
};

class AvmDispContainerBase {
public:
    virtual ~AvmDispContainerBase();
};

class AvmDisplayObjBase {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual AvmDispContainerBase* ToAvmDispContainerBase() throw();
};

class AvmDisplayObjContainer {
public:
    uint8_t pad00[0x48];
    AvmDispContainerBase base;

    bool SwapChildrenAt(unsigned int index1, unsigned int index2) throw();
};

class DisplayObjectContainerImpl {
public:
    uint8_t pad00[0x6D];
    uint8_t AvmObjOffset;
    uint8_t pad6E[0x72];
    int32_t NumChildren;
};

namespace Instances {
namespace fl_display {

class DisplayObjectContainer {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x30];
    DisplayObjectContainerImpl* pDispObj;

    void swapChildrenAt(const Value& result, long index1, long index2);
};

void DisplayObjectContainer::swapChildrenAt(const Value& result, long index1, long index2) {
    (void)result;
    DisplayObjectContainerImpl* pObj = pDispObj;
    if (index1 < 0 || index1 >= pObj->NumChildren || index2 < 0 || index2 >= pObj->NumChildren) {
        VM* vm = pTraits->pVM;
        vm->ThrowSecurityError(VM::Error(VM::eParamRangeError, *vm));
        return;
    }

    AvmDisplayObjBase* pAvm = reinterpret_cast<AvmDisplayObjBase*>(
        reinterpret_cast<uint8_t*>(pObj) + static_cast<size_t>(pObj->AvmObjOffset) * 4);
    AvmDispContainerBase* pContBase = pAvm->ToAvmDispContainerBase();
    AvmDisplayObjContainer* pCont = pContBase
        ? reinterpret_cast<AvmDisplayObjContainer*>(reinterpret_cast<uint8_t*>(pContBase) - 0x48)
        : 0;
    pCont->SwapChildrenAt(static_cast<unsigned int>(index1), static_cast<unsigned int>(index2));
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142263c70

// @f4 0x142264f50
// Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath::windingSet   as3_obj_display_graphicspath.cpp:69
namespace f4m_142264f60 {
struct RefCounted_142264f20;

struct RefCountedName_142264f60
{
    const char* name;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct ObjectHolder_142264f60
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
    void* unk80;
};

struct Manager_142264f60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    ObjectHolder_142264f60* holder;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    RefCountedName_142264f60* current;
};

struct LookupResult_142264f60
{
    void* unk00;
    RefCountedName_142264f60* result;
};
void GFx_ASStringNode_ReleaseNode(RefCounted_142264f20*);
struct ErrorHolder_142262160;
struct ManagerChild_142262160;
void* VM_Error_ctor(ErrorHolder_142262160*, int, ManagerChild_142262160*);
void AS3_VM_ThrowArgumentError(void* arg, void* value);

void fl_display_GraphicsPath_windingSet(Manager_142264f60* manager, void* unused, RefCountedName_142264f60** objectOut)
{
    RefCountedName_142264f60* object = *objectOut;
    const char* name = object->name;

    if (strcmp(name, "evenOdd") == 0 || strcmp(name, "nonZero") == 0)
    {
        ++object->refCount;
        RefCountedName_142264f60* previous = manager->current;
        if (--previous->refCount == 0)
            GFx_ASStringNode_ReleaseNode((RefCounted_142264f20*)previous);
        manager->current = object;
        return;
    }

    LookupResult_142264f60 result;
    void* arg = manager->holder->unk80;
    void* value = VM_Error_ctor(reinterpret_cast<ErrorHolder_142262160*>(&result), 0x7df, reinterpret_cast<ManagerChild_142262160*>(arg));
    AS3_VM_ThrowArgumentError(arg, value);
    RefCountedName_142264f60* released = result.result;
    if (--released->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefCounted_142264f20*)released);
}
}   // namespace f4m_142264f60

// @f4 0x142b1d990
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b1d9a0 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b1d9a0
