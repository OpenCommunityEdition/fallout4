#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1422e9ac0
// Scaleform::Ptr<Scaleform::GFx::ResourceLib>::Ptr<Scaleform::GFx::ResourceLib>   sf_refcount.h:397
namespace f4m_1422e9ad0 {
void Scaleform_RefCountImpl_AddRef(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* Scaleform_Ptr_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_1422e9ad0

// @f4 0x1422e9b90
// Scaleform::GFx::DrawTextImpl::DrawTextImpl   gfx_drawtext.cpp:360
namespace f4m_1422e9ba0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    Object7* m10; // +0x10
    Object6* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0xc];
    Object4* m18; // +0x18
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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void* vf15(void*);
};

struct Object4
{
    uint8_t pad0[0x70];
    Object5* m70; // +0x70
};

struct Object5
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
    virtual void* vf10(int, int);
};

struct Object6
{
    uint8_t pad0[0x8];
    __int64 m8; // +0x8
};

struct Object7
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    Object9* m18; // +0x18
};

struct Object8
{
    void* m0; // +0x0
};

struct Object9
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    void* m20; // +0x20
};

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee86b0[];
void* Scaleform_RefCountImpl_Release(void*);
Object8* GFx_StateBag_GetLog(void*, void*);
void* ContextImpl_Context_createEntryHelper(void*, void*);
void* ContextImpl_Entry_destroyHelper(void*);
void* TreeText_NodeData_ctor(void*);
void* Render_TreeText_Init(void*, void*, void*, void*);

void* GFx_DrawTextImpl_ctor(Object* apArg1, Object2* apArg2)
{
    void* tmp;
    apArg1->m8 = 1;
    apArg1->m0 = DAT_142ee86b0;
    if (apArg2 != 0)
    {
        ++apArg2->m8;
    }
    apArg1->m10 = (Object7*)apArg2;
    apArg1->m18 = 0;
    void* result = Scaleform_Memory_pGlobalHeap->vf15(apArg1);
    apArg1->m20 = result;
    Object4* value2 = apArg2->m18;
    void* result2 = apArg2->m18->m70->vf10(0xb0, 0);
    if (result2 != 0)
    {
        TreeText_NodeData_ctor(result2);
    }
    void* result4 = ContextImpl_Context_createEntryHelper(&value2->m70, result2);
    if (apArg1->m18 != 0)
    {
        void* value6 = apArg1->m18;
        if (--apArg1->m18->m8 == 0)
        {
            ContextImpl_Entry_destroyHelper(value6);
        }
    }
    (&apArg1->m18)[0] = (Object6*)result4;
    Object8* result6 = (Object8*)(GFx_StateBag_GetLog(&apArg1->m10->m10, &tmp));
    Render_TreeText_Init(apArg1->m18, apArg1->m10->m18->m18, apArg1->m10->m18->m20, result6->m0);
    if (tmp != 0)
    {
        Scaleform_RefCountImpl_Release(tmp);
    }
    return apArg1;
}
}   // namespace f4m_1422e9ba0

// @f4 0x1422ea7f0
// Scaleform::GFx::DrawTextManagerImpl::DrawTextManagerImpl   gfx_drawtext.cpp:50
namespace f4m_1422ea800 {
// src: PC_PDB_2019 0x1422ea800

// The Scaleform draw-text manager and the pieces its constructor initialises are not part of the
// shared headers, so the shapes this constructor touches are declared here.

namespace Scaleform
{

class MemoryHeap;

template <typename T>
class Ptr
{
public:
    Ptr() : m_ptr(0) {}
    Ptr(T* p) : m_ptr(p) {}

    T* m_ptr;  // 0x00
};

namespace Render
{

class TreeRoot;

namespace Text
{
class Allocator;
}

namespace ContextImpl
{

// The render context the manager draws through; only its size and its heap-taking constructor
// matter here.
class Context
{
public:
    Context(MemoryHeap* p);

    void* m_data[34];  // 0x00: opaque render state
};

template <typename T>
class DisplayHandle
{
public:
    DisplayHandle(T* p = 0) : m_root(p) {}

    T* m_root;  // 0x00
};

}  // namespace ContextImpl
}  // namespace Render

namespace GFx
{

class StateBagImpl;
class MovieDef;
class FontManager;
class FontManagerStates;
class ResourceWeakLib;
class LoaderImpl;

class DrawTextManager
{
public:
    class TextParams
    {
    public:
        TextParams();

        unsigned char m_size[40];  // 0x00
    };
};

class DrawTextManagerImpl
{
public:
    DrawTextManagerImpl();

    Ptr<Render::TreeRoot> pRootNode;                        // 0x00
    Ptr<StateBagImpl> pStateBag;                            // 0x08
    Ptr<MovieDef> pMovieDef;                                // 0x10
    Ptr<Render::Text::Allocator> pTextAllocator;            // 0x18
    Ptr<FontManager> pFontManager;                          // 0x20
    Ptr<FontManagerStates> pFontStates;                     // 0x28
    Ptr<ResourceWeakLib> pWeakLib;                          // 0x30
    DrawTextManager::TextParams DefaultTextParams;          // 0x38
    Ptr<LoaderImpl> pLoaderImpl;                            // 0x60
    unsigned char RTFlags;                                  // 0x68
    Render::ContextImpl::Context RenderContext;             // 0x70
    Render::ContextImpl::DisplayHandle<Render::TreeRoot> DispHandle;  // 0x180
};

}  // namespace GFx
}  // namespace Scaleform

// The heap the render context allocates through.
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

Scaleform::GFx::DrawTextManagerImpl::DrawTextManagerImpl()
    : pRootNode(0),
      pStateBag(0),
      pMovieDef(0),
      pTextAllocator(0),
      pFontManager(0),
      pFontStates(0),
      pWeakLib(0),
      DefaultTextParams(),
      pLoaderImpl(0),
      RTFlags(0),
      RenderContext(Scaleform_Memory_pGlobalHeap),
      DispHandle(0)
{
}
}   // namespace f4m_1422ea800

// @f4 0x1422ea860
// Scaleform::GFx::DrawTextManager::TextParams::TextParams   gfx_drawtext.cpp:629
namespace f4m_1422ea870 {
namespace Scaleform {

class String {
public:
    void* pData;

    String();
    void operator=(const char* str);
};

namespace Render {

class Color {
public:
    union {
        uint32_t Raw;
        struct {
            uint8_t Blue;
            uint8_t Green;
            uint8_t Red;
            uint8_t Alpha;
        } Channels;
    };

    Color() {}
    Color(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255) {
        Channels.Red = r;
        Channels.Green = g;
        Channels.Blue = b;
        Channels.Alpha = a;
    }
};

} // namespace Render

namespace GFx {

class DrawText {
public:
    enum Alignment {
        Align_Left = 0,
        Align_Right = 1,
        Align_Center = 2,
        Align_Justify = 3
    };
    enum VAlignment {
        VAlign_Top = 0,
        VAlign_Center = 1,
        VAlign_Bottom = 2
    };
    enum FontStyle {
        Normal = 0,
        Bold = 1,
        Italic = 2,
        BoldItalic = 3
    };
};

class DrawTextManager {
public:
    struct TextParams {
        Scaleform::Render::Color TextColor;
        Scaleform::GFx::DrawText::Alignment HAlignment;
        Scaleform::GFx::DrawText::VAlignment VAlignment;
        Scaleform::GFx::DrawText::FontStyle FontStyle;
        float FontSize;
        Scaleform::String FontName;
        bool Underline;
        bool Multiline;
        bool WordWrap;

        TextParams();
    };
};

} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422ea870
Scaleform::GFx::DrawTextManager::TextParams::TextParams()
{
    TextColor = Scaleform::Render::Color(0, 0, 0, 255);
    HAlignment = Scaleform::GFx::DrawText::Align_Left;
    VAlignment = Scaleform::GFx::DrawText::VAlign_Top;
    FontStyle = Scaleform::GFx::DrawText::Normal;
    FontSize = 12.0f;
    FontName = "Times New Roman";
    Underline = false;
    Multiline = true;
    WordWrap = true;
}
}   // namespace f4m_1422ea870

// @f4 0x1422ea920
// Scaleform::GFx::DrawTextImpl::~DrawTextImpl   gfx_drawtext.cpp:368
namespace f4m_1422ea930 {
extern uint8_t DAT_142ee86b0[];
extern uint8_t DAT_142ee8530[];

void Scaleform_RefCountNTSImplCore_dtor(void* obj);
void Scaleform_RefCountNTSImpl_Release(void* obj);
void ContextImpl_Entry_destroyHelper(void* obj);
void Render_TreeContainer_Remove(void* container, uint64_t depth, uint64_t flags);

namespace Scaleform {
namespace GFx {

class DrawTextImpl {
public:
    virtual ~DrawTextImpl();

    uint8_t pad08[0x8];
    void* pDrawTextCtxt;
    void* pTextNode;
    void* pHeap;
};

uint32_t GFx_DrawTextImpl_GetDepth(const DrawTextImpl* obj);

// src: PC_PDB_2019 0x1422ea930
DrawTextImpl::~DrawTextImpl()
{
    *reinterpret_cast<void**>(this) = DAT_142ee86b0;
    uint32_t depth = GFx_DrawTextImpl_GetDepth(this);
    if (depth != 0xFFFFFFFFu) {
        void* context = pDrawTextCtxt;
        void* container = *reinterpret_cast<void**>(static_cast<uint8_t*>(context) + 0x18);
        Render_TreeContainer_Remove(*reinterpret_cast<void**>(container), depth, 1u);
    }
    void* node = pTextNode;
    if (node) {
        if (--*reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(node) + 8) == 0) {
            ContextImpl_Entry_destroyHelper(node);
        }
    }
    void* context = pDrawTextCtxt;
    if (context) {
        Scaleform_RefCountNTSImpl_Release(context);
    }
    *reinterpret_cast<void**>(this) = DAT_142ee8530;
    Scaleform_RefCountNTSImplCore_dtor(this);
}

}
}
}   // namespace f4m_1422ea930

// @f4 0x1422ea990
// Scaleform::GFx::DrawTextManager::~DrawTextManager   gfx_drawtext.cpp:608
namespace f4m_1422ea9a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    Object3* m20; // +0x20
};

struct Object2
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
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142eae6e8[];
extern unsigned char DAT_142ee8680[];
extern unsigned char DAT_142ee8688[];
void Scaleform_RefCountNTSImplCore_dtor(Object*);
void GFx_DrawTextManagerImpl_dtor(void*);

void GFx_DrawTextManager_dtor(Object* apArg1)
{
    void* value = apArg1->m18;
    apArg1->m0 = DAT_142ee8680;
    apArg1->m10 = DAT_142ee8688;
    if (value != 0)
    {
        GFx_DrawTextManagerImpl_dtor(value);
        Scaleform_Memory_pGlobalHeap->vf12(value);
    }
    apArg1->m20->vf8();
    apArg1->m10 = DAT_142eae6e8;
    Scaleform_RefCountNTSImplCore_dtor(apArg1);
}
}   // namespace f4m_1422ea9a0

// @f4 0x1422eaa00
// Scaleform::GFx::DrawTextManagerImpl::~DrawTextManagerImpl   gfx_drawtext.cpp:53
namespace f4m_1422eaa10 {
namespace Scaleform
{
	// Memory heap; only the free slot is used here.
	class MemoryHeap
	{
	public:
		virtual void Slot00() throw();
		virtual void Slot01() throw();
		virtual void Slot02() throw();
		virtual void Slot03() throw();
		virtual void Slot04() throw();
		virtual void Slot05() throw();
		virtual void Slot06() throw();
		virtual void Slot07() throw();
		virtual void Slot08() throw();
		virtual void Slot09() throw();
		virtual void Slot10() throw();
		virtual void Slot11() throw();
		virtual void Free(void* p) throw();
	};
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
	// Thread-safe reference count with a virtual destructor.
	class RefCountVImpl
	{
	public:
		// Scaleform::RefCountVImpl::Release
		void Scaleform_RefCountImpl_Release() throw();

		void Release()
		{
			Scaleform_RefCountImpl_Release();
		}
	};

	// Reference count for objects used from one thread.
	class RefCountNTSImpl
	{
	public:
		// Scaleform::RefCountNTSImpl::Release
		void Scaleform_RefCountNTSImpl_Release() throw();

		void Release()
		{
			Scaleform_RefCountNTSImpl_Release();
		}
	};

	template <class T>
	class Ptr
	{
	public:
		T* pObject;

		~Ptr()
		{
			if (pObject)
				pObject->Release();
		}

		void Clear()
		{
			if (pObject)
				pObject->Release();
			pObject = 0;
		}
	};

	// Reference-counted string; the low two bits of the data pointer hold the heap type.
	class String
	{
	public:
		struct DataDesc
		{
			unsigned __int64 Size;	// 00
			long RefCount;			// 08
		};

		unsigned __int64 HeapTypeBits;

		DataDesc* GetData() const
		{
			return reinterpret_cast<DataDesc*>(HeapTypeBits & ~3ull);
		}

		~String()
		{
			DataDesc* data = GetData();
			if (_InterlockedDecrement(&data->RefCount) == 0)
				Scaleform_Memory_pGlobalHeap->Free(data);
		}
	};

	namespace Render
	{
		namespace ContextImpl
		{
			// Node shared with the render thread.
			class Entry
			{
			public:
				void* pContext;				// 00
				unsigned __int64 RefCount;	// 08

				// Scaleform::Render::ContextImpl::Entry::destroyHelper
				void ContextImpl_Entry_destroyHelper() throw();

				void Release()
				{
					if (--RefCount == 0)
						ContextImpl_Entry_destroyHelper();
				}
			};

			class Context
			{
			public:
				unsigned __int64 State[0x110 / 8];

				// Scaleform::Render::ContextImpl::Context::Shutdown
				void ContextImpl_Context_Shutdown(bool waitFlag) throw();
				// Scaleform::Render::ContextImpl::Context::~Context
				void ContextImpl_Context_dtor() throw();
			};

			// Shared handle data of a render-thread object.
			class HandleData : public RefCountVImpl
			{
			};

			class RTHandle
			{
			public:
				HandleData* pData;

				void Clear()
				{
					if (pData)
						pData->Release();
					pData = 0;
				}

				// Scaleform::Render::ContextImpl::RTHandle::~RTHandle
				void ContextImpl_RTHandle_dtor() throw();
			};
		}

		class TreeRoot : public ContextImpl::Entry
		{
		};

		namespace Text
		{
			class Allocator : public RefCountNTSImpl
			{
			};
		}
	}

	namespace GFx
	{
		class StateBagImpl : public RefCountVImpl
		{
		};

		// Movie definition; released as a Resource.
		class MovieDef
		{
		public:
			// Scaleform::GFx::Resource::Release
			void GFx_Resource_Release() throw();

			void Release()
			{
				GFx_Resource_Release();
			}
		};

		class FontManager : public RefCountVImpl
		{
		};

		class FontManagerStates : public RefCountNTSImpl
		{
		};

		class ResourceWeakLib : public RefCountVImpl
		{
		};

		class LoaderImpl : public RefCountVImpl
		{
		};

		// Text formatting used when a call gives none.
		struct TextParams
		{
			unsigned TextColor;		// 00
			int HAlignment;			// 04
			int VAlignment;			// 08
			int FontStyle;			// 0C
			float FontSize;			// 10
			char pad14[0x04];
			String FontName;		// 18
			bool Underline;			// 20
			bool Multiline;			// 21
			bool WordWrap;			// 22
			int Leading;			// 24
		};

		class DrawTextManagerImpl
		{
		public:
			Ptr<Render::TreeRoot> pRootNode;				// 000
			Ptr<StateBagImpl> pStateBag;					// 008
			Ptr<MovieDef> pMovieDef;						// 010
			Ptr<Render::Text::Allocator> pTextAllocator;	// 018
			Ptr<FontManager> pFontManager;					// 020
			Ptr<FontManagerStates> pFontStates;				// 028
			Ptr<ResourceWeakLib> pWeakLib;					// 030
			TextParams DefaultTextParams;					// 038
			Ptr<LoaderImpl> pLoaderImpl;					// 060
			unsigned char RTFlags;							// 068
			Render::ContextImpl::Context RenderContext;		// 070
			Render::ContextImpl::RTHandle DispHandle;		// 180

			~DrawTextManagerImpl() throw();
		};
	}
}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1422eaa10
DrawTextManagerImpl::~DrawTextManagerImpl() throw()
{
	DispHandle.Clear();
	pRootNode.Clear();
	RenderContext.ContextImpl_Context_Shutdown(true);
	DispHandle.ContextImpl_RTHandle_dtor();
	RenderContext.ContextImpl_Context_dtor();
}
}   // namespace f4m_1422eaa10

// @f4 0x1422eabb0
// Scaleform::Ptr<Scaleform::GFx::ResourceWeakLib>::operator=   sf_refcount.h:462
namespace f4m_1422eabc0 {
// src: PC_PDB_2019 0x1422eabc0
namespace Scaleform
{
	namespace GFx
	{
		class ResourceWeakLib;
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

	template class Ptr<GFx::ResourceWeakLib>;
}
}   // namespace f4m_1422eabc0

// @f4 0x1422eabf0
// Scaleform::Ptr<Scaleform::Render::TreeText>::operator=   sf_refcount.h:462
namespace f4m_1422eac00 {
// Scaleform::Ptr<Scaleform::Render::TreeText> const& Scaleform::Ptr<Scaleform::Render::TreeText>::operator=(Scaleform::Render::TreeText& src)
// src: PC_PDB_2019 0x1422eac00
namespace Scaleform { namespace Render {

class ContextImpl
{
public:
    class Entry
    {
    public:
        void* pad;
        __int64 RefCount;
        void Release()
        {
            if (--RefCount == 0)
                destroyHelper();
        }
    protected:
        void destroyHelper();
    };
};

class TreeText : public ContextImpl::Entry
{
};

}

struct Ptr_1422eac00
{
    Render::TreeText* pObject;
    const Ptr_1422eac00& Scaleform_Ptr_op_assign(Render::TreeText& src);
};

const Ptr_1422eac00& Ptr_1422eac00::Scaleform_Ptr_op_assign(Render::TreeText& src)
{
    if (pObject)
        pObject->Release();
    pObject = &src;
    return *this;
}

}
}   // namespace f4m_1422eac00

// @f4 0x1422eac40
// Scaleform::GFx::DrawTextManager::TextParams::operator=
namespace f4m_1422eac50 {
namespace Scaleform {

class String {
public:
    void operator=(const String& src);

    void* pData;
};

namespace Render {

class Color {
public:
    union {
        uint32_t Raw;
        struct {
            uint8_t Blue;
            uint8_t Green;
            uint8_t Red;
            uint8_t Alpha;
        } Channels;
    };
};

}

namespace GFx {

class DrawText {
public:
    enum Alignment {
        Align_Left,
        Align_Right,
        Align_Center,
        Align_Justify
    };
    enum VAlignment {
        VAlign_Top,
        VAlign_Center,
        VAlign_Bottom
    };
    enum FontStyle {
        Normal,
        Bold,
        Italic,
        BoldItalic
    };
};

class DrawTextManager {
public:
    struct TextParams {
        TextParams& operator=(const TextParams& other);

        Render::Color TextColor;           // 00
        DrawText::Alignment HAlignment;    // 04
        DrawText::VAlignment VAlignment;   // 08
        DrawText::FontStyle FontStyle;     // 0C
        float FontSize;                    // 10
        String FontName;                   // 18
        bool Underline;                    // 20
        bool Multiline;                    // 21
        bool WordWrap;                     // 22
    };
};

// src: PC_PDB_2019 0x1422eac50
DrawTextManager::TextParams& DrawTextManager::TextParams::operator=(const TextParams& other)
{
    TextColor = other.TextColor;
    HAlignment = other.HAlignment;
    VAlignment = other.VAlignment;
    FontStyle = other.FontStyle;
    FontSize = other.FontSize;
    FontName = other.FontName;
    Underline = other.Underline;
    Multiline = other.Multiline;
    WordWrap = other.WordWrap;
    return *this;
}

}
}
}   // namespace f4m_1422eac50

// @f4 0x1422eacc0
// Scaleform::RefCountBaseNTS<Scaleform::GFx::DrawText,325>::`scalar deleting destructor'
namespace f4m_1422eacd0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseNTS_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422eacd0

// @f4 0x1422ead00
// Scaleform::RefCountBaseNTS<Scaleform::GFx::DrawTextManager,2>::`scalar deleting destructor'
namespace f4m_1422ead10 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseNTS_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422ead10

// @f4 0x1422ead40
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountNTSImpl,325>::`scalar deleting destructor'
namespace f4m_1422ead50 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422ead50

// @f4 0x1422ead80
// Scaleform::GFx::DrawText::`scalar deleting destructor'
namespace f4m_1422ead90 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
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

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142ee8530[];
void Scaleform_RefCountNTSImplCore_dtor(Object*, int);

void* GFx_DrawText_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ee8530;
    Scaleform_RefCountNTSImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422ead90

// @f4 0x1422eadd0
// Scaleform::GFx::DrawTextImpl::`scalar deleting destructor'
namespace f4m_1422eade0 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void GFx_DrawTextImpl_dtor(void*, int);

void* GFx_DrawTextImpl_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GFx_DrawTextImpl_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422eade0

// @f4 0x1422eae10
// Scaleform::GFx::DrawTextManager::`scalar deleting destructor'
namespace f4m_1422eae20 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void GFx_DrawTextManager_dtor(void*, int);

void* GFx_DrawTextManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GFx_DrawTextManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422eae20

// @f4 0x1422eae50
// Scaleform::GFx::DrawTextManagerImpl::`scalar deleting destructor'
namespace f4m_1422eae60 {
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void GFx_DrawTextManagerImpl_dtor(void*, int);

void* GFx_DrawTextManagerImpl_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GFx_DrawTextManagerImpl_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1422eae60

// @f4 0x1422eae90
// Scaleform::GFx::DrawTextManager::Capture   gfx_drawtext.cpp:977
namespace f4m_1422eaea0 {
extern void ContextImpl_Context_Capture(uint64_t);
extern uint64_t ContextImpl_Context_HasChanges(uint64_t);

void GFx_DrawTextManager_Capture(int64_t argument1,char argument2)
{
  char value1;

  if (argument2 != '\0') {
    value1 = (char)ContextImpl_Context_HasChanges((uint64_t)(*(int64_t *)(argument1 + 0x18) + 0x70));
    if (value1 == '\0') {
      return;
    }
  }
  ContextImpl_Context_Capture((uint64_t)(*(int64_t *)(argument1 + 0x18) + 0x70));
  return;
}
}   // namespace f4m_1422eaea0

// @f4 0x1422eafb0
// Scaleform::GFx::DrawTextImpl::ClearFilters   gfx_drawtext.cpp:314
namespace f4m_1422eafc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_ClearFilters(void*);

void GFx_DrawTextImpl_ClearFilters(Object* apArg1)
{
    Render_TreeText_ClearFilters(apArg1->m18);
}
}   // namespace f4m_1422eafc0

// @f4 0x1422eafc0
// Scaleform::MemoryHeap::CreateHeap   sf_memoryheap.h:368
namespace f4m_1422eafd0 {
namespace Scaleform {
class MemoryHeap {
public:
    struct HeapDesc {
        HeapDesc(unsigned flags, size_t minAlign, size_t granularity, size_t reserve, size_t threshold, size_t limit, size_t heapId, size_t arena)
            : Flags(flags), MinAlign(minAlign), Granularity(granularity), Reserve(reserve), Threshold(threshold), Limit(limit), HeapId(heapId), Arena(arena) {}
        unsigned Flags;
        size_t MinAlign, Granularity, Reserve, Threshold, Limit, HeapId, Arena;
    };
    virtual ~MemoryHeap();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    MemoryHeap* CreateHeap(const char* name, unsigned flags, size_t minAlign, size_t granularity, size_t reserve, size_t threshold, size_t limit, size_t heapId, size_t arena);
};
}

// src: PC_PDB_2019 0x1422eafd0
Scaleform::MemoryHeap* Scaleform::MemoryHeap::CreateHeap(const char* name, unsigned flags, size_t minAlign, size_t granularity, size_t reserve, size_t threshold, size_t limit, size_t heapId, size_t arena) {
    HeapDesc desc(flags, minAlign, granularity, reserve, threshold, limit, heapId, arena);
    return CreateHeap(name, desc);
}
}   // namespace f4m_1422eafd0

// @f4 0x1422eb110
// Scaleform::GFx::DrawTextManager::CreateHtmlText   gfx_drawtext.cpp:761
namespace f4m_1422eb120 {
struct DrawTextImpl;
typedef DrawTextImpl DrawText;
class DrawTextManager;
struct TextParams;
struct TreeContainer;
struct AllocInfo;
class MemoryHeap;

namespace Render
{
template <class T>
struct Rect
{
    uint8_t data[sizeof(T) * 4];
};
}

extern "C" DrawTextImpl* GFx_DrawTextImpl_ctor(void* allocation, DrawTextManager* manager);
extern "C" void* Render_TreeText_GetDocView(void* node);
extern "C" void GFx_DrawTextManager_SetTextParams(DrawTextManager* manager, void* docView, const TextParams* params, const void* textFormat, const void* paragraphFormat);
extern "C" bool Render_TreeContainer_Add(TreeContainer* container, void* node);
extern "C" bool Render_TreeContainer_Insert(TreeContainer* container, uint64_t depth, void* node);

struct AllocInfo
{
    uint32_t statId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

struct TextParams
{
    uint8_t data[1];
};

struct TreeContainer
{
    uint8_t data[1];
};

struct DrawTextImpl
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void SetText(const char* text, uint64_t length);
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void SetViewRect(const Render::Rect<float>& viewRect);

    uint8_t base[0x10];
    void* pNode;
    uint8_t tail[0x8];
};

struct DrawTextManagerImpl
{
    TreeContainer* pRoot;
    uint8_t pad[0x30];
    TextParams defaultParams;
};

class DrawTextManager
{
public:
    DrawText* GFx_DrawTextManager_CreateHtmlText(const char* putf8Str, const Render::Rect<float>& viewRect, const TextParams* ptxtParams, uint32_t depth);

private:
    uint8_t base[0x18];
    DrawTextManagerImpl* pImpl;
    MemoryHeap* pHeap;
};

DrawText* DrawTextManager::GFx_DrawTextManager_CreateHtmlText(const char* putf8Str, const Render::Rect<float>& viewRect, const TextParams* ptxtParams, uint32_t depth)
{
    void* allocation = pHeap->Alloc(sizeof(DrawTextImpl), 0);
    DrawTextImpl* ptext = allocation ? GFx_DrawTextImpl_ctor(allocation, this) : 0;
    ptext->SetViewRect(viewRect);
    if (ptxtParams == 0)
        ptxtParams = &pImpl->defaultParams;
    void* docView = Render_TreeText_GetDocView(ptext->pNode);
    GFx_DrawTextManager_SetTextParams(this, docView, ptxtParams, 0, 0);
    ptext->SetText(putf8Str, (uint64_t)-1);
    if (depth == 0xffffffffu)
        Render_TreeContainer_Add(pImpl->pRoot, ptext->pNode);
    else
        Render_TreeContainer_Insert(pImpl->pRoot, depth, ptext->pNode);
    return ptext;
}
}   // namespace f4m_1422eb120

// @f4 0x1422eb540
// Scaleform::GFx::DrawTextManager::CreateText   gfx_drawtext.cpp:722
namespace f4m_1422eb550 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x18];
    Object4* m18;
    Object2* m20;

    Object3* GFx_DrawTextManager_CreateText(void* putf8Str, void* __restrict viewRect, void* ptxtParams, unsigned int depth);
};

struct Object2
{
    virtual void vf1();
    virtual void vf0() throw();
    virtual void vf3();
    virtual void vf2();
    virtual void vf6();
    virtual void vf5();
    virtual void vf7();
    virtual void vf4();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(unsigned int, int32_t);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(void*, __int64);
    virtual void vf4();
    virtual void vf6();
    virtual void vf8();
    virtual void vf5();
    virtual void vf7();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf13();
    virtual void vf12();
    virtual void vf14();
    virtual void vf15();
    virtual void vf18();
    virtual void vf16();
    virtual void vf17();
    virtual void* vf19(void*);
    uint8_t pad8[0x10];
    void* __restrict m18;
};

struct Object4
{
    void* __restrict m0;
    uint8_t pad8[0x30];
    bool m38;
};

void* Render_TreeContainer_Add(void*, void*);
void* Render_TreeContainer_Insert(void*, uint64_t, void*);
Object3* GFx_DrawTextImpl_ctor(void*, void*);
void* GFx_DrawTextManager_SetTextParams(void*, void*, void*, int32_t, __int64);
void* Render_TreeText_GetDocView(void*);

Object3* Object::GFx_DrawTextManager_CreateText(void* putf8Str, void* __restrict viewRect, void* ptxtParams, unsigned int depth)
{
    void* result = m20->vf10(0x28, 0);
    Object3* value4;
    if (result != nullptr)
    {
        value4 = GFx_DrawTextImpl_ctor(result, this);
    }
    else
    {
        value4 = 0;
    }
    value4->vf19(viewRect);
    value4->vf3(putf8Str, -1);
    if (ptxtParams == 0)
    {
        ptxtParams = &m18->m38;
    }
    GFx_DrawTextManager_SetTextParams(this, Render_TreeText_GetDocView(value4->m18), ptxtParams, 0, 0);
    if (depth == -1)
    {
        Render_TreeContainer_Add(m18->m0, value4->m18);
    }
    else
    {
        Render_TreeContainer_Insert(m18->m0, depth, value4->m18);
    }
    return value4;
}
}   // namespace f4m_1422eb550

// @f4 0x1422eb720
// Scaleform::GFx::DrawTextManager::CreateText   gfx_drawtext.cpp:717
namespace f4m_1422eb730 {
struct Object2_1422eb730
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
    virtual void* unk50(uint32_t size, uint32_t alignment);
};

struct Object_1422eb730
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Object2_1422eb730* allocator;
};

void GFx_DrawTextImpl_ctor(void* memory, Object_1422eb730* object);

void GFx_DrawTextManager_CreateText_2(Object_1422eb730* object)
{
    void* memory = object->allocator->unk50(0x28, 0);
    if (memory != 0)
        GFx_DrawTextImpl_ctor(memory, object);
}
}   // namespace f4m_1422eb730

// @f4 0x1422eb7a0
// Scaleform::GFx::DrawTextImpl::GetAAMode   gfx_drawtext.cpp:301
namespace f4m_1422eb7b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_GetAAMode(void*);

void GFx_DrawTextImpl_GetAAMode(Object* apArg1)
{
    Render_TreeText_GetAAMode(apArg1->m18);
}
}   // namespace f4m_1422eb7b0

// @f4 0x1422eb7b0
// Scaleform::GFx::DrawTextImpl::GetAlignment   gfx_drawtext.cpp:229
namespace f4m_1422eb7c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_GetAlignment(void*);

void GFx_DrawTextImpl_GetAlignment(Object* apArg1)
{
    Render_TreeText_GetAlignment(apArg1->m18);
}
}   // namespace f4m_1422eb7c0

// @f4 0x1422eb7c0
// Scaleform::GFx::DrawTextImpl::GetBackgroundColor   gfx_drawtext.cpp:252
namespace f4m_1422eb7d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_GetBackgroundColor(void*, void*);

void* GFx_DrawTextImpl_GetBackgroundColor(Object* apArg1, void* apArg2)
{
    Render_TreeText_GetBackgroundColor(apArg1->m18, apArg2);
    return apArg2;
}
}   // namespace f4m_1422eb7d0

// @f4 0x1422eb7e0
// Scaleform::GFx::DrawTextImpl::GetBorderColor   gfx_drawtext.cpp:246
namespace f4m_1422eb7f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_GetBorderColor(void*, void*);

void* GFx_DrawTextImpl_GetBorderColor(Object* apArg1, void* apArg2)
{
    Render_TreeText_GetBorderColor(apArg1->m18, apArg2);
    return apArg2;
}
}   // namespace f4m_1422eb7f0

// @f4 0x1422eb800
// Scaleform::GFx::DrawTextImpl::GetCxform   gfx_drawtext.cpp:175
namespace f4m_1422eb810 {
struct HeapPageLookup_1422eb810;

struct HeapRegion_1422eb810 {
    uint8_t unk00[0x20];
    HeapPageLookup_1422eb810* lookup;  
};

struct HeapPageLookup_1422eb810 {
    uint8_t unk00[0x28];
    void* slots[1];                    
};

struct HeapSlotOwner_1422eb810 {
    uint8_t unk00[0x50];
    uint8_t payload[1];                
};

struct Holder_1422eb810 {
    uint8_t unk00[0x18];
    void* block;                       
};

uint8_t* GFx_DrawTextImpl_GetCxform(Holder_1422eb810* holder)
{
    uintptr_t address = (uintptr_t)holder->block;
    HeapRegion_1422eb810* region = (HeapRegion_1422eb810*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner_1422eb810* owner = (HeapSlotOwner_1422eb810*)region->lookup->slots[(uint32_t)index];
    return owner->payload;
}
}   // namespace f4m_1422eb810

// @f4 0x1422eb840
// Scaleform::GFx::DrawTextManager::GetDefaultTextParams   gfx_drawtext.cpp:648
namespace f4m_1422eb850 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};


void* GFx_DrawTextManager_GetDefaultTextParams(Object* apArg1)
{
    return &apArg1->m18->m38;
}
}   // namespace f4m_1422eb850

// @f4 0x1422eb850
// Scaleform::GFx::DrawTextImpl::GetDepth   gfx_drawtext.cpp:328
namespace f4m_1422eb860 {
// src: PC_PDB_2019 0x1422eb860 (function name)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        class TreeNode;

        // src: PDB 1.10.155 (class, members pNodes, pData, ArrayData; GetSize, GetAt)
        class TreeNodeArray
        {
        public:
            struct ArrayData
            {
                int RefCount;
                size_t Size;
                TreeNode* pNodes[2];
            };

            union
            {
                TreeNode* pNodes[2];
                size_t pData[2];
            };

            static bool hasArrayDataBit(size_t data) { return (data & 1) != 0; }
            static ArrayData* toArrayData(size_t data) { return (ArrayData*)(data & ~(size_t)1); }

            bool hasArrayData() const { return hasArrayDataBit(pData[0]); }
            ArrayData* getArrayData() const { return toArrayData(pData[0]); }

            size_t GetSize() const
            {
                if (!pNodes[0])
                    return 0;
                if (hasArrayData())
                    return getArrayData()->Size;
                return pNodes[1] ? 2 : 1;
            }

            TreeNode* GetAt(size_t index) const
            {
                TreeNode* const* nodes;
                if (hasArrayData())
                {
                    ArrayData* data = getArrayData();
                    nodes = data->pNodes;
                }
                else
                {
                    nodes = pNodes;
                }
                return nodes[index];
            }
        };

        namespace ContextImpl
        {
            // src: PDB 1.10.155 (class)
            class EntryData
            {
            public:
                unsigned char unknown000[0x90];
            };

            struct SnapshotPage
            {
                unsigned char unknown000[0x28];
                EntryData* pData[72];
            };

            struct EntryPage;

            // src: PDB 1.10.155 (class)
            class Entry
            {
            public:
                const EntryData* GetReadOnlyDataBase() const;

                unsigned char unknown000[0x38];
            };

            struct EntryPage
            {
                unsigned char unknown000[0x20];
                SnapshotPage* pSnapshotPage;
                unsigned char unknown028[0x10];
                Entry Entries[72];
            };

            inline const EntryData* Entry::GetReadOnlyDataBase() const
            {
                EntryPage* page = (EntryPage*)(((size_t)this) & ~(size_t)0xfff);
                unsigned index = unsigned(this - &page->Entries[0]);
                return page->pSnapshotPage->pData[index];
            }
        }

        // src: PDB 1.10.155 (class, base Entry)
        class TreeNode : public ContextImpl::Entry
        {
        };

        // src: PDB 1.10.155 (class, base TreeNode, nested NodeData with Children, GetReadOnlyData, GetAt, GetSize)
        class TreeContainer : public TreeNode
        {
        public:
            class NodeData : public ContextImpl::EntryData
            {
            public:
                TreeNodeArray Children;
            };

            const NodeData* GetReadOnlyData() const
            {
                return static_cast<const NodeData*>(GetReadOnlyDataBase());
            }

            TreeNode* GetAt(size_t index) const { return GetReadOnlyData()->Children.GetAt(index); }
            size_t GetSize() const { return GetReadOnlyData()->Children.GetSize(); }
        };

        // src: PDB 1.10.155 (class, base TreeContainer)
        class TreeRoot : public TreeContainer
        {
        };

        // src: PDB 1.10.155 (class, base TreeNode)
        class TreeText : public TreeNode
        {
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (class, member pRootNode)
        class DrawTextManagerImpl
        {
        public:
            Render::TreeRoot* pRootNode;
        };

        // src: PDB 1.10.155 (class, member pImpl)
        class DrawTextManager
        {
        public:
            unsigned char unknown000[0x18];
            DrawTextManagerImpl* pImpl;
        };

        // src: PDB 1.10.155 (class, members pDrawTextCtxt, pTextNode; GetDepth)
        class DrawTextImpl
        {
        public:
            virtual unsigned GetDepth() const;

            unsigned char unknown008[8];
            DrawTextManager* pDrawTextCtxt;
            Render::TreeText* pTextNode;
        };

        unsigned DrawTextImpl::GetDepth() const
        {
            size_t n = pDrawTextCtxt->pImpl->pRootNode->GetSize();
            for (size_t i = 0; i < n; ++i)
            {
                if (pDrawTextCtxt->pImpl->pRootNode->GetAt(i) == pTextNode)
                    return unsigned(i);
            }
            return ~0u;
        }
    }
}
}   // namespace f4m_1422eb860

// @f4 0x1422eb950
// Scaleform::GFx::DrawTextManager::GetDisplayHandle   gfx_drawtext.cpp:988
namespace f4m_1422eb960 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x180];
    unsigned char m180; // +0x180
};


void* GFx_DrawTextManager_GetDisplayHandle(Object* apArg1)
{
    return &apArg1->m18->m180;
}
}   // namespace f4m_1422eb960

// @f4 0x1422eb960
// Scaleform::GFx::DrawTextImpl::GetDocView   gfx_drawtext.cpp:350
namespace f4m_1422eb970 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_GetDocView(void*);

void GFx_DrawTextImpl_GetDocView(Object* apArg1)
{
    Render_TreeText_GetDocView(apArg1->m18);
}
}   // namespace f4m_1422eb970

// @f4 0x1422eb970
// Scaleform::MemoryHeap::GetFlags   sf_memoryheap.h:382
namespace f4m_1422eb980 {
// src: PC_PDB_2019 0x1422eb980
namespace Scaleform {
class MemoryHeap {
public:
    unsigned int GetFlags() const;
};
}

unsigned int Scaleform::MemoryHeap::GetFlags() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x38);
}
}   // namespace f4m_1422eb980

// @f4 0x1422eb980
// Scaleform::GFx::DrawTextManager::GetFontManager   gfx_drawtext.cpp:945
namespace f4m_1422eb990 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};


void* GFx_DrawTextManager_GetFontManager(Object* apArg1)
{
    return apArg1->m18->m20;
}
}   // namespace f4m_1422eb990

// @f4 0x1422eb990
// Scaleform::GFx::DrawTextManager::GetFontManagerStates   gfx_drawtext.cpp:950
namespace f4m_1422eb9a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};


void* GFx_DrawTextManager_GetFontManagerStates(Object* apArg1)
{
    return apArg1->m18->m28;
}
}   // namespace f4m_1422eb9a0

// @f4 0x1422eb9a0
// Scaleform::GFx::StateBag::GetFontProvider   gfx_loader.h:1390
namespace f4m_1422eb9b0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* GFx_StateBag_GetFontProvider(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x16);
    return apArg2;
}
}   // namespace f4m_1422eb9b0

// @f4 0x1422eb9c0
// Scaleform::GFx::DrawTextImpl::GetHtmlText   gfx_drawtext.cpp:142
namespace f4m_1422eb9d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_GetHtmlText(void*, void*);

void* GFx_DrawTextImpl_GetHtmlText(Object* apArg1, void* apArg2)
{
    Render_TreeText_GetHtmlText(apArg1->m18, apArg2);
    return apArg2;
}
}   // namespace f4m_1422eb9d0

// @f4 0x1422ebf50
// Scaleform::GFx::DrawTextImpl::GetMatrix   gfx_drawtext.cpp:163
namespace f4m_1422ebf60 {
struct Matrix2F {
    float M[2][4];
};

struct NodeData {
    char pad00[0x10];
    Matrix2F Mat; // +0x10
};

struct DataTable {
    char pad00[0x28];
    NodeData* Items[1]; // +0x28
};

struct Page {
    char pad00[0x20];
    DataTable* pTable; // +0x20
    char pad28[0x10];
    char Nodes[1]; // +0x38
};

struct TreeNode {
    char pad00[0x38];

    const NodeData* GetReadOnlyData() const {
        unsigned __int64 addr = reinterpret_cast<unsigned __int64>(this);
        Page* page = reinterpret_cast<Page*>(addr & ~static_cast<unsigned __int64>(0xFFF));
        unsigned int idx = static_cast<unsigned int>((reinterpret_cast<const char*>(this) - page->Nodes) / static_cast<__int64>(sizeof(TreeNode)));
        return page->pTable->Items[idx];
    }
};

class Obj_1422ebf60 {
public:
    char pad00[0x18];
    TreeNode* pNode; // +0x18

    Matrix2F GetMatrix_1422ebf60() const;
};

Matrix2F Obj_1422ebf60::GetMatrix_1422ebf60() const {
    const Matrix2F& src = pNode->GetReadOnlyData()->Mat;
    Matrix2F m;
    m.M[0][0] = src.M[0][0];
    m.M[0][1] = src.M[0][1];
    m.M[0][2] = src.M[0][2];
    m.M[0][3] = src.M[0][3] * 0.05f;
    m.M[1][0] = src.M[1][0];
    m.M[1][1] = src.M[1][1];
    m.M[1][2] = src.M[1][2];
    m.M[1][3] = src.M[1][3] * 0.05f;
    return m;
}
}   // namespace f4m_1422ebf60

// @f4 0x1422ec080
// Scaleform::GFx::DrawTextManager::GetStateBagImpl   gfx_drawtext.cpp:935
namespace f4m_1422ec090 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class DrawTextManager;

class StateBag
{
public:
    virtual void unknown000();
};

class DrawTextManagerImpl
{
public:
    uint8_t unknown000[8];
    DrawTextManager* manager;
};

class ObjectBase
{
public:
    virtual void unknown000();
    DrawTextManagerImpl* pImpl;
};

class DrawTextManager : public ObjectBase, public StateBag
{
public:
    uint8_t unknown018[0x10];
};

}
}

Scaleform::GFx::StateBag* GFx_DrawTextManager_GetStateBagImpl(const Scaleform::GFx::DrawTextManager* object)
{
    Scaleform::GFx::DrawTextManager* manager = object->pImpl->manager;
    if (manager != NULL)
        return manager;
    return NULL;
}
}   // namespace f4m_1422ec090

// @f4 0x1422ec0a0
// Scaleform::GFx::DrawTextImpl::GetText   gfx_drawtext.cpp:107
namespace f4m_1422ec0b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_GetText(void*, void*);

void* GFx_DrawTextImpl_GetText(Object* apArg1, void* apArg2)
{
    Render_TreeText_GetText(apArg1->m18, apArg2);
    return apArg2;
}
}   // namespace f4m_1422ec0b0

// @f4 0x1422ec5f0
// Scaleform::GFx::DrawTextImpl::GetVAlignment   gfx_drawtext.cpp:238
namespace f4m_1422ec600 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_GetVAlignment(void*);

void GFx_DrawTextImpl_GetVAlignment(Object* apArg1)
{
    Render_TreeText_GetVAlignment(apArg1->m18);
}
}   // namespace f4m_1422ec600

// @f4 0x1422ec600
// Scaleform::GFx::DrawTextManager::IsBeginDisplayInvokedFlagSet   gfx_drawtext.cpp:624
namespace f4m_1422ec610 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};


int GFx_DrawTextManager_IsBeginDisplayInvokedFlagSet(Object* apArg1)
{
    return apArg1->m18->m68 & 1;
}
}   // namespace f4m_1422ec610

// @f4 0x1422ec610
// Scaleform::GFx::DrawTextImpl::IsMultiline   gfx_drawtext.cpp:209
namespace f4m_1422ec620 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_IsMultiline(void*);

void GFx_DrawTextImpl_IsMultiline(Object* apArg1)
{
    Render_TreeText_IsMultiline(apArg1->m18);
}
}   // namespace f4m_1422ec620

// @f4 0x1422ec620
// Scaleform::GFx::DrawTextManager::IsShutdownRenderingComplete   gfx_drawtext.cpp:1003
namespace f4m_1422ec630 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

void ContextImpl_Context_IsShutdownComplete(void*);

void GFx_DrawTextManager_IsShutdownRenderingComplete(Object* apArg1)
{
    ContextImpl_Context_IsShutdownComplete(&apArg1->m18->m70);
}
}   // namespace f4m_1422ec630

// @f4 0x1422ec630
// Scaleform::GFx::DrawTextManagerImpl::IsShutdownRenderingComplete   gfx_drawtext.cpp:68
namespace f4m_1422ec640 {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

void ContextImpl_Context_IsShutdownComplete(void*);

void GFx_DrawTextManagerImpl_IsShutdownRenderingComplete(Object* apArg1)
{
    ContextImpl_Context_IsShutdownComplete(&apArg1->m70);
}
}   // namespace f4m_1422ec640

// @f4 0x1422ec640
// Scaleform::GFx::DrawTextImpl::IsVisible   gfx_drawtext.cpp:346
namespace f4m_1422ec650 {
struct Node_1422ec650;

struct ChunkHeader_1422ec650
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    struct ChunkTable_1422ec650* table;
};

struct ChunkTable_1422ec650
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Node_1422ec650* slots[1];
};

struct Node_1422ec650
{
    uint16_t unk00;
    uint16_t unk02;
    uint16_t unk04;
    uint16_t unk06;
    uint16_t unk08;
    uint16_t flags0a;
};

struct Holder_1422ec650
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Node_1422ec650* node;
};

bool GFx_DrawTextImpl_IsVisible(Holder_1422ec650* holder)
{
    Node_1422ec650* node = holder->node;
    uintptr_t address = (uintptr_t)node;
    ChunkHeader_1422ec650* chunk = (ChunkHeader_1422ec650*)(address & 0xfffffffffffff000);
    int64_t offset = (int64_t)(address - (uintptr_t)chunk - 0x38);
    int64_t index = offset / 56;
    Node_1422ec650* entry = chunk->table->slots[(uint32_t)index];
    return (entry->flags0a & 1) != 0;
}
}   // namespace f4m_1422ec650

// @f4 0x1422ec690
// Scaleform::GFx::DrawTextImpl::IsWordWrap   gfx_drawtext.cpp:220
namespace f4m_1422ec6a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_IsWordWrap(void*);

void GFx_DrawTextImpl_IsWordWrap(Object* apArg1)
{
    Render_TreeText_IsWordWrap(apArg1->m18);
}
}   // namespace f4m_1422ec6a0

// @f4 0x1422ec6a0
// Scaleform::Render::Text::DocView::ParseHtml   text_docview.h:407
namespace f4m_1422ec6b0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
struct ArrayDefaultPolicy;
template <class T, int SID, class SizePolicy>
class ArrayDH;

namespace Render {
namespace Text {
class StyledText
{
public:
    struct HTMLImageTagInfo;
};
class StyleManagerBase;
class TextFormat;
class ParagraphFormat;

class DocView
{
public:
    void ParseHtml(const char* putf8Str, unsigned __int64 utf8Len, ArrayDH<StyledText::HTMLImageTagInfo, 2, ArrayDefaultPolicy>* pimgInfoArr, const StyleManagerBase* pstyleMgr, const TextFormat* defTxtFmt, const ParagraphFormat* defParaFmt);
};
}
}
}

void Text_DocView_ParseHtml(void*, const char*, unsigned __int64, int, void*, const void*, const void*, const void*);

namespace Scaleform {
namespace Render {
namespace Text {
// src: PC_PDB_2019 0x1422ec6b0
void DocView::ParseHtml(const char* putf8Str, unsigned __int64 utf8Len, ArrayDH<StyledText::HTMLImageTagInfo, 2, ArrayDefaultPolicy>* pimgInfoArr, const StyleManagerBase* pstyleMgr, const TextFormat* defTxtFmt, const ParagraphFormat* defParaFmt)
{
    Text_DocView_ParseHtml(this, putf8Str, utf8Len, 0, pimgInfoArr, pstyleMgr, defTxtFmt, defParaFmt);
}
}
}
}
}   // namespace f4m_1422ec6b0

// @f4 0x1422ecd30
// Scaleform::GFx::DrawTextImpl::SetAAMode   gfx_drawtext.cpp:296
namespace f4m_1422ecd40 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_SetAAMode(void*);

void GFx_DrawTextImpl_SetAAMode(Object* apArg1)
{
    Render_TreeText_SetAAMode(apArg1->m18);
}
}   // namespace f4m_1422ecd40

// @f4 0x1422ecd40
// Scaleform::GFx::DrawTextImpl::SetAlignment   gfx_drawtext.cpp:225
namespace f4m_1422ecd50 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_SetAlignment(void*);

void GFx_DrawTextImpl_SetAlignment(Object* apArg1)
{
    Render_TreeText_SetAlignment(apArg1->m18);
}
}   // namespace f4m_1422ecd50

// @f4 0x1422ecd50
// Scaleform::GFx::DrawTextImpl::SetBackgroundColor   gfx_drawtext.cpp:249
namespace f4m_1422ecd60 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_SetBackgroundColor(void*);

void GFx_DrawTextImpl_SetBackgroundColor(Object* apArg1)
{
    Render_TreeText_SetBackgroundColor(apArg1->m18);
}
}   // namespace f4m_1422ecd60

// @f4 0x1422ecd60
// Scaleform::GFx::DrawTextManager::SetBeginDisplayInvokedFlag   gfx_drawtext.cpp:614
namespace f4m_1422ecd70 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
namespace GFx
{

struct DrawTextManagerImpl
{
    uint8_t unknown000[0x68];
    uint8_t unknown068;
};

class DrawTextManager
{
public:
    uint8_t unknown000[0x18];
    DrawTextManagerImpl* pImpl;
};

}
}

void GFx_DrawTextManager_SetBeginDisplayInvokedFlag(Scaleform::GFx::DrawTextManager* object, bool v)
{
    Scaleform::GFx::DrawTextManagerImpl* impl = object->pImpl;
    if (v)
        impl->unknown068 |= 1;
    else
        impl->unknown068 &= 0xfe;
}
}   // namespace f4m_1422ecd70

// @f4 0x1422ecd80
// Scaleform::GFx::DrawTextImpl::SetBorderColor   gfx_drawtext.cpp:243
namespace f4m_1422ecd90 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_SetBorderColor(void*);

void GFx_DrawTextImpl_SetBorderColor(Object* apArg1)
{
    Render_TreeText_SetBorderColor(apArg1->m18);
}
}   // namespace f4m_1422ecd90

// @f4 0x1422ecd90
// Scaleform::GFx::DrawTextManager::SetCaptureThread   gfx_drawtext.cpp:993
namespace f4m_1422ecda0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

void ContextImpl_Context_SetCaptureThreadId(void*);

void GFx_DrawTextManager_SetCaptureThread(Object* apArg1)
{
    ContextImpl_Context_SetCaptureThreadId(&apArg1->m18->m70);
}
}   // namespace f4m_1422ecda0

// @f4 0x1422ecda0
// Scaleform::GFx::DrawTextImpl::SetColor   gfx_drawtext.cpp:180
namespace f4m_1422ecdb0 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_SetColor(void*, void*);

void GFx_DrawTextImpl_SetColor(Object2* apArg1, Object* apArg2)
{
    int tmp;
    void* value = apArg1->m18;
    tmp = apArg2->m0;
    Render_TreeText_SetColor(value, &tmp);
}
}   // namespace f4m_1422ecdb0

// @f4 0x1422ecdc0
// Scaleform::GFx::DrawTextImpl::SetCxform   gfx_drawtext.cpp:171
namespace f4m_1422ecdd0 {
// src: PC_PDB_2019 0x1422ecdd0
namespace Scaleform {
namespace GFx { class DrawTextImpl; }
namespace Render {

// A color transform matrix: four rows of two factors.
class __declspec(align(16)) Cxform
{
public:
    float M[4][2];
};

namespace ContextImpl {

class Entry
{
public:
    virtual ~Entry();

    friend class GFx::DrawTextImpl;

protected:
    // Returns the entry's data block, made writable for the given tree node data type.
    class EntryData* getWritableData(unsigned type);
};

class EntryData
{
public:
    virtual ~EntryData();

private:
    unsigned char Padding[0x48];
};

} // ContextImpl

class TreeText : public ContextImpl::Entry
{
public:
    class Data : public ContextImpl::EntryData
    {
    public:
        // The text node's color transform.
        Cxform Cxform;
    };
};

} // Render

namespace GFx {

class DrawText
{
public:
    virtual void SetCxform(Render::Cxform const& cx);

protected:
    void* pContext;
};

class DrawTextImpl : public DrawText
{
public:
    virtual void SetCxform(Render::Cxform const& cx);

protected:
    void*              pDrawTextCtxt;
    Render::TreeText*  pTextNode;
    void*              pHeap;
};

void DrawTextImpl::SetCxform(Render::Cxform const& cx)
{
    Render::TreeText::Data* pdata =
        (Render::TreeText::Data*)pTextNode->getWritableData(2);
    pdata->Cxform = cx;
}

} // GFx
} // Scaleform
}   // namespace f4m_1422ecdd0

// @f4 0x1422ecdf0
// Scaleform::GFx::DrawTextManager::SetDefaultTextParams   gfx_drawtext.cpp:642
namespace f4m_1422ece00 {
struct SourceData_1422ece00
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20;
    uint8_t unk21;
    uint8_t unk22;
};

struct TargetData_1422ece00
{
    uint8_t unk00[0x38];
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint8_t unk4c[0x50 - 0x4c];
    uint8_t unk50[0x58 - 0x50];
    uint8_t unk58;
    uint8_t unk59;
    uint8_t unk5a;
};

struct Holder_1422ece00
{
    uint8_t unk00[0x18];
    TargetData_1422ece00* target;
};

void Scaleform_String_op_assign(void* dest, const void* src);

void GFx_DrawTextManager_SetDefaultTextParams(Holder_1422ece00* holder, const SourceData_1422ece00* source)
{
    TargetData_1422ece00* target = holder->target;
    target->unk38 = source->unk00;
    target->unk3c = source->unk04;
    target->unk40 = source->unk08;
    target->unk44 = source->unk0c;
    target->unk48 = source->unk10;
    Scaleform_String_op_assign(target->unk50, &source->unk18);
    target->unk58 = source->unk20;
    target->unk59 = source->unk21;
    target->unk5a = source->unk22;
}
}   // namespace f4m_1422ece00

// @f4 0x1422ece50
// Scaleform::GFx::DrawTextImpl::SetDepth   gfx_drawtext.cpp:319
namespace f4m_1422ece60 {
namespace Scaleform {
namespace Render {

class TreeNode;

class TreeContainer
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uintptr_t firstChildOrArray;
    TreeNode* secondChild;
};

struct ChildArray
{
    TreeNode** children;
    uint64_t count;
};

struct ContainerData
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
    uintptr_t firstChildOrArray;
    TreeNode* secondChild;
    uint64_t GetSize() const { if (!firstChildOrArray) return 0; if (firstChildOrArray & 1) return reinterpret_cast<const ChildArray*>(firstChildOrArray & ~uintptr_t(1))->count; return secondChild ? 2 : 1; }
};

struct NodePageData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    ContainerData* containers[1];
};

struct NodePage
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    NodePageData* data;
    uint64_t unk28;
    uint64_t unk30;
    struct RawNode
    {
        uint64_t f00;
        uint64_t f08;
        uint64_t f10;
        uint64_t f18;
        uint64_t f20;
        uint64_t f28;
        uint64_t f30;
    } nodes[1];
};

}

namespace GFx {

struct DrawTextManager
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Render::TreeContainer** root;
};

class DrawText
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual unsigned int GetDepth() const;
    virtual void SetDepth(unsigned int newDepth);

    uintptr_t refCount;
};

class DrawTextImpl : public DrawText
{
public:
    virtual void SetDepth(unsigned int newDepth);

    DrawTextManager* pDrawTextCtxt;
    Render::TreeNode* pTextNode;
    void* pHeap;
};

}
}

uint64_t Render_TreeContainer_GetSize(Scaleform::Render::TreeContainer* container);
void Render_TreeContainer_Remove(Scaleform::Render::TreeContainer* container, uint64_t index, uint64_t count);
bool Render_TreeContainer_Insert(Scaleform::Render::TreeContainer* container, uint64_t index, Scaleform::Render::TreeNode* node);

// src: PC_PDB_2019 0x1422ece60
void Scaleform::GFx::DrawTextImpl::SetDepth(unsigned int newDepth)
{
    unsigned int oldDepth = GetDepth();

    Render::TreeContainer* container = *pDrawTextCtxt->root;
    const Render::NodePage* page = reinterpret_cast<const Render::NodePage*>(
        reinterpret_cast<uintptr_t>(container) & ~uintptr_t(0xFFF));
    unsigned int slot = static_cast<unsigned int>(
        reinterpret_cast<const Render::NodePage::RawNode*>(container) - page->nodes);
    const Render::ContainerData* data = page->data->containers[slot];

    if (newDepth > data->GetSize())
        newDepth = (unsigned int)Render_TreeContainer_GetSize(container);
    Render_TreeContainer_Remove(container, oldDepth, 1);
    Render_TreeContainer_Insert(*pDrawTextCtxt->root, newDepth, pTextNode);
}
}   // namespace f4m_1422ece60

// @f4 0x1422ecf30
// Scaleform::GFx::DrawTextImpl::SetFilters   gfx_drawtext.cpp:308
namespace f4m_1422ecf40 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_SetFilters(void*);

void GFx_DrawTextImpl_SetFilters(Object* apArg1)
{
    Render_TreeText_SetFilters(apArg1->m18);
}
}   // namespace f4m_1422ecf40

// @f4 0x1422ecf40
// Scaleform::GFx::DrawTextImpl::SetFont   gfx_drawtext.cpp:184
namespace f4m_1422ecf50 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_SetFont(void*);

void GFx_DrawTextImpl_SetFont(Object* apArg1)
{
    Render_TreeText_SetFont(apArg1->m18);
}
}   // namespace f4m_1422ecf50

// @f4 0x1422ecf50
// Scaleform::GFx::StateBag::SetFontProvider   gfx_loader.h:1389
namespace f4m_1422ecf60 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int, void*);
};


void GFx_StateBag_SetFontProvider(Object* apArg1, void* apArg2)
{
    apArg1->vf2(0x16, apArg2);
}
}   // namespace f4m_1422ecf60

// @f4 0x1422ecf60
// Scaleform::GFx::DrawTextImpl::SetFontSize   gfx_drawtext.cpp:188
namespace f4m_1422ecf70 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_SetFontSize(void*);

void GFx_DrawTextImpl_SetFontSize(Object* apArg1)
{
    Render_TreeText_SetFontSize(apArg1->m18);
}
}   // namespace f4m_1422ecf70

// @f4 0x1422ecf70
// Scaleform::GFx::DrawTextImpl::SetFontStyle   gfx_drawtext.cpp:197
namespace f4m_1422ecf80 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_SetFontStyle(void*);

void GFx_DrawTextImpl_SetFontStyle(Object* apArg1)
{
    Render_TreeText_SetFontStyle(apArg1->m18);
}
}   // namespace f4m_1422ecf80

// @f4 0x1422ecf80
// Scaleform::GFx::DrawTextImpl::SetHtmlText   gfx_drawtext.cpp:132
namespace f4m_1422ecf90 {
struct Object10_1422ecf90 {
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t field20;    
};

struct Context1422ecf90_1422ecf90 {
    uint64_t unk00;      
    uint64_t unk08;      
    Object10_1422ecf90* obj10;  
    void* obj18;         
};

struct Source1422ecf90_1422ecf90 {
    uint64_t flags;      
};

struct Result1422ecf90_1422ecf90 {
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
};

struct GlobalObject1422ecf90_1422ecf90 {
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
    virtual void unk60(uint64_t value);
};

extern void* Scaleform_Memory_pGlobalHeap;

void GFx_DrawTextManager_CheckFontStatesChange(Object10_1422ecf90* obj);
void* Scaleform_String_GetLength(Source1422ecf90_1422ecf90* source);
void Render_TreeText_SetHtmlText(void* obj18, uint64_t length, void* value, Result1422ecf90_1422ecf90* result);
void* Render_TreeText_GetDocView(void* obj18);
void GFx_DrawTextImpl_ProcessImageTags(void* value, Object10_1422ecf90* obj10, Result1422ecf90_1422ecf90* result);
void Scaleform_ConstructorMov_DestructArray(uint64_t first, uint64_t second);

void GFx_DrawTextImpl_SetHtmlText(Context1422ecf90_1422ecf90* context, Source1422ecf90_1422ecf90* source)
{
    GFx_DrawTextManager_CheckFontStatesChange(context->obj10);

    void* obj18;
    uint64_t raw = source->flags;
    uint64_t extra = context->obj10->field20;
    obj18 = context->obj18;

    Result1422ecf90_1422ecf90 result;
    result.unk00 = 0;
    result.unk08 = 0;
    result.unk18 = extra;
    result.unk10 = 0;

    uint64_t masked = raw & ~3ULL;
    void* value = Scaleform_String_GetLength(source);
    Render_TreeText_SetHtmlText(obj18, masked + 0xc, value, &result);

    if (result.unk08 != 0) {
        Object10_1422ecf90* obj10 = context->obj10;
        void* value2 = Render_TreeText_GetDocView(context->obj18);
        GFx_DrawTextImpl_ProcessImageTags(value2, obj10, &result);
    }

    Scaleform_ConstructorMov_DestructArray(result.unk00, result.unk08);
    (*reinterpret_cast<GlobalObject1422ecf90_1422ecf90**>(&Scaleform_Memory_pGlobalHeap))->unk60(result.unk00);
}
}   // namespace f4m_1422ecf90

// @f4 0x1422ed050
// Scaleform::GFx::DrawTextImpl::SetHtmlText   gfx_drawtext.cpp:112
namespace f4m_1422ed060 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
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
void Scaleform_ConstructorMov_DestructArray(void*, void*);
void GFx_DrawTextManager_CheckFontStatesChange(void*, void*, void*);
void GFx_DrawTextImpl_ProcessImageTags(void*, void*, void*);
void* Render_TreeText_GetDocView(void*, void*);
void Render_TreeText_SetHtmlText(void*, void*, void*, void*);

void GFx_DrawTextImpl_SetHtmlText_2(Object* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    GFx_DrawTextManager_CheckFontStatesChange(apArg1->m10, apArg2, apArg3);
    void* value2 = apArg1->m18;
    tmp.m18 = apArg1->m10->m20;
    tmp.m0 = 0;
    tmp.m8 = 0;
    tmp.m10 = 0;
    Render_TreeText_SetHtmlText(value2, apArg2, apArg3, &tmp);
    if (tmp.m8 != 0)
    {
        void* value4 = apArg1->m10;
        void* result3 = Render_TreeText_GetDocView(apArg1->m18, tmp.m8);
        GFx_DrawTextImpl_ProcessImageTags(result3, value4, &tmp);
    }
    Scaleform_ConstructorMov_DestructArray(tmp.m0, tmp.m8);
    Scaleform_Memory_pGlobalHeap->vf12(tmp.m0);
}
}   // namespace f4m_1422ed060

// @f4 0x1422ed100
// Scaleform::GFx::DrawTextImpl::SetHtmlText   gfx_drawtext.cpp:122
namespace f4m_1422ed110 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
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
void Scaleform_ConstructorMov_DestructArray(void*, void*);
void GFx_DrawTextManager_CheckFontStatesChange(void*, void*, void*);
void GFx_DrawTextImpl_ProcessImageTags(void*, void*, void*);
void* Render_TreeText_GetDocView(void*, void*);
void Render_TreeText_SetHtmlText_2(void*, void*, void*, void*);

void GFx_DrawTextImpl_SetHtmlText_3(Object* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    GFx_DrawTextManager_CheckFontStatesChange(apArg1->m10, apArg2, apArg3);
    void* value2 = apArg1->m18;
    tmp.m18 = apArg1->m10->m20;
    tmp.m0 = 0;
    tmp.m8 = 0;
    tmp.m10 = 0;
    Render_TreeText_SetHtmlText_2(value2, apArg2, apArg3, &tmp);
    if (tmp.m8 != 0)
    {
        void* value4 = apArg1->m10;
        void* result3 = Render_TreeText_GetDocView(apArg1->m18, tmp.m8);
        GFx_DrawTextImpl_ProcessImageTags(result3, value4, &tmp);
    }
    Scaleform_ConstructorMov_DestructArray(tmp.m0, tmp.m8);
    Scaleform_Memory_pGlobalHeap->vf12(tmp.m0);
}
}   // namespace f4m_1422ed110

// @f4 0x1422ed1b0
// Scaleform::GFx::DrawTextImpl::SetLetterSpacing   gfx_drawtext.cpp:192
namespace f4m_1422ed1c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_SetLetterSpacing(void*);

void GFx_DrawTextImpl_SetLetterSpacing(Object* apArg1)
{
    Render_TreeText_SetLetterSpacing(apArg1->m18);
}
}   // namespace f4m_1422ed1c0

// @f4 0x1422ed260
// Scaleform::GFx::DrawTextImpl::SetMultiline   gfx_drawtext.cpp:205
namespace f4m_1422ed270 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_SetMultiline(void*);

void GFx_DrawTextImpl_SetMultiline(Object* apArg1)
{
    Render_TreeText_SetMultiline(apArg1->m18);
}
}   // namespace f4m_1422ed270

// @f4 0x1422ed2f0
// Scaleform::GFx::DrawTextImpl::SetText   gfx_drawtext.cpp:102
namespace f4m_1422ed300 {
extern void GFx_DrawTextManager_CheckFontStatesChange(uint64_t);
extern void Render_TreeText_SetText(uint64_t, uint64_t, uint64_t);

void GFx_DrawTextImpl_SetText(int64_t argument1,uint64_t *argument2)
{
  GFx_DrawTextManager_CheckFontStatesChange((uint64_t)(*(uint64_t *)(argument1 + 0x10)));
  Render_TreeText_SetText((uint64_t)(*(uint64_t *)(argument1 + 0x18)), (uint64_t)((int64_t)(*argument2 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument2 & 0xfffffffffffffffc) & 0x7fffffffffffffff));
  return;
}
}   // namespace f4m_1422ed300

// @f4 0x1422ed340
// Scaleform::GFx::DrawTextImpl::SetText   gfx_drawtext.cpp:92
namespace f4m_1422ed350 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

void GFx_DrawTextManager_CheckFontStatesChange(void*, void*, void*);
void Render_TreeText_SetText(void*, void*, void*);

void GFx_DrawTextImpl_SetText_2(Object* apArg1, void* apArg2, void* apArg3)
{
    GFx_DrawTextManager_CheckFontStatesChange(apArg1->m10, apArg2, apArg3);
    Render_TreeText_SetText(apArg1->m18, apArg2, apArg3);
}
}   // namespace f4m_1422ed350

// @f4 0x1422ed380
// Scaleform::GFx::DrawTextImpl::SetText   gfx_drawtext.cpp:97
namespace f4m_1422ed390 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

void GFx_DrawTextManager_CheckFontStatesChange(void*, void*, void*);
void Render_TreeText_SetText_2(void*, void*, void*);

void GFx_DrawTextImpl_SetText_3(Object* apArg1, void* apArg2, void* apArg3)
{
    GFx_DrawTextManager_CheckFontStatesChange(apArg1->m10, apArg2, apArg3);
    Render_TreeText_SetText_2(apArg1->m18, apArg2, apArg3);
}
}   // namespace f4m_1422ed390

// @f4 0x1422ed5e0
// Scaleform::GFx::DrawTextImpl::SetUnderline   gfx_drawtext.cpp:201
namespace f4m_1422ed5f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_SetUnderline(void*);

void GFx_DrawTextImpl_SetUnderline(Object* apArg1)
{
    Render_TreeText_SetUnderline(apArg1->m18);
}
}   // namespace f4m_1422ed5f0

// @f4 0x1422ed5f0
// Scaleform::GFx::DrawTextImpl::SetVAlignment   gfx_drawtext.cpp:234
namespace f4m_1422ed600 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_SetVAlignment(void*);

void GFx_DrawTextImpl_SetVAlignment(Object* apArg1)
{
    Render_TreeText_SetVAlignment(apArg1->m18);
}
}   // namespace f4m_1422ed600

// @f4 0x1422ed6b0
// Scaleform::GFx::DrawTextImpl::SetVisible   gfx_drawtext.cpp:341
namespace f4m_1422ed6c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeNode_SetVisible(void*);

void GFx_DrawTextImpl_SetVisible(Object* apArg1)
{
    Render_TreeNode_SetVisible(apArg1->m18);
}
}   // namespace f4m_1422ed6c0

// @f4 0x1422ed6c0
// Scaleform::GFx::DrawTextImpl::SetWordWrap   gfx_drawtext.cpp:215
namespace f4m_1422ed6d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Render_TreeText_SetWordWrap(void*);

void GFx_DrawTextImpl_SetWordWrap(Object* apArg1)
{
    Render_TreeText_SetWordWrap(apArg1->m18);
}
}   // namespace f4m_1422ed6d0

// @f4 0x1422ed6d0
// Scaleform::GFx::DrawTextManager::ShutdownRendering   gfx_drawtext.cpp:998
namespace f4m_1422ed6e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

void ContextImpl_Context_Shutdown(void*);

void GFx_DrawTextManager_ShutdownRendering(Object* apArg1)
{
    ContextImpl_Context_Shutdown(&apArg1->m18->m70);
}
}   // namespace f4m_1422ed6e0

// @f4 0x1422ed6e0
// Scaleform::GFx::DrawTextManagerImpl::ShutdownRendering   gfx_drawtext.cpp:65
namespace f4m_1422ed6f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

void ContextImpl_Context_Shutdown(void*);

void GFx_DrawTextManagerImpl_ShutdownRendering(Object* apArg1)
{
    ContextImpl_Context_Shutdown(&apArg1->m70);
}
}   // namespace f4m_1422ed6f0

// @f4 0x1422ed6f0
// Scaleform::GFx::DrawTextManager::SwapDepths   gfx_drawtext.cpp:960
namespace f4m_1422ed700 {
// Scaleform's text objects and their manager; the shared headers do not carry them yet.
namespace Scaleform
{
namespace GFx
{
// The display-object part of a drawable text: the slots below the two this unit uses.
class DrawTextBase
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
};

class DrawText : public DrawTextBase
{
public:
    virtual void SetDepth(int depth);   // vtable slot 37
    virtual int GetDepth();             // vtable slot 38
};

class DrawTextManager
{
public:
    void SwapDepths(DrawText* t1, DrawText* t2) const;
};
}
}

// src: PC_PDB_2019 0x1422ed700
void Scaleform::GFx::DrawTextManager::SwapDepths(Scaleform::GFx::DrawText* t1, Scaleform::GFx::DrawText* t2) const
{
    int const depth1 = t1->GetDepth();
    int const depth2 = t2->GetDepth();
    t2->SetDepth(depth1);
    t1->SetDepth(depth2);
}
}   // namespace f4m_1422ed700

// @f4 0x142b243d0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:518
namespace f4m_142b243e0 {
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
}   // namespace f4m_142b243e0
