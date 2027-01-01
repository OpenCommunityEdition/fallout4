#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14031b190
// TESKey::TESKey   teskey.cpp:22
namespace f4m_14031b1a0 {
uint64_t TESObjectMISC_ctor();
uint64_t TESForm_SetInitialized(uint64_t, uint8_t);

extern unsigned char DAT_142c779a8[];
extern unsigned char DAT_142c77cf8[];
extern unsigned char DAT_142c77d48[];
extern unsigned char DAT_142c77da8[];
extern unsigned char DAT_142c77e08[];
extern unsigned char DAT_142c77e48[];
extern unsigned char DAT_142c77e88[];
extern unsigned char DAT_142c77ec8[];
extern unsigned char DAT_142c77f08[];
extern unsigned char DAT_142c77f48[];
extern unsigned char DAT_142c77f90[];
extern unsigned char DAT_142c77fb8[];

uint64_t TESKey_ctor(uint64_t arg1)
{
    TESObjectMISC_ctor();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c779a8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(DAT_142c77cf8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = reinterpret_cast<uintptr_t>(DAT_142c77d48);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x2f;
    *reinterpret_cast<uint64_t*>(arg1 + 0xb8) = reinterpret_cast<uintptr_t>(DAT_142c77da8);
    *reinterpret_cast<uint64_t*>(arg1 + 0xc8) = reinterpret_cast<uintptr_t>(DAT_142c77e08);
    *reinterpret_cast<uint64_t*>(arg1 + 0xd8) = reinterpret_cast<uintptr_t>(DAT_142c77e48);
    *reinterpret_cast<uint64_t*>(arg1 + 0xe8) = reinterpret_cast<uintptr_t>(DAT_142c77e88);
    *reinterpret_cast<uint64_t*>(arg1 + 0xf8) = reinterpret_cast<uintptr_t>(DAT_142c77ec8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x110) = reinterpret_cast<uintptr_t>(DAT_142c77f08);
    *reinterpret_cast<uint64_t*>(arg1 + 0x128) = reinterpret_cast<uintptr_t>(DAT_142c77f48);
    *reinterpret_cast<uint64_t*>(arg1 + 0x130) = reinterpret_cast<uintptr_t>(DAT_142c77f90);
    *reinterpret_cast<uint64_t*>(arg1 + 0x148) = reinterpret_cast<uintptr_t>(DAT_142c77fb8);
    TESForm_SetInitialized(arg1, 1);
    return arg1;
}
}   // namespace f4m_14031b1a0

// @f4 0x14031b260
// TESKey::~TESKey   teskey.cpp:29
namespace f4m_14031b270 {
// src: RTTI and vtables from the target identify TESKey.
// Reference: FNV teskey.cpp lifecycle ordering. Explicit ABI storage view; complete polymorphic headers remain pending.
extern const unsigned char DAT_142c779a8[];
extern const unsigned char DAT_142c77cf8[];
extern const unsigned char DAT_142c77d48[];
extern const unsigned char DAT_142c77da8[];
extern const unsigned char DAT_142c77e08[];
extern const unsigned char DAT_142c77e48[];
extern const unsigned char DAT_142c77e88[];
extern const unsigned char DAT_142c77ec8[];
extern const unsigned char DAT_142c77f08[];
extern const unsigned char DAT_142c77f48[];
extern const unsigned char DAT_142c77f90[];
extern const unsigned char DAT_142c77fb8[];
struct TESKey;void TESObjectMISC_dtor(TESKey*);
struct TESKey {
const void* vtable0;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
const void* vtable68;
unsigned __int64 field70;
const void* vtable78;
unsigned __int64 field80;
unsigned __int64 field88;
unsigned __int64 field90;
unsigned __int64 field98;
unsigned __int64 fielda0;
unsigned __int64 fielda8;
unsigned __int64 fieldb0;
const void* vtableb8;
unsigned __int64 fieldc0;
const void* vtablec8;
unsigned __int64 fieldd0;
const void* vtabled8;
unsigned __int64 fielde0;
const void* vtablee8;
unsigned __int64 fieldf0;
const void* vtablef8;
unsigned __int64 field100;
unsigned __int64 field108;
const void* vtable110;
unsigned __int64 field118;
unsigned __int64 field120;
const void* vtable128;
const void* vtable130;
unsigned __int64 field138;
unsigned __int64 field140;
const void* vtable148;
void TESObjectMISC_ClearData();~TESKey();};
TESKey::~TESKey(){
vtable0=DAT_142c779a8;
vtable68=DAT_142c77cf8;
vtable78=DAT_142c77d48;
vtableb8=DAT_142c77da8;
vtablec8=DAT_142c77e08;
vtabled8=DAT_142c77e48;
vtablee8=DAT_142c77e88;
vtablef8=DAT_142c77ec8;
vtable110=DAT_142c77f08;
vtable128=DAT_142c77f48;
vtable130=DAT_142c77f90;
vtable148=DAT_142c77fb8;
TESObjectMISC_ClearData();TESObjectMISC_dtor(this);}
}   // namespace f4m_14031b270

// @f4 0x14031b320
// TESKey::GetDefaultKeyword   teskey.cpp:37
namespace f4m_14031b330 {
// TESKey_GetDefaultKeyword: the pointer at +0x770 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_14031b330 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    void*    value;  // 770
};

Inner_14031b330* BSTSingletonImplicit_QInstance();

void* TESKey_GetDefaultKeyword()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_14031b330

// @f4 0x14031b340
// ConcreteFormFactory<TESKey,47>::ConcreteFormFactory<TESKey,47>   tesform.h:206
namespace f4m_14031b350 {
class TESForm;
class TESKey;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESKey, 47>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(47, this);
}
}   // namespace f4m_14031b350

// @f4 0x14031b3b0
// ConcreteFormFactory<TESKey,47>::~ConcreteFormFactory<TESKey,47>   tesform.h:207
namespace f4m_14031b3c0 {
class TESForm;
class TESKey;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESKey, 47>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(47);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14031b3c0

// @f4 0x14031b490
// ConcreteFormFactory<TESKey,47>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14031b4a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESKey;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESKey, 47>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESKey, 47>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESKey, 47>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14031b4a0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031b500
// ConcreteObjectFormFactory<TESKey,47,19,1>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14031b510 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESKey;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESKey, 47>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESKey, 47>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESKey, 47>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14031b510
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14031b570
// TESKey::`scalar deleting destructor'
namespace f4m_14031b580 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESKey_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESKey_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESKey_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14031b580

// @f4 0x14031b5d0
// ConcreteFormFactory<TESKey,47>::Create   tesform.h:210
namespace f4m_14031b5e0 {
class MemoryManager;
class TESKey;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESKey* TESKey_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESKey, static_cast<ENUM_FORM_ID>(47)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESKey* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESKey* ConcreteFormFactory<TESKey, static_cast<ENUM_FORM_ID>(47)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x168;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESKey_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_14031b5e0

// @f4 0x14031b620
// ConcreteFormFactory<TESKey,47>::GetFormID   tesform.h:219
namespace f4m_14031b630 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESKey factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESKeyFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x2f);
}
}   // namespace f4m_14031b630

// @f4 0x14031b630
// ConcreteFormFactory<TESKey,47>::GetFormName   tesform.h:215
namespace f4m_14031b640 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14031b640

// @f4 0x14031b640
// ConcreteObjectFormFactory<TESKey,47,19,1>::GetObjectCategory   tesform.h:235
namespace f4m_14031b650 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESKey factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESKeyFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace f4m_14031b650

// @f4 0x14031b650
// ConcreteObjectFormFactory<TESKey,47,19,1>::GetObjectName   tesform.h:233
namespace f4m_14031b660 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14031b660

// @f4 0x14031b660
// ConcreteObjectFormFactory<TESKey,47,19,1>::GetObjectType   tesform.h:234
namespace f4m_14031b670 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESKey factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESKeyFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x13);
}
}   // namespace f4m_14031b670

// @f4 0x14031b670
// TESObjectMISC::LoadImpl   tesobjectmisc.h:166
namespace f4m_14031b680 {
// Does nothing (an empty override or callback).
void TESObjectMISC_LoadImpl()
{
}
}   // namespace f4m_14031b680

// @f4 0x14031b680
// TESObjectMISC::SaveImpl   tesobjectmisc.h:165
namespace f4m_14031b690 {
class TESObjectMISC;

// src: RTTI and CommonLibF4, TESObjectMISC::SaveImpl, slot 0x67.
extern "C" void TESObjectMISC_SaveImpl(TESObjectMISC*)
{
}
}   // namespace f4m_14031b690

// @f4 0x1429c3df0
// `anonymous namespace'::`dynamic initializer for 'sKeyFactory''   teskey.cpp:17
namespace f4m_1429c3e00 {
extern void* sKeyFactory_f;
extern void* DAT_142c78048[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sKeyFactory();
int atexit_f(void (*apFunc)());

void init_sKeyFactory()
{
	IFormFactory_RegisterFormFactory(0x2f, &sKeyFactory_f);
	sKeyFactory_f = DAT_142c78048;
	atexit_f(destroy_sKeyFactory);
}
}   // namespace f4m_1429c3e00
