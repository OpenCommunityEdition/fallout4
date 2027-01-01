#pragma once
#include "scaleform/gfx/as3/as3_avmdisplayobjcontainer.h"
#include "scaleform/gfx/gfx_displayobjcontainer.h"

namespace Scaleform { class MemoryHeap; class String; struct MemAddressStub; }
namespace Scaleform { namespace GFx { class ASMovieRootBase; class CharacterDef; class InteractiveObject; class MovieDefImpl; class ResourceId; }}
namespace Scaleform { namespace GFx { namespace AS3 { class AvmLoader; }}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class AvmLoader : public Scaleform::GFx::DisplayObjContainer, public Scaleform::GFx::AS3::AvmDisplayObjContainer {
    Scaleform::GFx::AS3::AvmLoader * GetThis() { return this; }
public:
    AvmLoader(Scaleform::GFx::ASMovieRootBase *, Scaleform::GFx::MovieDefImpl *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::ResourceId);
    virtual ~AvmLoader();
    virtual const char * GetDefaultASClassName() const { return "flash.display.Loader"; }
    virtual Scaleform::String & GetASClassName(Scaleform::String *) const;
    virtual Scaleform::GFx::CharacterDef * GetCharacterDef() const { return 0; }
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *, int, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, int, const char *, int);
    static void * operator new(unsigned __int64, int, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, const char *, int);
    static void * operator new(unsigned __int64, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, Scaleform::MemAddressStub *, int, const char *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *, const char *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *);
    static void operator delete(void *, Scaleform::MemoryHeap *, int, const char *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *, const char *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *);
    static void operator delete(void *, int, const char *, int);
    static void operator delete(void *, const char *, int);
    static void operator delete(void *);
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
