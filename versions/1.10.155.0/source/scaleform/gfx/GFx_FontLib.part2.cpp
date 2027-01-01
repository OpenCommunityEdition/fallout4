#include "f4_common.h"
#include "MemoryManager.h"
#include <ctype.h>
#include <wchar.h>
#include <new>
#include <windows.h>
#include <intrin.h>
#include <string.h>

// @f4 0x1422e8530
// Scaleform::GFx::FontLib::FontLib   gfx_fontlib.cpp:55
namespace f4m_1422e8540 {
// src: PC_PDB_2019 0x1422e8540
// Scaleform/GFx/GFx_FontLib.cpp: the font library state owns a FontLibImpl (list of font movies plus the
// name of the default font library file, "gfxfontlib.swf").

namespace Scaleform
{
    typedef size_t UPInt;

    struct AllocInfo;

    // src: Scaleform (MemoryHeap, reduced: Alloc is virtual slot 10)
    class MemoryHeap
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
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    };


}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap
extern const void* const DAT_142ee8500[];      // Scaleform::GFx::FontLib vtable

namespace Scaleform
{
    // src: Scaleform (Memory::Alloc)
    struct Memory
    {
        static void* Alloc(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size); }
    };

    // src: Scaleform (NewOverrideBase: class-level operator new on the global heap)
    struct NewOverrideBase
    {
        void* operator new(size_t size) { return Memory::Alloc(size); }
    };

    // src: PC_PDB_2019 (Scaleform::String, reduced)
    class String
    {
    public:
        String() throw();
        void operator=(const char* pstr);

        void* pData;
    };

    // src: Scaleform (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;          // 08
    };

namespace GFx
{
    class MovieDef;

    // src: Scaleform (ArrayData: Data, Size, Policy capacity)
    template <class T>
    class ArrayLH
    {
    public:
        ArrayLH() : Data(0), Size(0), Capacity(0) {}

        T* Data;
        UPInt Size;
        UPInt Capacity;
    };

    // src: Scaleform (FontLibImpl)
    class FontLibImpl : public NewOverrideBase
    {
    public:
        ArrayLH<MovieDef*> FontMovies;  // 00
        String FontLibSwfName;          // 18
    };

    // src: PC_PDB_2019 (Scaleform::GFx::State, reduced)
    class State : public RefCountImplCore
    {
    public:
        enum StateType
        {
            State_FontLib = 0x14
        };

        State(StateType st) : SType(st) {}

        StateType SType;                // 10
    };

    // src: PC_PDB_2019 (Scaleform::GFx::FontLib)
    class FontLib : public State
    {
    public:
        FontLib();

        FontLibImpl* pImpl;             // 18
    };

    FontLib::FontLib() : State(State_FontLib)
    {
        *reinterpret_cast<const void* const**>(this) = DAT_142ee8500;   // FontLib's own vtable has no name in the map
        pImpl = new FontLibImpl;
        pImpl->FontLibSwfName = "gfxfontlib.swf";
    }
}
}
}   // namespace f4m_1422e8540

