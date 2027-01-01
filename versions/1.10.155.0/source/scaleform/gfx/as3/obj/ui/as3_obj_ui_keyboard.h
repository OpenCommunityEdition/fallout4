#pragma once
#include "scaleform/gfx/as3/abc/as3_abc_type.h"
#include "scaleform/gfx/as3/as3_object.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform { template <class T> class Pickable; }
namespace Scaleform { namespace GFx { namespace AS3 { class VM; struct ClassInfo; struct MemberInfo; struct ThunkInfo; struct TypeInfo; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_ui { class Keyboard; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { namespace fl { class Object; }}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Array; class Object; }}}}}

// windows.h
#undef ALTERNATE
#undef DELETE

namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { namespace fl_ui { class Keyboard; }}}}}
namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace fl_ui {

extern const Scaleform::GFx::AS3::TypeInfo KeyboardTI;
extern const Scaleform::GFx::AS3::ClassInfo KeyboardCI;

}  // namespace fl_ui

namespace ClassTraits {

namespace fl_ui {

class Keyboard : public Scaleform::GFx::AS3::ClassTraits::fl::Object {
public:
    typedef Scaleform::GFx::AS3::Classes::fl_ui::Keyboard ClassType;
    typedef Scaleform::GFx::AS3::InstanceTraits::fl::Object InstanceTraitsType;
    typedef Scaleform::GFx::AS3::Instances::fl::Object InstanceType;
    Keyboard(Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::ClassInfo &);
    static Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits> MakeClassTraits(Scaleform::GFx::AS3::VM &);
    static const Scaleform::GFx::AS3::MemberInfo mi[244];
    static const Scaleform::GFx::AS3::ThunkInfo ti[3];
    static const Scaleform::GFx::AS3::TypeInfo * tit[3];
};

}  // namespace fl_ui

}  // namespace ClassTraits

namespace Classes {

namespace fl_ui {

class Keyboard : public Scaleform::GFx::AS3::Class {
public:
    enum MethodID {
        mid_capsLockGet,
        mid_numLockGet,
        mid_isAccessible,
    };
    typedef Scaleform::GFx::AS3::Classes::fl_ui::Keyboard SelfType;
    typedef Scaleform::GFx::AS3::Classes::fl_ui::Keyboard ClassType;
    friend class Scaleform::GFx::AS3::ClassTraits::fl_ui::Keyboard;
private:
    static const Scaleform::GFx::AS3::TypeInfo & GetTypeInfo() { return Scaleform::GFx::AS3::fl_ui::KeyboardTI; }
    Keyboard(Scaleform::GFx::AS3::ClassTraits::Traits &);
    Scaleform::GFx::AS3::Classes::fl_ui::Keyboard & GetSelf();
public:
    bool capsLockGet();
    void capsLockGet(bool &);
    bool numLockGet();
    void numLockGet(bool &);
    bool isAccessible();
    void isAccessible(bool &);
    const unsigned long A;  // 0x50
    const unsigned long ALTERNATE;  // 0x54
    const unsigned long B;  // 0x58
    const unsigned long BACKQUOTE;  // 0x5c
    const unsigned long BACKSLASH;  // 0x60
    const unsigned long BACKSPACE;  // 0x64
    const unsigned long C;  // 0x68
    const unsigned long CAPS_LOCK;  // 0x6c
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> CharCodeStrings;  // 0x70
    const unsigned long COMMA;  // 0x78
    const unsigned long COMMAND;  // 0x7c
    const unsigned long CONTROL;  // 0x80
    const unsigned long D;  // 0x84
    const unsigned long DELETE;  // 0x88
    const unsigned long DOWN;  // 0x8c
    const unsigned long E;  // 0x90
    const unsigned long END;  // 0x94
    const unsigned long ENTER;  // 0x98
    const unsigned long EQUAL;  // 0x9c
    const unsigned long ESCAPE;  // 0xa0
    const unsigned long F;  // 0xa4
    const unsigned long F1;  // 0xa8
    const unsigned long F10;  // 0xac
    const unsigned long F11;  // 0xb0
    const unsigned long F12;  // 0xb4
    const unsigned long F13;  // 0xb8
    const unsigned long F14;  // 0xbc
    const unsigned long F15;  // 0xc0
    const unsigned long F2;  // 0xc4
    const unsigned long F3;  // 0xc8
    const unsigned long F4;  // 0xcc
    const unsigned long F5;  // 0xd0
    const unsigned long F6;  // 0xd4
    const unsigned long F7;  // 0xd8
    const unsigned long F8;  // 0xdc
    const unsigned long F9;  // 0xe0
    const unsigned long G;  // 0xe4
    const unsigned long H;  // 0xe8
    const unsigned long HOME;  // 0xec
    const unsigned long I;  // 0xf0
    const unsigned long INSERT;  // 0xf4
    const unsigned long J;  // 0xf8
    const unsigned long K;  // 0xfc
    const char * KEYNAME_BEGIN;  // 0x100
    const char * KEYNAME_BREAK;  // 0x108
    const char * KEYNAME_CLEARDISPLAY;  // 0x110
    const char * KEYNAME_CLEARLINE;  // 0x118
    const char * KEYNAME_DELETE;  // 0x120
    const char * KEYNAME_DELETECHAR;  // 0x128
    const char * KEYNAME_DELETELINE;  // 0x130
    const char * KEYNAME_DOWNARROW;  // 0x138
    const char * KEYNAME_END;  // 0x140
    const char * KEYNAME_EXECUTE;  // 0x148
    const char * KEYNAME_F1;  // 0x150
    const char * KEYNAME_F10;  // 0x158
    const char * KEYNAME_F11;  // 0x160
    const char * KEYNAME_F12;  // 0x168
    const char * KEYNAME_F13;  // 0x170
    const char * KEYNAME_F14;  // 0x178
    const char * KEYNAME_F15;  // 0x180
    const char * KEYNAME_F16;  // 0x188
    const char * KEYNAME_F17;  // 0x190
    const char * KEYNAME_F18;  // 0x198
    const char * KEYNAME_F19;  // 0x1a0
    const char * KEYNAME_F2;  // 0x1a8
    const char * KEYNAME_F20;  // 0x1b0
    const char * KEYNAME_F21;  // 0x1b8
    const char * KEYNAME_F22;  // 0x1c0
    const char * KEYNAME_F23;  // 0x1c8
    const char * KEYNAME_F24;  // 0x1d0
    const char * KEYNAME_F25;  // 0x1d8
    const char * KEYNAME_F26;  // 0x1e0
    const char * KEYNAME_F27;  // 0x1e8
    const char * KEYNAME_F28;  // 0x1f0
    const char * KEYNAME_F29;  // 0x1f8
    const char * KEYNAME_F3;  // 0x200
    const char * KEYNAME_F30;  // 0x208
    const char * KEYNAME_F31;  // 0x210
    const char * KEYNAME_F32;  // 0x218
    const char * KEYNAME_F33;  // 0x220
    const char * KEYNAME_F34;  // 0x228
    const char * KEYNAME_F35;  // 0x230
    const char * KEYNAME_F4;  // 0x238
    const char * KEYNAME_F5;  // 0x240
    const char * KEYNAME_F6;  // 0x248
    const char * KEYNAME_F7;  // 0x250
    const char * KEYNAME_F8;  // 0x258
    const char * KEYNAME_F9;  // 0x260
    const char * KEYNAME_FIND;  // 0x268
    const char * KEYNAME_HELP;  // 0x270
    const char * KEYNAME_HOME;  // 0x278
    const char * KEYNAME_INSERT;  // 0x280
    const char * KEYNAME_INSERTCHAR;  // 0x288
    const char * KEYNAME_INSERTLINE;  // 0x290
    const char * KEYNAME_LEFTARROW;  // 0x298
    const char * KEYNAME_MENU;  // 0x2a0
    const char * KEYNAME_MODESWITCH;  // 0x2a8
    const char * KEYNAME_NEXT;  // 0x2b0
    const char * KEYNAME_PAGEDOWN;  // 0x2b8
    const char * KEYNAME_PAGEUP;  // 0x2c0
    const char * KEYNAME_PAUSE;  // 0x2c8
    const char * KEYNAME_PREV;  // 0x2d0
    const char * KEYNAME_PRINT;  // 0x2d8
    const char * KEYNAME_PRINTSCREEN;  // 0x2e0
    const char * KEYNAME_REDO;  // 0x2e8
    const char * KEYNAME_RESET;  // 0x2f0
    const char * KEYNAME_RIGHTARROW;  // 0x2f8
    const char * KEYNAME_SCROLLLOCK;  // 0x300
    const char * KEYNAME_SELECT;  // 0x308
    const char * KEYNAME_STOP;  // 0x310
    const char * KEYNAME_SYSREQ;  // 0x318
    const char * KEYNAME_SYSTEM;  // 0x320
    const char * KEYNAME_UNDO;  // 0x328
    const char * KEYNAME_UPARROW;  // 0x330
    const char * KEYNAME_USER;  // 0x338
    const unsigned long L;  // 0x340
    const unsigned long LEFT;  // 0x344
    const unsigned long LEFTBRACKET;  // 0x348
    const unsigned long M;  // 0x34c
    const unsigned long MINUS;  // 0x350
    const unsigned long N;  // 0x354
    const unsigned long NUMBER_0;  // 0x358
    const unsigned long NUMBER_1;  // 0x35c
    const unsigned long NUMBER_2;  // 0x360
    const unsigned long NUMBER_3;  // 0x364
    const unsigned long NUMBER_4;  // 0x368
    const unsigned long NUMBER_5;  // 0x36c
    const unsigned long NUMBER_6;  // 0x370
    const unsigned long NUMBER_7;  // 0x374
    const unsigned long NUMBER_8;  // 0x378
    const unsigned long NUMBER_9;  // 0x37c
    const unsigned long NUMPAD;  // 0x380
    const unsigned long NUMPAD_0;  // 0x384
    const unsigned long NUMPAD_1;  // 0x388
    const unsigned long NUMPAD_2;  // 0x38c
    const unsigned long NUMPAD_3;  // 0x390
    const unsigned long NUMPAD_4;  // 0x394
    const unsigned long NUMPAD_5;  // 0x398
    const unsigned long NUMPAD_6;  // 0x39c
    const unsigned long NUMPAD_7;  // 0x3a0
    const unsigned long NUMPAD_8;  // 0x3a4
    const unsigned long NUMPAD_9;  // 0x3a8
    const unsigned long NUMPAD_ADD;  // 0x3ac
    const unsigned long NUMPAD_DECIMAL;  // 0x3b0
    const unsigned long NUMPAD_DIVIDE;  // 0x3b4
    const unsigned long NUMPAD_ENTER;  // 0x3b8
    const unsigned long NUMPAD_MULTIPLY;  // 0x3bc
    const unsigned long NUMPAD_SUBTRACT;  // 0x3c0
    const unsigned long O;  // 0x3c4
    const unsigned long P;  // 0x3c8
    const unsigned long PAGE_DOWN;  // 0x3cc
    const unsigned long PAGE_UP;  // 0x3d0
    const unsigned long PERIOD;  // 0x3d4
    const unsigned long Q;  // 0x3d8
    const unsigned long QUOTE;  // 0x3dc
    const unsigned long R;  // 0x3e0
    const unsigned long RIGHT;  // 0x3e4
    const unsigned long RIGHTBRACKET;  // 0x3e8
    const unsigned long S;  // 0x3ec
    const unsigned long SEMICOLON;  // 0x3f0
    const unsigned long SHIFT;  // 0x3f4
    const unsigned long SLASH;  // 0x3f8
    const unsigned long SPACE;  // 0x3fc
    const char * STRING_BEGIN;  // 0x400
    const char * STRING_BREAK;  // 0x408
    const char * STRING_CLEARDISPLAY;  // 0x410
    const char * STRING_CLEARLINE;  // 0x418
    const char * STRING_DELETE;  // 0x420
    const char * STRING_DELETECHAR;  // 0x428
    const char * STRING_DELETELINE;  // 0x430
    const char * STRING_DOWNARROW;  // 0x438
    const char * STRING_END;  // 0x440
    const char * STRING_EXECUTE;  // 0x448
    const char * STRING_F1;  // 0x450
    const char * STRING_F10;  // 0x458
    const char * STRING_F11;  // 0x460
    const char * STRING_F12;  // 0x468
    const char * STRING_F13;  // 0x470
    const char * STRING_F14;  // 0x478
    const char * STRING_F15;  // 0x480
    const char * STRING_F16;  // 0x488
    const char * STRING_F17;  // 0x490
    const char * STRING_F18;  // 0x498
    const char * STRING_F19;  // 0x4a0
    const char * STRING_F2;  // 0x4a8
    const char * STRING_F20;  // 0x4b0
    const char * STRING_F21;  // 0x4b8
    const char * STRING_F22;  // 0x4c0
    const char * STRING_F23;  // 0x4c8
    const char * STRING_F24;  // 0x4d0
    const char * STRING_F25;  // 0x4d8
    const char * STRING_F26;  // 0x4e0
    const char * STRING_F27;  // 0x4e8
    const char * STRING_F28;  // 0x4f0
    const char * STRING_F29;  // 0x4f8
    const char * STRING_F3;  // 0x500
    const char * STRING_F30;  // 0x508
    const char * STRING_F31;  // 0x510
    const char * STRING_F32;  // 0x518
    const char * STRING_F33;  // 0x520
    const char * STRING_F34;  // 0x528
    const char * STRING_F35;  // 0x530
    const char * STRING_F4;  // 0x538
    const char * STRING_F5;  // 0x540
    const char * STRING_F6;  // 0x548
    const char * STRING_F7;  // 0x550
    const char * STRING_F8;  // 0x558
    const char * STRING_F9;  // 0x560
    const char * STRING_FIND;  // 0x568
    const char * STRING_HELP;  // 0x570
    const char * STRING_HOME;  // 0x578
    const char * STRING_INSERT;  // 0x580
    const char * STRING_INSERTCHAR;  // 0x588
    const char * STRING_INSERTLINE;  // 0x590
    const char * STRING_LEFTARROW;  // 0x598
    const char * STRING_MENU;  // 0x5a0
    const char * STRING_MODESWITCH;  // 0x5a8
    const char * STRING_NEXT;  // 0x5b0
    const char * STRING_PAGEDOWN;  // 0x5b8
    const char * STRING_PAGEUP;  // 0x5c0
    const char * STRING_PAUSE;  // 0x5c8
    const char * STRING_PREV;  // 0x5d0
    const char * STRING_PRINT;  // 0x5d8
    const char * STRING_PRINTSCREEN;  // 0x5e0
    const char * STRING_REDO;  // 0x5e8
    const char * STRING_RESET;  // 0x5f0
    const char * STRING_RIGHTARROW;  // 0x5f8
    const char * STRING_SCROLLLOCK;  // 0x600
    const char * STRING_SELECT;  // 0x608
    const char * STRING_STOP;  // 0x610
    const char * STRING_SYSREQ;  // 0x618
    const char * STRING_SYSTEM;  // 0x620
    const char * STRING_UNDO;  // 0x628
    const char * STRING_UPARROW;  // 0x630
    const char * STRING_USER;  // 0x638
    const unsigned long T;  // 0x640
    const unsigned long TAB;  // 0x644
    const unsigned long U;  // 0x648
    const unsigned long UP;  // 0x64c
    const unsigned long V;  // 0x650
    const unsigned long W;  // 0x654
    const unsigned long X;  // 0x658
    const unsigned long Y;  // 0x65c
    const unsigned long Z;  // 0x660
};

}  // namespace fl_ui

}  // namespace Classes

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
