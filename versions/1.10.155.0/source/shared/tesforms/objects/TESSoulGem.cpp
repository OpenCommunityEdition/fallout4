#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <new>

// @f4 0x14035b640
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_14035b650 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_14035b650

// @f4 0x14035b6a0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_14035b6b0 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_14035b6b0

// @f4 0x14035b6e0
// TESSoulGem::TESSoulGem   tessoulgem.cpp:36
namespace f4m_14035b6f0 {
struct FormVTable;
struct SoulGemForm
{
    const FormVTable* formVtable;
    uint64_t unidentified08;
    uint64_t unidentified10;
    uint16_t unidentified18;
    uint8_t formType;
    uint8_t unidentified1b;
    uint32_t unidentified1c;
    uint64_t unidentified20;
    uint64_t unidentified28;
    uint64_t unidentified30;
    uint64_t unidentified38;
    uint64_t unidentified40;
    uint64_t unidentified48;
    uint64_t unidentified50;
    uint64_t unidentified58;
    uint64_t unidentified60;
    const FormVTable* componentVtable68;
    uint64_t unidentified70;
    const FormVTable* componentVtable78;
    uint64_t unidentified80;
    uint64_t unidentified88;
    uint64_t unidentified90;
    uint64_t unidentified98;
    uint64_t unidentifieda0;
    uint64_t unidentifieda8;
    uint64_t unidentifiedb0;
    const FormVTable* componentVtableB8;
    uint64_t unidentifiedc0;
    const FormVTable* componentVtableC8;
    uint64_t unidentifiedd0;
    const FormVTable* componentVtableD8;
    uint64_t unidentifiede0;
    const FormVTable* componentVtableE8;
    uint64_t unidentifiedf0;
    const FormVTable* componentVtableF8;
    uint64_t unidentified100;
    uint64_t unidentified108;
    const FormVTable* componentVtable110;
    uint64_t unidentified118;
    uint64_t unidentified120;
    const FormVTable* componentVtable128;
    const FormVTable* componentVtable130;
    uint64_t unidentified138;
    uint64_t unidentified140;
    const FormVTable* componentVtable148;
    uint64_t unidentified150;
    uint64_t unidentified158;
    uint64_t unidentified160;
    const SoulGemForm* linkedGem;
    uint8_t containedSoul;
    uint8_t capacity;
};

extern const FormVTable DAT_142c81a98;
extern const FormVTable DAT_142c81de8;
extern const FormVTable DAT_142c81e38;
extern const FormVTable DAT_142c81e98;
extern const FormVTable DAT_142c81ef8;
extern const FormVTable DAT_142c81f38;
extern const FormVTable DAT_142c81f78;
extern const FormVTable DAT_142c81fb8;
extern const FormVTable DAT_142c81ff8;
extern const FormVTable DAT_142c82038;
extern const FormVTable DAT_142c82080;
extern const FormVTable DAT_142c820a8;

void TESObjectMISC_ctor(SoulGemForm* gem);
void TESForm_InitializeData(SoulGemForm* gem);

SoulGemForm* TESSoulGem_ctor(SoulGemForm* gem)
{
    TESObjectMISC_ctor(gem);
    gem->formVtable = &DAT_142c81a98;
    gem->componentVtable68 = &DAT_142c81de8;
    gem->componentVtable78 = &DAT_142c81e38;
    gem->componentVtableB8 = &DAT_142c81e98;
    gem->componentVtableC8 = &DAT_142c81ef8;
    gem->componentVtableD8 = &DAT_142c81f38;
    gem->componentVtableE8 = &DAT_142c81f78;
    gem->componentVtableF8 = &DAT_142c81fb8;
    gem->componentVtable110 = &DAT_142c81ff8;
    gem->componentVtable128 = &DAT_142c82038;
    gem->componentVtable130 = &DAT_142c82080;
    gem->componentVtable148 = &DAT_142c820a8;
    gem->formType = 0x36;
    gem->linkedGem = 0;
    gem->containedSoul = 0;
    gem->capacity = 0;
    TESForm_InitializeData(gem);
    return gem;
}
}   // namespace f4m_14035b6f0

// @f4 0x14035b7c0
// TESSoulGem::~TESSoulGem   tessoulgem.cpp:44
namespace f4m_14035b7d0 {
extern void* DAT_142c81a98[];
extern void* DAT_142c81de8[];
extern void* DAT_142c81e38[];
extern void* DAT_142c81e98[];
extern void* DAT_142c81ef8[];
extern void* DAT_142c81f38[];
extern void* DAT_142c81f78[];
extern void* DAT_142c81fb8[];
extern void* DAT_142c81ff8[];
extern void* DAT_142c82038[];
extern void* DAT_142c82080[];
extern void* DAT_142c820a8[];
struct Form{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void TESObjectMISC_ClearData();void TESObjectMISC_dtor();void TESSoulGem_dtor();};
void Form::TESSoulGem_dtor(){field0=DAT_142c81a98;field68=DAT_142c81de8;field78=DAT_142c81e38;fieldb8=DAT_142c81e98;fieldc8=DAT_142c81ef8;fieldd8=DAT_142c81f38;fielde8=DAT_142c81f78;fieldf8=DAT_142c81fb8;field110=DAT_142c81ff8;field128=DAT_142c82038;field130=DAT_142c82080;field148=DAT_142c820a8;TESObjectMISC_ClearData();TESObjectMISC_dtor();}
}   // namespace f4m_14035b7d0

// @f4 0x14035b880
// TESSoulGem::InitializeData   tessoulgem.cpp:51
namespace f4m_14035b890 {
// Sets a soul gem form's data to its defaults: no linked soul gem, empty and without capacity, then the form's own
// defaults.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
class TESForm
{
public:
    void TESForm_InitializeData();                // TESForm::InitializeData
};

// src: RTTI (TESSoulGem)
class TESSoulGem : public TESForm
{
public:
    void TESSoulGem_InitializeData();

    unsigned char unknown000[0x168];
    TESSoulGem* linkedSoulGem;
    int8_t currentSoul;
    int8_t soulCapacity;
};

void TESSoulGem::TESSoulGem_InitializeData()
{
    linkedSoulGem = 0;
    currentSoul = 0;
    soulCapacity = 0;
    TESForm::TESForm_InitializeData();
}
}   // namespace f4m_14035b890

// @f4 0x14035b8a0
// TESSoulGem::GetDefaultKeyword   tessoulgem.cpp:181
namespace f4m_14035b8b0 {
// TESSoulGem_GetDefaultKeyword: the pointer at +0x780 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_14035b8b0 {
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
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    void*    value;  // 780
};

Inner_14035b8b0* BSTSingletonImplicit_QInstance();

void* TESSoulGem_GetDefaultKeyword()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_14035b8b0

// @f4 0x14035b940
// TESSoulGem::GetSoulLevelValue   tessoulgem.cpp:151
namespace f4m_14035b950 {
extern uint32_t DAT_1436e78f0;
extern uint32_t DAT_1436e7920;
extern uint32_t DAT_1436e7950;
extern uint32_t DAT_1436e7980;
extern uint32_t DAT_1436e79b0;
// src: reasoned selection of a configured value by its one-based category.
uint32_t GetConfiguredCategoryValue(uint32_t category) {
  uint32_t value = 0;
  switch (category) {
  case 1:
    value = DAT_1436e78f0;
    break;
  case 2:
    value = DAT_1436e7920;
    break;
  case 3:
    value = DAT_1436e7950;
    break;
  case 4:
    value = DAT_1436e7980;
    break;
  case 5:
    value = DAT_1436e79b0;
    break;
  default:
    break;
  }
  return value;
}
}   // namespace f4m_14035b950

// @f4 0x14035b980
// TESSoulGem::LoadImpl   tessoulgem.cpp:65
namespace f4m_14035b990 {
// The parsed record the chunk handler reads from.  src: reasoned name
struct Record {
    uint8_t m_pad00[0x2b8];
    uint32_t m_field2b8;  // +0x2b8
};

// The object the chunk data is stored on.  src: reasoned name
struct ChunkTarget {
    uint8_t m_pad00[0x168];
    uint64_t m_field168;  // +0x168
    uint8_t m_field170;   // +0x170
    uint8_t m_field171;   // +0x171
};

// Reads the record's chunk type.  src: traced callee
extern "C" int TESFile_GetTESForm(Record* record);
// Reads a chunk payload into a buffer.  src: traced callee
extern "C" void TESFile_GetChunkData(Record* record, void* buffer, int size);

// Handles the sound chunks of a record.  src: reasoned name
void HandleSoundChunk(ChunkTarget* self, Record* record, uint32_t chunkType)
{
    if (record == 0)
        return;

    int kind = TESFile_GetTESForm(record);
    if (kind != 0x36)
        return;

    switch (chunkType) {
    case 0x304d414e:  // 'NAM0'
        if (record->m_field2b8 == 8) {
            uint32_t value;
            TESFile_GetChunkData(record, &value, 4);
            self->m_field168 = value;
        }
        break;
    case 0x4c554f53:  // 'SOUL'
        if (record->m_field2b8 == 1)
            TESFile_GetChunkData(record, &self->m_field170, 1);
        break;
    case 0x50434c53:  // 'SLCP'
        if (record->m_field2b8 == 1)
            TESFile_GetChunkData(record, &self->m_field171, kind - 0x35);
        break;
    }
}
}   // namespace f4m_14035b990

// @f4 0x14035ba60
// TESSoulGem::InitItemImpl   tessoulgem.cpp:100
namespace f4m_14035ba70 {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_1436e79d0[];
extern unsigned char DAT_1436cb140[];

void TESSoulGem_InitItemImpl(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x168);
    outputValue1 = value1;
    if (value1 == 0) {
        return;
    }
    const uint64_t callResult1 = TESForm_GetFile(arg1, (static_cast<uint32_t>(arg2) | 0xffffffffu));
    TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult1);
    const uint32_t value5 = outputValue1;
    const uint64_t callResult3 = TESForm_GetFormByNumericID(value5);
    const uint64_t callResult4 = RTDynamicCast(callResult3, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436e79d0), 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x168) = callResult4;
    return;
}
}   // namespace f4m_14035ba70

// @f4 0x14035bb00
// TESForm::InitItemTT<TESSoulGem,TESForm::DefaultFormIDResolver<TESSoulGem> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESSoulGem_DEFINED")
namespace f4m_14035bb10 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESSoulGem_DEFINED
#define F4_FORM_REFERENCE_TESSoulGem_DEFINED
class TESSoulGem : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<TESSoulGem>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESSoulGem*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_14035bb10
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESSoulGem_DEFINED")

// @f4 0x14035bb80
// ConcreteFormFactory<TESSoulGem,54>::ConcreteFormFactory<TESSoulGem,54>   tesform.h:206
namespace f4m_14035bb90 {
class TESForm;
class TESSoulGem;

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
ConcreteFormFactory<TESSoulGem, 54>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(54, this);
}
}   // namespace f4m_14035bb90

// @f4 0x14035bbf0
// ConcreteFormFactory<TESSoulGem,54>::~ConcreteFormFactory<TESSoulGem,54>   tesform.h:207
namespace f4m_14035bc00 {
class TESForm;
class TESSoulGem;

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
ConcreteFormFactory<TESSoulGem, 54>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(54);
    IFormFactory_dtor(this);
}
}   // namespace f4m_14035bc00

// @f4 0x14035bc50
// TESForm::DefaultFormIDResolver<TESSoulGem>::operator()   tesform.h:1147
namespace f4m_14035bc60 {
// src: RTTI
class TESSoulGem : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESSoulGem.
TESSoulGem* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESSoulGem*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_14035bc60

// @f4 0x14035bd10
// ConcreteFormFactory<TESSoulGem,54>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_14035bd20 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESSoulGem;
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

ConcreteFormFactory<TESSoulGem, 54>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESSoulGem, 54>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESSoulGem, 54>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14035bd20
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14035bd80
// ConcreteObjectFormFactory<TESSoulGem,54,97,9>::`scalar deleting destructor'
namespace f4m_14035bd90 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142c820e8[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESSoulGem; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESSoulGem(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c820e8;
    IFormFactory_UnregisterFormFactory(54);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14035bd90

// @f4 0x14035bdf0
// TESSoulGem::`scalar deleting destructor'
namespace f4m_14035be00 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESSoulGem_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESSoulGem_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESSoulGem_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14035be00

// @f4 0x14035be50
// ConcreteFormFactory<TESSoulGem,54>::Create   tesform.h:210
namespace f4m_14035be60 {
class MemoryManager;
class TESSoulGem;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESSoulGem* TESSoulGem_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESSoulGem, static_cast<ENUM_FORM_ID>(54)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESSoulGem* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESSoulGem* ConcreteFormFactory<TESSoulGem, static_cast<ENUM_FORM_ID>(54)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x178;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESSoulGem_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_14035be60

// @f4 0x14035bea0
// ConcreteFormFactory<TESSoulGem,54>::GetFormID   tesform.h:219
namespace f4m_14035beb0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESSoulGem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESSoulGemFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x36);
}
}   // namespace f4m_14035beb0

// @f4 0x14035beb0
// ConcreteFormFactory<TESSoulGem,54>::GetFormName   tesform.h:215
namespace f4m_14035bec0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14035bec0

// @f4 0x14035bec0
// ConcreteObjectFormFactory<TESSoulGem,54,97,9>::GetObjectCategory   tesform.h:235
namespace f4m_14035bed0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESSoulGem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESSoulGemFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x9);
}
}   // namespace f4m_14035bed0

// @f4 0x14035bed0
// ConcreteObjectFormFactory<TESSoulGem,54,97,9>::GetObjectName   tesform.h:233
namespace f4m_14035bee0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14035bee0

// @f4 0x14035bee0
// ConcreteObjectFormFactory<TESSoulGem,54,97,9>::GetObjectType   tesform.h:234
namespace f4m_14035bef0 {
class TESSoulGem;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<TESSoulGem, 54, 97, 9> {
public:
    virtual unsigned ConcreteObjectFormFactory_GetObjectType() const;
};

unsigned ConcreteObjectFormFactory<TESSoulGem, 54, 97, 9>::ConcreteObjectFormFactory_GetObjectType() const
{
    return 97;
}
}   // namespace f4m_14035bef0

// @f4 0x1429ca3c0
// `dynamic initializer for 'TESSoulGem::iSoulLevelValueCommon''   tessoulgem.cpp:30
namespace f4m_1429ca3d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESSoulGem_iSoulLevelValueCommon[];
void SettingT_InitCollection();
void destroy_iSoulLevelValueCommon();
int atexit_f(void (*callback)());

// src: string iSoulLevelValueCommon; registers the game setting and its exit handler.
int RegisterISoulLevelValueCommon() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESSoulGem_iSoulLevelValueCommon);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iSoulLevelValueCommon);
}
}   // namespace f4m_1429ca3d0

// @f4 0x1429ca420
// `dynamic initializer for 'TESSoulGem::iSoulLevelValueGrand''   tessoulgem.cpp:32
namespace f4m_1429ca430 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESSoulGem_iSoulLevelValueGrand[];
void SettingT_InitCollection();
void destroy_iSoulLevelValueGrand();
int atexit_f(void (*callback)());

// src: string iSoulLevelValueGrand; registers the game setting and its exit handler.
int RegisterISoulLevelValueGrand() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESSoulGem_iSoulLevelValueGrand);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iSoulLevelValueGrand);
}
}   // namespace f4m_1429ca430

// @f4 0x1429ca480
// `dynamic initializer for 'TESSoulGem::iSoulLevelValueGreater''   tessoulgem.cpp:31
namespace f4m_1429ca490 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESSoulGem_iSoulLevelValueGreater[];
void SettingT_InitCollection();
void destroy_iSoulLevelValueGreater();
int atexit_f(void (*callback)());

// src: string iSoulLevelValueGreater; registers the game setting and its exit handler.
int RegisterISoulLevelValueGreater() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESSoulGem_iSoulLevelValueGreater);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iSoulLevelValueGreater);
}
}   // namespace f4m_1429ca490

// @f4 0x1429ca4e0
// `dynamic initializer for 'TESSoulGem::iSoulLevelValueLesser''   tessoulgem.cpp:29
namespace f4m_1429ca4f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESSoulGem_iSoulLevelValueLesser[];
void SettingT_InitCollection();
void destroy_iSoulLevelValueLesser();
int atexit_f(void (*callback)());

// src: string iSoulLevelValueLesser; registers the game setting and its exit handler.
int RegisterISoulLevelValueLesser() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESSoulGem_iSoulLevelValueLesser);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iSoulLevelValueLesser);
}
}   // namespace f4m_1429ca4f0

// @f4 0x1429ca540
// `dynamic initializer for 'TESSoulGem::iSoulLevelValuePetty''   tessoulgem.cpp:28
namespace f4m_1429ca550 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESSoulGem_iSoulLevelValuePetty[];
void SettingT_InitCollection();
void destroy_iSoulLevelValuePetty();
int atexit_f(void (*callback)());

// src: string iSoulLevelValuePetty; registers the game setting and its exit handler.
int RegisterISoulLevelValuePetty() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESSoulGem_iSoulLevelValuePetty);
    etMemContextS = previousCategory;
    return atexit_f(destroy_iSoulLevelValuePetty);
}
}   // namespace f4m_1429ca550

// @f4 0x1429ca5a0
// `dynamic initializer for 'TESSoulGem::sSoulLevelNameCommon''   tessoulgem.cpp:23
namespace f4m_1429ca5b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESSoulGem_sSoulLevelNameCommon[];
void SettingT_InitCollection();
void destroy_sSoulLevelNameCommon();
int atexit_f(void (*callback)());

// src: string sSoulLevelNameCommon; registers the game setting and its exit handler.
int RegisterSSoulLevelNameCommon() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESSoulGem_sSoulLevelNameCommon);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sSoulLevelNameCommon);
}
}   // namespace f4m_1429ca5b0

// @f4 0x1429ca600
// `dynamic initializer for 'TESSoulGem::sSoulLevelNameGrand''   tessoulgem.cpp:25
namespace f4m_1429ca610 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESSoulGem_sSoulLevelNameGrand[];
void SettingT_InitCollection();
void destroy_sSoulLevelNameGrand();
int atexit_f(void (*callback)());

// src: string sSoulLevelNameGrand; registers the game setting and its exit handler.
int RegisterSSoulLevelNameGrand() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESSoulGem_sSoulLevelNameGrand);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sSoulLevelNameGrand);
}
}   // namespace f4m_1429ca610

// @f4 0x1429ca660
// `dynamic initializer for 'TESSoulGem::sSoulLevelNameGreater''   tessoulgem.cpp:24
namespace f4m_1429ca670 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESSoulGem_sSoulLevelNameGreater[];
void SettingT_InitCollection();
void destroy_sSoulLevelNameGreater();
int atexit_f(void (*callback)());

// src: string sSoulLevelNameGreater; registers the game setting and its exit handler.
int RegisterSSoulLevelNameGreater() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESSoulGem_sSoulLevelNameGreater);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sSoulLevelNameGreater);
}
}   // namespace f4m_1429ca670

// @f4 0x1429ca6c0
// `dynamic initializer for 'TESSoulGem::sSoulLevelNameLesser''   tessoulgem.cpp:22
namespace f4m_1429ca6d0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESSoulGem_sSoulLevelNameLesser[];
void SettingT_InitCollection();
void destroy_sSoulLevelNameLesser();
int atexit_f(void (*callback)());

// src: string sSoulLevelNameLesser; registers the game setting and its exit handler.
int RegisterSSoulLevelNameLesser() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESSoulGem_sSoulLevelNameLesser);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sSoulLevelNameLesser);
}
}   // namespace f4m_1429ca6d0

// @f4 0x1429ca720
// `dynamic initializer for 'TESSoulGem::sSoulLevelNamePetty''   tessoulgem.cpp:21
namespace f4m_1429ca730 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char TESSoulGem_sSoulLevelNamePetty[];
void SettingT_InitCollection();
void destroy_sSoulLevelNamePetty();
int atexit_f(void (*callback)());

// src: string sSoulLevelNamePetty; registers the game setting and its exit handler.
int RegisterSSoulLevelNamePetty() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(TESSoulGem_sSoulLevelNamePetty);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sSoulLevelNamePetty);
}
}   // namespace f4m_1429ca730

// @f4 0x1429ca780
// `anonymous namespace'::`dynamic initializer for 'sSoulGemFactory''   tessoulgem.cpp:17
namespace f4m_1429ca790 {
extern void* sSoulGemFactory_f;
extern void* DAT_142c82138[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sSoulGemFactory();
int atexit_f(void (*apFunc)());

void init_sSoulGemFactory()
{
	IFormFactory_RegisterFormFactory(0x36, &sSoulGemFactory_f);
	sSoulGemFactory_f = DAT_142c82138;
	atexit_f(destroy_sSoulGemFactory);
}
}   // namespace f4m_1429ca790

// @f4 0x142b67b40
// `dynamic atexit destructor for 'TESSoulGem::iSoulLevelValueCommon''
namespace f4m_142b67b50 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "iSoulLevelValueCommon" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESSoulGem_iSoulLevelValueCommon;

void SettingDestructor_iSoulLevelValueCommon()
{
    TESSoulGem_iSoulLevelValueCommon = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESSoulGem_iSoulLevelValueCommon);

    Setting_dtor(&TESSoulGem_iSoulLevelValueCommon);
}
}   // namespace f4m_142b67b50

// @f4 0x142b67b80
// `dynamic atexit destructor for 'TESSoulGem::iSoulLevelValueGrand''
namespace f4m_142b67b90 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "iSoulLevelValueGrand" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESSoulGem_iSoulLevelValueGrand;

void SettingDestructor_iSoulLevelValueGrand()
{
    TESSoulGem_iSoulLevelValueGrand = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESSoulGem_iSoulLevelValueGrand);

    Setting_dtor(&TESSoulGem_iSoulLevelValueGrand);
}
}   // namespace f4m_142b67b90

// @f4 0x142b67bc0
// `dynamic atexit destructor for 'TESSoulGem::iSoulLevelValueGreater''
namespace f4m_142b67bd0 {
struct GameSetting
{
    const void* dispatch;
};

struct GameSettingCollection;

struct CollectionDispatch
{
    void (*destroy)(GameSettingCollection* collection, uint32_t flags);
    void (*add)(GameSettingCollection* collection, GameSetting* setting);
    void (*remove)(GameSettingCollection* collection, GameSetting* setting);
};

struct GameSettingCollection
{
    const CollectionDispatch* dispatch;
};

extern const void* DAT_142c4a918[];
extern GameSetting TESSoulGem_iSoulLevelValueGreater;
extern GameSettingCollection* SettingT_pCollection;

void SettingT_InitCollection();
void Setting_dtor(GameSetting* setting);

void destroy_iSoulLevelValueGreater()
{
    TESSoulGem_iSoulLevelValueGreater.dispatch = DAT_142c4a918;
    SettingT_InitCollection();
    GameSettingCollection* collection = SettingT_pCollection;
    collection->dispatch->remove(collection, &TESSoulGem_iSoulLevelValueGreater);
    return Setting_dtor(&TESSoulGem_iSoulLevelValueGreater);
}
}   // namespace f4m_142b67bd0

// @f4 0x142b67c00
// `dynamic atexit destructor for 'TESSoulGem::iSoulLevelValueLesser''
namespace f4m_142b67c10 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "iSoulLevelValueLesser" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESSoulGem_iSoulLevelValueLesser;

void SettingDestructor_iSoulLevelValueLesser()
{
    TESSoulGem_iSoulLevelValueLesser = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESSoulGem_iSoulLevelValueLesser);

    Setting_dtor(&TESSoulGem_iSoulLevelValueLesser);
}
}   // namespace f4m_142b67c10

// @f4 0x142b67c40
// `dynamic atexit destructor for 'TESSoulGem::iSoulLevelValuePetty''
namespace f4m_142b67c50 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting TESSoulGem_iSoulLevelValuePetty;
extern SettingCollection* SettingT_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void destroy_iSoulLevelValuePetty()
{
    TESSoulGem_iSoulLevelValuePetty.vtable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESSoulGem_iSoulLevelValuePetty);
    Setting_dtor(&TESSoulGem_iSoulLevelValuePetty);
}
}   // namespace f4m_142b67c50

// @f4 0x142b67c80
// `dynamic atexit destructor for 'TESSoulGem::sSoulLevelNameCommon''
namespace f4m_142b67c90 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sSoulLevelNameCommon" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESSoulGem_sSoulLevelNameCommon;

void SettingDestructor_sSoulLevelNameCommon()
{
    TESSoulGem_sSoulLevelNameCommon = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESSoulGem_sSoulLevelNameCommon);

    Setting_dtor(&TESSoulGem_sSoulLevelNameCommon);
}
}   // namespace f4m_142b67c90

// @f4 0x142b67cc0
// `dynamic atexit destructor for 'TESSoulGem::sSoulLevelNameGrand''
namespace f4m_142b67cd0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sSoulLevelNameGrand" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESSoulGem_sSoulLevelNameGrand;

void SettingDestructor_sSoulLevelNameGrand()
{
    TESSoulGem_sSoulLevelNameGrand = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESSoulGem_sSoulLevelNameGrand);

    Setting_dtor(&TESSoulGem_sSoulLevelNameGrand);
}
}   // namespace f4m_142b67cd0

// @f4 0x142b67d00
// `dynamic atexit destructor for 'TESSoulGem::sSoulLevelNameGreater''
namespace f4m_142b67d10 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sSoulLevelNameGreater" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESSoulGem_sSoulLevelNameGreater;

void SettingDestructor_sSoulLevelNameGreater()
{
    TESSoulGem_sSoulLevelNameGreater = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESSoulGem_sSoulLevelNameGreater);

    Setting_dtor(&TESSoulGem_sSoulLevelNameGreater);
}
}   // namespace f4m_142b67d10

// @f4 0x142b67d40
// `dynamic atexit destructor for 'TESSoulGem::sSoulLevelNameLesser''
namespace f4m_142b67d50 {
class GameSettingCollection;

// Private stand-ins (Q5 debt until shared headers land).
template <class Owner>
class SettingT {
public:
    virtual ~SettingT();
    virtual void set(const Owner* setting);
};

class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void remove(const void* setting);
    virtual void add(const void* setting);
};

extern SettingT<GameSettingCollection> TESSoulGem_sSoulLevelNameLesser;   // the setting object storage
extern GameSettingCollection* SettingT_pCollection;            // owning collection

void SettingT_InitCollection();
void Setting_dtor(void* setting);

// Builds the setting in place, runs the pre-add hook, registers it with the
// game's settings collection, then hands it to the shared disposer.
void destroy_sSoulLevelNameLesser()
{
    new (&TESSoulGem_sSoulLevelNameLesser) SettingT<GameSettingCollection>();

    SettingT_InitCollection();

    SettingT_pCollection->add(&TESSoulGem_sSoulLevelNameLesser);

    Setting_dtor(&TESSoulGem_sSoulLevelNameLesser);
}
}   // namespace f4m_142b67d50

// @f4 0x142b67d80
// `dynamic atexit destructor for 'TESSoulGem::sSoulLevelNamePetty''
namespace f4m_142b67d90 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sSoulLevelNamePetty" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESSoulGem_sSoulLevelNamePetty;

void SettingDestructor_sSoulLevelNamePetty()
{
    TESSoulGem_sSoulLevelNamePetty = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESSoulGem_sSoulLevelNamePetty);

    Setting_dtor(&TESSoulGem_sSoulLevelNamePetty);
}
}   // namespace f4m_142b67d90
