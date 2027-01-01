#include "f4_common.h"
#include <string.h>
#include <stdint.h>


// 1.10.163: 0x1420751dc
namespace f4m_1420751dc {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmBitmapPrimaryBase_1420751dc {
    virtual ~AvmBitmapPrimaryBase_1420751dc();
    char pad[0x10];
};

struct AvmBitmapSecondaryBase_1420751dc {
    virtual ~AvmBitmapSecondaryBase_1420751dc();
};

class AvmBitmap : public AvmBitmapPrimaryBase_1420751dc, public AvmBitmapSecondaryBase_1420751dc {
public:
    // src: RTTI 0x1420751dc
    virtual ~AvmBitmap();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420751dc() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420751dc<Scaleform::GFx::AS3::AvmBitmap>();
}   // namespace f4m_1420751dc

// 1.10.163: 0x1420751f4
namespace f4m_1420751f4 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmButtonPrimaryBase_1420751f4 {
    virtual ~AvmButtonPrimaryBase_1420751f4();
    char pad[0x30];
};

struct AvmButtonSecondaryBase_1420751f4 {
    virtual ~AvmButtonSecondaryBase_1420751f4();
};

class AvmButton : public AvmButtonPrimaryBase_1420751f4, public AvmButtonSecondaryBase_1420751f4 {
public:
    // src: RTTI 0x1420751f4
    virtual ~AvmButton();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420751f4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420751f4<Scaleform::GFx::AS3::AvmButton>();
}   // namespace f4m_1420751f4

// 1.10.163: 0x142075200
namespace f4m_142075200 {
namespace Scaleform {
namespace GFx {
class InteractiveObject {};
class Button : public InteractiveObject {};

class AvmButtonBase
{
public:
    virtual ~AvmButtonBase();
};

namespace AS3 {
// src: reasoned from the interactive object's properties and secondary base position
class AvmInteractiveObj
{
public:
    explicit AvmInteractiveObj(InteractiveObject* object);
    virtual ~AvmInteractiveObj();

private:
    InteractiveObject* displayObject;
    class MovieRoot* movieRoot;
    class Object* scriptObject;
    class AppDomain* appDomain;
    class Class* scriptClass;
    class AvmInteractiveObj* parent;
    class AvmInteractiveObj* playListNext;
    unsigned int mouseOverCount;
    unsigned int flags;
};

// src: PC_PDB_2019 0x142076620
// The AvmButtonBase destructor entry adjusts back to the complete button.
class AvmButton : public AvmInteractiveObj, public AvmButtonBase
{
public:
    explicit AvmButton(Button* button);
    virtual ~AvmButton();
};

AvmButton::AvmButton(Button* button) : AvmInteractiveObj(button)
{
}
}
}
}
}   // namespace f4m_142075200

// 1.10.163: 0x14207520c
namespace f4m_14207520c {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmDisplayObjContainerPrimaryBase_14207520c {
    virtual ~AvmDisplayObjContainerPrimaryBase_14207520c();
    char pad[0x30];
};

struct AvmDisplayObjContainerSecondaryBase_14207520c {
    virtual ~AvmDisplayObjContainerSecondaryBase_14207520c();
};

class AvmDisplayObjContainer : public AvmDisplayObjContainerPrimaryBase_14207520c, public AvmDisplayObjContainerSecondaryBase_14207520c {
public:
    // src: RTTI 0x14207520c
    virtual ~AvmDisplayObjContainer();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_14207520c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14207520c<Scaleform::GFx::AS3::AvmDisplayObjContainer>();
}   // namespace f4m_14207520c

// 1.10.163: 0x142075218
namespace f4m_142075218 {
namespace Scaleform {
namespace GFx {
class InteractiveObject;
class AvmDisplayObjContainerBase
{
public:
    virtual ~AvmDisplayObjContainerBase();
};

namespace AS3 {
// src: reasoned layout of the interactive object preceding the container interface.
class AvmInteractiveObj
{
public:
    explicit AvmInteractiveObj(InteractiveObject* object);
    virtual ~AvmInteractiveObj();
    InteractiveObject* pDispObj;
    class MovieRoot* pMovieRoot;
    class Object* pAS3Obj;
    class Traits* pTraits;
    class ApplicationDomain* pAppDomain;
    class EventHandlers* pHandlers;
    const char* pClassName;
    unsigned int Flags;
    unsigned int MouseState;
};

static_assert(sizeof(AvmInteractiveObj) == 0x48, "Container interface offset");

// src: PC_PDB_2019 0x1420766e0
class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
{
public:
    template <class T>
    explicit AvmDisplayObjContainer(T* object) : AvmInteractiveObj(object) {}

    virtual ~AvmDisplayObjContainer();
};

// src: PC_PDB_2019 0x142075218
// The secondary interface shares the container's virtual destructor.
template AvmDisplayObjContainer::AvmDisplayObjContainer(InteractiveObject*);
}
}
}
}   // namespace f4m_142075218

// 1.10.163: 0x142075224
namespace f4m_142075224 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmInteractiveObjPrimaryBase_142075224 {
    virtual ~AvmInteractiveObjPrimaryBase_142075224();
    char pad[0x30];
};

struct AvmInteractiveObjSecondaryBase_142075224 {
    virtual ~AvmInteractiveObjSecondaryBase_142075224();
};

class AvmInteractiveObj : public AvmInteractiveObjPrimaryBase_142075224, public AvmInteractiveObjSecondaryBase_142075224 {
public:
    // src: RTTI 0x142075224
    virtual ~AvmInteractiveObj();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_142075224() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_142075224<Scaleform::GFx::AS3::AvmInteractiveObj>();
}   // namespace f4m_142075224

// 1.10.163: 0x142075254
namespace f4m_142075254 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmLoaderPrimaryBase_142075254 {
    virtual ~AvmLoaderPrimaryBase_142075254();
    char pad[0x10];
};

struct AvmLoaderSecondaryBase_142075254 {
    virtual ~AvmLoaderSecondaryBase_142075254();
};

class AvmLoader : public AvmLoaderPrimaryBase_142075254, public AvmLoaderSecondaryBase_142075254 {
public:
    // src: RTTI 0x142075254
    virtual ~AvmLoader();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_142075254() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_142075254<Scaleform::GFx::AS3::AvmLoader>();
}   // namespace f4m_142075254

// 1.10.163: 0x142075260
namespace f4m_142075260 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmMovieClipPrimaryBase_142075260 {
    virtual ~AvmMovieClipPrimaryBase_142075260();
    char pad[0x30];
};

struct AvmMovieClipSecondaryBase_142075260 {
    virtual ~AvmMovieClipSecondaryBase_142075260();
};

class AvmMovieClip : public AvmMovieClipPrimaryBase_142075260, public AvmMovieClipSecondaryBase_142075260 {
public:
    // src: RTTI 0x142075260
    virtual ~AvmMovieClip();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_142075260() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_142075260<Scaleform::GFx::AS3::AvmMovieClip>();
}   // namespace f4m_142075260

// 1.10.163: 0x14207526c
namespace f4m_14207526c {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmMovieClipPrimaryBase_14207526c {
    virtual ~AvmMovieClipPrimaryBase_14207526c();
    char pad[0x40];
};

struct AvmMovieClipSecondaryBase_14207526c {
    virtual ~AvmMovieClipSecondaryBase_14207526c();
};

class AvmMovieClip : public AvmMovieClipPrimaryBase_14207526c, public AvmMovieClipSecondaryBase_14207526c {
public:
    // src: RTTI 0x14207526c
    virtual ~AvmMovieClip();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_14207526c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14207526c<Scaleform::GFx::AS3::AvmMovieClip>();
}   // namespace f4m_14207526c

// 1.10.163: 0x142075278
namespace f4m_142075278 {
namespace Scaleform {
namespace GFx {

class Sprite;
class DisplayObject;
class ASString;
class AvmSpriteBase
{
public:
    virtual ~AvmSpriteBase();
};

namespace AS3 {

class MovieRoot;
class VMAppDomain;
class Value;
namespace Instances {
namespace fl_display {
class DisplayObject;
}
}

// src: reasoned layout from the display object and sprite interfaces.
// Only the total size of the primary base is known.
class AvmSpritePrimary
{
public:
    virtual ~AvmSpritePrimary();

private:
    DisplayObject* displayObject;
    Instances::fl_display::DisplayObject* as3Object;
    MovieRoot* movieRoot;
    VMAppDomain* appDomain;
    ASString* className;
    unsigned int flags;
    unsigned int mouseOverCount;
    Value* frameScripts;
    size_t frameScriptCount;
    size_t frameScriptCapacity;
};

class AvmSprite : public AvmSpritePrimary, public AvmSpriteBase
{
public:
    explicit AvmSprite(Sprite* sprite);
    virtual ~AvmSprite();
};

// src: PC_PDB_2019 0x1420767f0
// The secondary interface shares AvmMovieClip's deleting destructor.
class AvmMovieClip : public AvmSprite
{
public:
    explicit AvmMovieClip(Sprite* sprite);
    virtual ~AvmMovieClip();
};

// src: PC_PDB_2019 0x1422ed9f0
AvmMovieClip::AvmMovieClip(Sprite* sprite) : AvmSprite(sprite)
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142075278

// 1.10.163: 0x142075284
namespace f4m_142075284 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmSpritePrimaryBase_142075284 {
    virtual ~AvmSpritePrimaryBase_142075284();
    char pad[0x30];
};

struct AvmSpriteSecondaryBase_142075284 {
    virtual ~AvmSpriteSecondaryBase_142075284();
};

class AvmSprite : public AvmSpritePrimaryBase_142075284, public AvmSpriteSecondaryBase_142075284 {
public:
    // src: RTTI 0x142075284
    virtual ~AvmSprite();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_142075284() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_142075284<Scaleform::GFx::AS3::AvmSprite>();
}   // namespace f4m_142075284

// 1.10.163: 0x142075290
namespace f4m_142075290 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmSpritePrimaryBase_142075290 {
    virtual ~AvmSpritePrimaryBase_142075290();
    char pad[0x40];
};

struct AvmSpriteSecondaryBase_142075290 {
    virtual ~AvmSpriteSecondaryBase_142075290();
};

class AvmSprite : public AvmSpritePrimaryBase_142075290, public AvmSpriteSecondaryBase_142075290 {
public:
    // src: RTTI 0x142075290
    virtual ~AvmSprite();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_142075290() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_142075290<Scaleform::GFx::AS3::AvmSprite>();
}   // namespace f4m_142075290

// 1.10.163: 0x14207529c
namespace f4m_14207529c {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmSpritePrimaryBase_14207529c {
    virtual ~AvmSpritePrimaryBase_14207529c();
    char pad[0x48];
};

struct AvmSpriteSecondaryBase_14207529c {
    virtual ~AvmSpriteSecondaryBase_14207529c();
};

class AvmSprite : public AvmSpritePrimaryBase_14207529c, public AvmSpriteSecondaryBase_14207529c {
public:
    // src: RTTI 0x14207529c
    virtual ~AvmSprite();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_14207529c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14207529c<Scaleform::GFx::AS3::AvmSprite>();
}   // namespace f4m_14207529c

// 1.10.163: 0x1420752a8
namespace f4m_1420752a8 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmStagePrimaryBase_1420752a8 {
    virtual ~AvmStagePrimaryBase_1420752a8();
    char pad[0x30];
};

struct AvmStageSecondaryBase_1420752a8 {
    virtual ~AvmStageSecondaryBase_1420752a8();
};

class AvmStage : public AvmStagePrimaryBase_1420752a8, public AvmStageSecondaryBase_1420752a8 {
public:
    // src: RTTI 0x1420752a8
    virtual ~AvmStage();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420752a8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420752a8<Scaleform::GFx::AS3::AvmStage>();
}   // namespace f4m_1420752a8

// 1.10.163: 0x1420752b4
namespace f4m_1420752b4 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct AvmStagePrimaryBase_1420752b4 {
    virtual ~AvmStagePrimaryBase_1420752b4();
    char pad[0x40];
};

struct AvmStageSecondaryBase_1420752b4 {
    virtual ~AvmStageSecondaryBase_1420752b4();
};

class AvmStage : public AvmStagePrimaryBase_1420752b4, public AvmStageSecondaryBase_1420752b4 {
public:
    // src: RTTI 0x1420752b4
    virtual ~AvmStage();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420752b4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420752b4<Scaleform::GFx::AS3::AvmStage>();
}   // namespace f4m_1420752b4

// 1.10.163: 0x1420752c0
namespace f4m_1420752c0 {
// src: PC_PDB_2019 0x1420752c0
// The destination identifies the AvmTextField deleting destructor.
// src: reasoned primary base layout from the secondary base position and accessors.
namespace Scaleform {
namespace GFx {
class InteractiveObject {};
class TextField : public InteractiveObject {};

class AvmTextFieldBase
{
public:
    virtual ~AvmTextFieldBase();
};

namespace AS3 {
class VMAppDomain;
class MovieRoot;
namespace Instances { namespace fl_display { class DisplayObject; } }

class AvmInteractiveObj
{
public:
    explicit AvmInteractiveObj(InteractiveObject* object);
    virtual ~AvmInteractiveObj();

private:
    InteractiveObject* pDispObj;
    Instances::fl_display::DisplayObject* pAS3Obj;
    VMAppDomain* pAppDomain;
    MovieRoot* pMovieRoot;
    const char* pClassName;
    unsigned int flags;
};

class AvmTextField : public AvmInteractiveObj, public AvmTextFieldBase
{
public:
    template <class T>
    explicit AvmTextField(T* field) : AvmInteractiveObj(field) {}
    virtual ~AvmTextField();
};

// Instantiate the constructor so both virtual destructor entries are emitted.
template AvmTextField::AvmTextField(TextField* field);
}
}
}
}   // namespace f4m_1420752c0

// 1.10.163: 0x1420752cc
namespace f4m_1420752cc {
namespace Scaleform {
namespace GFx {
    class TextField;

    class AvmTextFieldBase
    {
    public:
        virtual ~AvmTextFieldBase();
    };

    namespace AS3 {
        // src: reasoned primary base layout from the display object interfaces.
        class AvmInteractiveObj
        {
        public:
            explicit AvmInteractiveObj(TextField* field);
            virtual ~AvmInteractiveObj();

        private:
            void* displayObject;
            void* scriptObject;
            void* collectibleObject;
            void* appDomain;
            void* className;
            void* eventHandlers;
            void* parent;
            unsigned int flags;
            unsigned int focusGroup;
        };

        // src: PC_PDB_2019 0x142076900
        // The secondary interface shares the complete object's deleting destructor.
        class AvmTextField : public AvmInteractiveObj, public AvmTextFieldBase
        {
        public:
            explicit AvmTextField(TextField* field);
            virtual ~AvmTextField();
        };

        // src: PC_PDB_2019 0x14205ee90
        AvmTextField::AvmTextField(TextField* field) : AvmInteractiveObj(field)
        {
        }
    }
}
}
}   // namespace f4m_1420752cc

// 1.10.163: 0x1420752d8
namespace f4m_1420752d8 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct FrameCounterPrimaryBase_1420752d8 {
    virtual ~FrameCounterPrimaryBase_1420752d8();
    char pad[0x10];
};

struct FrameCounterSecondaryBase_1420752d8 {
    virtual ~FrameCounterSecondaryBase_1420752d8();
};

class FrameCounter : public FrameCounterPrimaryBase_1420752d8, public FrameCounterSecondaryBase_1420752d8 {
public:
    // src: RTTI 0x1420752d8
    virtual ~FrameCounter();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420752d8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420752d8<Scaleform::GFx::AS3::FrameCounter>();
}   // namespace f4m_1420752d8

// 1.10.163: 0x1420752e4
namespace f4m_1420752e4 {
namespace Scaleform {
namespace GFx {

class ASSupport;
class MovieImpl;

// src: PC_PDB_2019 0x14205dcc0
// src: reasoned layout of the primary base from the secondary interface offset.
class ASMovieRootBase {
public:
    explicit ASMovieRootBase(ASSupport* support);
    virtual ~ASMovieRootBase();

private:
    int refCount;
    ASSupport* support;
    MovieImpl* movie;
    unsigned __int64 flags;
};

namespace AS3 {

// src: reasoned from the second virtual destructor entry.
class MovieRootInterface {
public:
    virtual ~MovieRootInterface();
};

// src: PC_PDB_2019 0x142077310
// The secondary interface shares MovieRoot's deleting destructor.
class MovieRoot : public ASMovieRootBase, public MovieRootInterface {
public:
    template <class Support>
    explicit MovieRoot(Support* support) : ASMovieRootBase(support) {}

    virtual ~MovieRoot();
};

// src: reasoned MovieRoot destructor adjustment for the secondary interface.
// Q14: Instantiate the constructor to emit the secondary virtual table and its thunk.
template MovieRoot::MovieRoot(ASSupport* support);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420752e4

// 1.10.163: 0x1420752f0
namespace f4m_1420752f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct MovieRootPrimaryBase_1420752f0 {
    virtual ~MovieRootPrimaryBase_1420752f0();
    char pad[0x30];
};

struct MovieRootSecondaryBase_1420752f0 {
    virtual ~MovieRootSecondaryBase_1420752f0();
};

class MovieRoot : public MovieRootPrimaryBase_1420752f0, public MovieRootSecondaryBase_1420752f0 {
public:
    // src: RTTI 0x1420752f0
    virtual ~MovieRoot();
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable_1420752f0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420752f0<Scaleform::GFx::AS3::MovieRoot>();
}   // namespace f4m_1420752f0

// 1.10.163: 0x1420752fc
namespace f4m_1420752fc {
struct ThunkPrimaryBase_1420752fc {
    virtual ~ThunkPrimaryBase_1420752fc();
    virtual void FUN_142077860();
    char pad[0x10];
};

struct ThunkSecondaryBase_1420752fc {
    virtual void FUN_142077860();
};

class ThunkOwner_1420752fc : public ThunkPrimaryBase_1420752fc, public ThunkSecondaryBase_1420752fc {
public:
    // src: REASONED 0x1420752fc
    virtual void FUN_142077860();
};

template <class T>
void InstantiateVtable_1420752fc() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1420752fc<ThunkOwner_1420752fc>();
}   // namespace f4m_1420752fc

// 1.10.163: 0x142075314
namespace f4m_142075314 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: Reasoned from the secondary base adjustment in the Stage destructor.
struct StagePrimaryBase
{
    virtual ~StagePrimaryBase();
    void* displayObject;
    void* scriptObject;
};

struct StageSecondaryBase
{
    virtual ~StageSecondaryBase();
};

// src: PC_PDB_2019 0x142075314
// The secondary base shares the complete object's deleting destructor.
class Stage : public StagePrimaryBase, public StageSecondaryBase
{
public:
    virtual ~Stage();
    template<class T>
    explicit Stage(T* object)
    {
        displayObject = object;
        scriptObject = nullptr;
    }
};

class DisplayObject;
template Stage::Stage(DisplayObject*);

}
}
}
}   // namespace f4m_142075314
