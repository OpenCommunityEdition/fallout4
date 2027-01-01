#include "f4_common.h"
#include <d3d11.h>

// @f4 0x14214a700
// Scaleform::ConstructorMov<Scaleform::Render::HAL::FilterStackEntry>::DestructArray   sf_allocator.h:365
namespace f4m_14214a710 {
// src: PC_PDB_2019 0x14214a710
// Scaleform ConstructorMov<Render::HAL::FilterStackEntry>::DestructArray: destroys count filter-stack entries (render
// target, then primitive), last first.

namespace Scaleform
{
namespace Render
{
class Primitive
{
public:
    void Scaleform_RefCountImpl_Release();   // drops a reference (not bound to its name)
};

class RenderTarget
{
public:
    virtual void v00();
    virtual void v08();
    virtual void Release();
};

class HAL
{
public:
    struct FilterStackEntry
    {
        struct PrimRef
        {
            ~PrimRef()
            {
                if (p)
                    p->Scaleform_RefCountImpl_Release();
            }
            Primitive* p;
        };
        struct TargetRef
        {
            ~TargetRef()
            {
                if (p)
                    p->Release();
            }
            RenderTarget* p;
        };

        PrimRef pPrimitive;
        TargetRef pRenderTarget;
    };
};
}

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
    static void Destruct(T* p);
};

template <>
void ConstructorMov<Render::HAL::FilterStackEntry>::DestructArray(Render::HAL::FilterStackEntry* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
        p->~FilterStackEntry();
}
}
}   // namespace f4m_14214a710

// @f4 0x14214a7b0
// Scaleform::ConstructorMov<Scaleform::Render::HAL::RenderTargetEntry>::DestructArray   sf_allocator.h:365
namespace f4m_14214a7c0 {
namespace Scaleform
{
	class RefCountVImpl
	{
	public:
		void Release();
	};

	class RefCountImplCore
	{
	public:
		virtual ~RefCountImplCore();

		uint32_t RefCount;  // 08
	};

	template <class C> class Ptr
	{
	public:
		~Ptr()
		{
			if (pObject)
				pObject->Release();
		}
		C* pObject;
	};

	namespace Render
	{
		class RenderTarget
		{
		public:
			virtual void v00();
			virtual void v08();
			virtual void Release();
		};

		namespace HAL
		{
			struct RenderTargetEntry
			{
				Ptr<RenderTarget>  pRenderTarget;  // 000
				uint64_t           unk008;         // 008
				struct Data
				{
					RefCountImplCore   core;       // 000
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
					Ptr<RefCountVImpl> pResource;  // 288
				};
				Data               data;           // 010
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
				uint64_t unk2F8;
				uint64_t unk300;
				uint64_t unk308;
			};
		}
	}

	template <class T>
	struct ConstructorMov
	{
		static void DestructArray(T* p, size_t count);
	};

	// src: PC_PDB_2019 0x14214a7c0
	template <>
	void ConstructorMov<Render::HAL::RenderTargetEntry>::DestructArray(Render::HAL::RenderTargetEntry* p, size_t count)
	{
		p += count - 1;
		for (size_t i = 0; i < count; ++i, --p)
			p->~RenderTargetEntry();
	}
}
}   // namespace f4m_14214a7c0
