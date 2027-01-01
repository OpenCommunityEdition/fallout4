#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <intrin.h>
#include <float.h>
#include <stdint.h>
#include "BSSimpleList.h"
#include <type_traits>
#include <emmintrin.h>
#include <new>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140efafe0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140efaff0 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140efaff0

// @f4 0x140efb000
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140efb010 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140efb010

// @f4 0x140efb040
// hkMath::quadReciprocal   hkssemathfuncs.inl:74
namespace f4m_140efb050 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_140efb050

// @f4 0x140efb060
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140efb070 {
struct Pair140efb070 { int value; };

Pair140efb070* lambda_3917b636_ctor(Pair140efb070* self, Pair140efb070* other)
{
    self->value = other->value;
    return self;
}
}   // namespace f4m_140efb070

// @f4 0x140efb070
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140efb080 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140efb080

// @f4 0x140efb0c0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140efb0d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140efb0d0

// @f4 0x140efbc10
// PlayerCharacter::RemoveActorFromPlayercombatList   playercharacter_combat.cpp:201
namespace f4m_140efbc20 {
// Forwards to the attached component at offset 0xC78, when there is one.

struct Component140efbc20
{
	void CombatGroup_RemoveTarget();

	uint64_t unk00;  // 00
};

struct Owner140efbc20
{
	void PlayerCharacter_RemoveActorFromPlayercombatList();

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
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
	uint64_t unk780;  // 780
	uint64_t unk788;  // 788
	uint64_t unk790;  // 790
	uint64_t unk798;  // 798
	uint64_t unk7A0;  // 7A0
	uint64_t unk7A8;  // 7A8
	uint64_t unk7B0;  // 7B0
	uint64_t unk7B8;  // 7B8
	uint64_t unk7C0;  // 7C0
	uint64_t unk7C8;  // 7C8
	uint64_t unk7D0;  // 7D0
	uint64_t unk7D8;  // 7D8
	uint64_t unk7E0;  // 7E0
	uint64_t unk7E8;  // 7E8
	uint64_t unk7F0;  // 7F0
	uint64_t unk7F8;  // 7F8
	uint64_t unk800;  // 800
	uint64_t unk808;  // 808
	uint64_t unk810;  // 810
	uint64_t unk818;  // 818
	uint64_t unk820;  // 820
	uint64_t unk828;  // 828
	uint64_t unk830;  // 830
	uint64_t unk838;  // 838
	uint64_t unk840;  // 840
	uint64_t unk848;  // 848
	uint64_t unk850;  // 850
	uint64_t unk858;  // 858
	uint64_t unk860;  // 860
	uint64_t unk868;  // 868
	uint64_t unk870;  // 870
	uint64_t unk878;  // 878
	uint64_t unk880;  // 880
	uint64_t unk888;  // 888
	uint64_t unk890;  // 890
	uint64_t unk898;  // 898
	uint64_t unk8A0;  // 8A0
	uint64_t unk8A8;  // 8A8
	uint64_t unk8B0;  // 8B0
	uint64_t unk8B8;  // 8B8
	uint64_t unk8C0;  // 8C0
	uint64_t unk8C8;  // 8C8
	uint64_t unk8D0;  // 8D0
	uint64_t unk8D8;  // 8D8
	uint64_t unk8E0;  // 8E0
	uint64_t unk8E8;  // 8E8
	uint64_t unk8F0;  // 8F0
	uint64_t unk8F8;  // 8F8
	uint64_t unk900;  // 900
	uint64_t unk908;  // 908
	uint64_t unk910;  // 910
	uint64_t unk918;  // 918
	uint64_t unk920;  // 920
	uint64_t unk928;  // 928
	uint64_t unk930;  // 930
	uint64_t unk938;  // 938
	uint64_t unk940;  // 940
	uint64_t unk948;  // 948
	uint64_t unk950;  // 950
	uint64_t unk958;  // 958
	uint64_t unk960;  // 960
	uint64_t unk968;  // 968
	uint64_t unk970;  // 970
	uint64_t unk978;  // 978
	uint64_t unk980;  // 980
	uint64_t unk988;  // 988
	uint64_t unk990;  // 990
	uint64_t unk998;  // 998
	uint64_t unk9A0;  // 9A0
	uint64_t unk9A8;  // 9A8
	uint64_t unk9B0;  // 9B0
	uint64_t unk9B8;  // 9B8
	uint64_t unk9C0;  // 9C0
	uint64_t unk9C8;  // 9C8
	uint64_t unk9D0;  // 9D0
	uint64_t unk9D8;  // 9D8
	uint64_t unk9E0;  // 9E0
	uint64_t unk9E8;  // 9E8
	uint64_t unk9F0;  // 9F0
	uint64_t unk9F8;  // 9F8
	uint64_t unkA00;  // A00
	uint64_t unkA08;  // A08
	uint64_t unkA10;  // A10
	uint64_t unkA18;  // A18
	uint64_t unkA20;  // A20
	uint64_t unkA28;  // A28
	uint64_t unkA30;  // A30
	uint64_t unkA38;  // A38
	uint64_t unkA40;  // A40
	uint64_t unkA48;  // A48
	uint64_t unkA50;  // A50
	uint64_t unkA58;  // A58
	uint64_t unkA60;  // A60
	uint64_t unkA68;  // A68
	uint64_t unkA70;  // A70
	uint64_t unkA78;  // A78
	uint64_t unkA80;  // A80
	uint64_t unkA88;  // A88
	uint64_t unkA90;  // A90
	uint64_t unkA98;  // A98
	uint64_t unkAA0;  // AA0
	uint64_t unkAA8;  // AA8
	uint64_t unkAB0;  // AB0
	uint64_t unkAB8;  // AB8
	uint64_t unkAC0;  // AC0
	uint64_t unkAC8;  // AC8
	uint64_t unkAD0;  // AD0
	uint64_t unkAD8;  // AD8
	uint64_t unkAE0;  // AE0
	uint64_t unkAE8;  // AE8
	uint64_t unkAF0;  // AF0
	uint64_t unkAF8;  // AF8
	uint64_t unkB00;  // B00
	uint64_t unkB08;  // B08
	uint64_t unkB10;  // B10
	uint64_t unkB18;  // B18
	uint64_t unkB20;  // B20
	uint64_t unkB28;  // B28
	uint64_t unkB30;  // B30
	uint64_t unkB38;  // B38
	uint64_t unkB40;  // B40
	uint64_t unkB48;  // B48
	uint64_t unkB50;  // B50
	uint64_t unkB58;  // B58
	uint64_t unkB60;  // B60
	uint64_t unkB68;  // B68
	uint64_t unkB70;  // B70
	uint64_t unkB78;  // B78
	uint64_t unkB80;  // B80
	uint64_t unkB88;  // B88
	uint64_t unkB90;  // B90
	uint64_t unkB98;  // B98
	uint64_t unkBA0;  // BA0
	uint64_t unkBA8;  // BA8
	uint64_t unkBB0;  // BB0
	uint64_t unkBB8;  // BB8
	uint64_t unkBC0;  // BC0
	uint64_t unkBC8;  // BC8
	uint64_t unkBD0;  // BD0
	uint64_t unkBD8;  // BD8
	uint64_t unkBE0;  // BE0
	uint64_t unkBE8;  // BE8
	uint64_t unkBF0;  // BF0
	uint64_t unkBF8;  // BF8
	uint64_t unkC00;  // C00
	uint64_t unkC08;  // C08
	uint64_t unkC10;  // C10
	uint64_t unkC18;  // C18
	uint64_t unkC20;  // C20
	uint64_t unkC28;  // C28
	uint64_t unkC30;  // C30
	uint64_t unkC38;  // C38
	uint64_t unkC40;  // C40
	uint64_t unkC48;  // C48
	uint64_t unkC50;  // C50
	uint64_t unkC58;  // C58
	uint64_t unkC60;  // C60
	uint64_t unkC68;  // C68
	uint64_t unkC70;  // C70
	Component140efbc20* component;  // C78
};

void Owner140efbc20::PlayerCharacter_RemoveActorFromPlayercombatList()
{
	if (component)
		component->CombatGroup_RemoveTarget();
}
}   // namespace f4m_140efbc20

// @f4 0x140efbc30
// PlayerCharacter::AddActorToPlayerCombatList   playercharacter_combat.cpp:209
namespace f4m_140efbc40 {
extern "C" void* CombatManager_CreateCombatGroup(void* self);
extern "C" void CombatGroup_AddMember(void* self, void* obj);
extern "C" void CombatGroup_AddTarget(void* self, void* arg);
extern "C" void Actor_NotifyCombatStateChanged(void* self, int flag);
extern "C" void* DAT_1459d9dc8;

struct Cls_140efbc40 {
    uint8_t unk00[0xc78];
    void* unk_c78;
};

extern "C" void PlayerCharacter_AddActorToPlayerCombatList(Cls_140efbc40* self, void* arg)
{
    bool created = (self->unk_c78 == nullptr);
    if (created) {
        void* obj = CombatManager_CreateCombatGroup(DAT_1459d9dc8);
        self->unk_c78 = obj;
        CombatGroup_AddMember(obj, self);
    }
    CombatGroup_AddTarget(self->unk_c78, arg);
    if (created) {
        Actor_NotifyCombatStateChanged(self, 1);
    }
}
}   // namespace f4m_140efbc40

// @f4 0x140efbcb0
// PlayerCharacter::UpdatePlayerCombat   playercharacter_combat.cpp:274
namespace f4m_140efbcc0 {
class ActorValueInfo;
class ActorValue {
public:
  char pad[0xd8];
  ActorValueInfo *pInfo;
};
extern ActorValue &BSTSingletonImplicit_QInstance();
class AIProcess {
public:
  void SetRegenDelay(const ActorValueInfo &arInfo, float afValue);
  void AIProcess_SetNumberGuardsArresting(bool abValue);
};
class Actor;
class CombatGroup {
public:
  char pad[0x18];
  unsigned uiTargetCount;
  void RemoveMember(Actor *apActor);
};
template <int INDEX_BITS, int AGE_BITS> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
};
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
  Untyped kHandle;
  BSPointerHandle(const BSPointerHandle &arHandle) : kHandle(arHandle.kHandle) {}
};
enum ACTOR_COMBAT_STATE { ACTOR_COMBAT_STATE_NONE };
class CombatPositionMap {
public:
  enum POSITION { POSITION_0, POSITION_1, POSITION_2 };
  void UnreservePosition(BSPointerHandle<Actor> ahActor, POSITION aePosition);
  void ReservePosition(Actor *apActor, const NiPoint3 &arLocation, POSITION aePosition);
};
class PlayerEvaluateCombatFunctor {
public:
  PlayerEvaluateCombatFunctor() : uiCount(0), uiCombatCount(0) {}
  unsigned uiCount;
  unsigned uiCombatCount;
};
class CombatManager {
public:
  template <class T> void ForEachCombatGroupMember(T &arFunctor) const;
};
struct PickRefStateChangedEvent {
  bool bA;
  bool bB;
};
template <class T> class BSTEventSource {
public:
  void Notify(const T &arEvent);
};
struct PickRefEventSource {
  char pad[0x10];
  BSTEventSource<PickRefStateChangedEvent> kSource;
};
extern PickRefEventSource *BSTGlobalEvent_EventSource_ctor(void *apStorage, void *apArg);
extern PickRefEventSource *DAT_1458d42c0;
extern char DAT_1458d42d0[];
extern char *DAT_1458cec18;
inline PickRefEventSource *GetPickRefEventSource() {
  if (!DAT_1458d42c0)
    DAT_1458d42c0 = BSTGlobalEvent_EventSource_ctor(DAT_1458d42d0, DAT_1458cec18 + 0x10);
  return DAT_1458d42c0;
}
extern CombatManager *DAT_1459d9dc8;
extern CombatPositionMap *DAT_145a5cd58;
extern BSPointerHandle<Actor> hPlayer;
class Actor {
public:
  char pad0[0xd0];
  NiPoint3 location;
  char pad1[0x300 - 0xdc];
  AIProcess *currentProcess;
  void NotifyCombatStateChanged(ACTOR_COMBAT_STATE aeState);
  float GetDamagedActorValueRegenDelay(const ActorValueInfo &arInfo) const;
  void ResetRegenDelay(const ActorValueInfo &arInfo,
                       const ActorValueInfo &arDamagedInfo) {
    currentProcess->SetRegenDelay(
        arInfo, GetDamagedActorValueRegenDelay(arDamagedInfo));
  }
};
class PlayerCharacter : public Actor {
public:
  char pad2[0xc78 - 0x308];
  CombatGroup *pCombatGroup;
  char pad3[0xcb4 - 0xc80];
  float fCombatTimer;
  char pad4[0xcc4 - 0xcb8];
  unsigned uiNumberOfCombatTargets;
  char pad5[0xdff - 0xcc8];
  unsigned char bInCombat : 1;
  unsigned char bPositionReserved : 1;
  void UpdatePlayerCombat(float afDelta);
  bool EvaluateCombat() {
    PlayerEvaluateCombatFunctor functor;
    DAT_1459d9dc8->ForEachCombatGroupMember(functor);
    uiNumberOfCombatTargets = functor.uiCount;
    return functor.uiCombatCount != 0;
  }
};
// src: PC_PDB_2019 0x140efbcc0
void PlayerCharacter::UpdatePlayerCombat(float afDelta) {
  if (pCombatGroup && !pCombatGroup->uiTargetCount) {
    pCombatGroup->RemoveMember(this);
    pCombatGroup = 0;
    NotifyCombatStateChanged(ACTOR_COMBAT_STATE_NONE);
  }
  if (pCombatGroup)
    fCombatTimer += afDelta;
  else
    fCombatTimer = 0;
  if (EvaluateCombat() || (pCombatGroup && pCombatGroup->uiTargetCount)) {
    if (!bPositionReserved) {
      PickRefStateChangedEvent event = {true, true};
      GetPickRefEventSource()->kSource.Notify(event);
    }
    DAT_145a5cd58->ReservePosition(this, location, CombatPositionMap::POSITION_0);
    bPositionReserved = true;
  } else {
    if (bPositionReserved && currentProcess) {
      DAT_145a5cd58->UnreservePosition(hPlayer, CombatPositionMap::POSITION_2);
      ResetRegenDelay(*BSTSingletonImplicit_QInstance().pInfo, *BSTSingletonImplicit_QInstance().pInfo);
    }
    bPositionReserved = false;
    if (currentProcess)
      currentProcess->AIProcess_SetNumberGuardsArresting(false);
  }
}
}   // namespace f4m_140efbcc0

// @f4 0x140efbe70
// PlayerCharacter::StopPlayerCombat   playercharacter_combat.cpp:321
namespace f4m_140efbe80 {
extern "C" void CombatGroup_RemoveMember(void* a, void* b);
extern "C" void Actor_NotifyCombatStateChanged(void* self, int flag);

extern "C" void PlayerCharacter_StopPlayerCombat(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* ptr = *reinterpret_cast<void**>(p + 0xC78);
    if (ptr != nullptr) {
        CombatGroup_RemoveMember(ptr, self);
        *reinterpret_cast<void**>(p + 0xC78) = nullptr;
        Actor_NotifyCombatStateChanged(self, 0);
    }
}
}   // namespace f4m_140efbe80

// @f4 0x140efbfe0
// PlayerCharacter::CheckValidTarget   playercharacter_combat.cpp:404
namespace f4m_140efbff0 {
class PlayerCharacter;

// src: RTTI (slot 244 of PlayerCharacter's vtable); the function's name is not known. It returns true.
bool PlayerCharacter_CheckValidTarget(PlayerCharacter* object)
{
    return true;
}
}   // namespace f4m_140efbff0

// @f4 0x140efbff0
// PlayerCharacter::CanUseCover   playercharacter_combat.cpp:466
namespace f4m_140efc000 {
struct PlayerCharacter;

struct PlayerCharacterVtbl
{
    char pad[0x470];
    bool (__fastcall *Is3rdPersonVisible)(PlayerCharacter*);
};

struct PlayerCharacter  // src: PC_PDB_2019 0x140efc000
{
    PlayerCharacterVtbl* vtbl;  // 0x000
    char pad1[0x12c];           // 0x008
    unsigned int weaponStateBits;  // 0x134
};

struct TESObjectWEAP
{
    char pad[0x2cf];
    char eType;  // src: PDB 1.10.155
};

struct TBO_InstanceData  // src: PDB 1.10.155
{
    virtual ~TBO_InstanceData();
    volatile long refCount;  // BSIntrusiveRefCounted
};

struct BGSObjectInstanceT_TESObjectWEAP
{
    TESObjectWEAP* pObject;           // 0x00
    TBO_InstanceData* pInstanceData;  // 0x08
};

extern unsigned BGSEquipIndex_DEFAULT;

void Actor_GetCurrentWeapon(PlayerCharacter*, BGSObjectInstanceT_TESObjectWEAP*, int);  // Actor::GetCurrentWeapon

// PlayerCharacter::CanUseCover  // src: PC_PDB_2019 0x140efc000
extern "C" bool PlayerCharacter_CanUseCover(PlayerCharacter* player)
{
    BGSObjectInstanceT_TESObjectWEAP weapon;
    Actor_GetCurrentWeapon(player, &weapon, BGSEquipIndex_DEFAULT);

    bool canUse = !player->vtbl->Is3rdPersonVisible(player)
        && weapon.pObject != nullptr
        && (weapon.pObject->eType == 7 || weapon.pObject->eType == 9)
        && (((int)(player->weaponStateBits >> 1)) & 7) >= 3;

    TBO_InstanceData* instanceData = weapon.pInstanceData;
    if (instanceData != nullptr && _InterlockedDecrement(&instanceData->refCount) == 0)
        delete instanceData;

    return canUse;
}
}   // namespace f4m_140efc000

// @f4 0x140efc070
// PlayerCharacter::UpdateCover   playercharacter_combat.cpp:474
namespace f4m_140efc080 {
extern float DAT_143729030;
extern float DAT_143729090;

struct PlayerCoverData  // src: PDB 1.10.155
{
    enum PEEK_STATE
    {
        PEEK_UP = 0,
        PEEK_DOWN
    };

    NiPoint3 CoverLocation;  // 0x00
    NiPoint3 PeekLocation;   // 0x0C
    float fPeekTimer;        // 0x18
    float fUpdateTimer;      // 0x1C
    float fBlockedTimer;     // 0x20
    int ePeekState;          // 0x24
    bool bGunBlocked;        // 0x28
};

struct PlayerCharacter;

struct PlayerCharacterVtbl
{
    char pad[0x638];
    float (__fastcall *GetHeading)(PlayerCharacter*);
};

struct PlayerCharacter  // src: PC_PDB_2019 0x140efc080
{
    PlayerCharacterVtbl* vtbl;  // 0x000
    char pad1[0xc8];            // 0x008
    NiPoint3 Location;          // 0x0d0
    char pad2[0x5bc];           // 0x0dc
    PlayerCoverData CoverData;  // 0x698
};

extern "C" {
bool PlayerCharacter_CanUseCover(PlayerCharacter*);
void PlayerCharacter_UpdateGunBlocked(PlayerCharacter*, float);
void Actor_ChangeGunState(PlayerCharacter*, int);
void BSUtilities_RotateVector(NiPoint3*, float, unsigned int);
void Actor_Move(PlayerCharacter*, float, const NiPoint3*, bool);
}

// PlayerCharacter::UpdateCover  // src: PC_PDB_2019 0x140efc080
extern "C" void PlayerCharacter_UpdateCover(PlayerCharacter* player, float afDelta)
{
    if (PlayerCharacter_CanUseCover(player))
    {
        float updateTimer = afDelta + player->CoverData.fUpdateTimer;
        player->CoverData.fUpdateTimer = updateTimer;
        if (updateTimer >= DAT_143729030)
        {
            PlayerCharacter_UpdateGunBlocked(player, updateTimer);
            player->CoverData.fUpdateTimer = 0.0f;
        }

        float peekTimer = player->CoverData.fPeekTimer;
        if (peekTimer >= 0.0f)
        {
            if (peekTimer >= DAT_143729090)
            {
                player->CoverData.fPeekTimer = -FLT_MAX;
                return;
            }

            bool peekUp = player->CoverData.ePeekState == PlayerCoverData::PEEK_UP;
            float newTimer = peekTimer + afDelta;
            player->CoverData.fPeekTimer = newTimer;
            NiPoint3* source = &player->CoverData.PeekLocation;
            if (peekUp)
                source = &player->CoverData.CoverLocation;

            float ratio = newTimer / DAT_143729090;
            if (ratio >= 1.0f)
                ratio = 1.0f;
            __m128 scale = _mm_set1_ps(ratio);

            __declspec(align(16)) NiPoint3 vec;
            vec.x = source->x - player->Location.x;
            vec.y = source->y - player->Location.y;
            vec.z = source->z - player->Location.z;
            __m128 v = _mm_mul_ps(_mm_load_ps(&vec.x), scale);
            _mm_store_ss(&vec.x, v);
            _mm_store_ss(&vec.y, _mm_shuffle_ps(v, v, 0x55));
            _mm_store_ss(&vec.z, _mm_shuffle_ps(v, v, 0xAA));

            float heading = player->vtbl->GetHeading(player);
            BSUtilities_RotateVector(&vec, heading, 2);
            Actor_Move(player, afDelta, &vec, false);
        }
    }
    else
    {
        if (player->CoverData.bGunBlocked)
        {
            Actor_ChangeGunState(player, 0);
            player->CoverData.bGunBlocked = false;
        }
        else
        {
            player->CoverData.fPeekTimer = -FLT_MAX;
        }
    }
}
}   // namespace f4m_140efc080

// @f4 0x140efcc10
// PlayerCharacter::EnterIronSights   playercharacter_combat.cpp:634
namespace f4m_140efcc20 {
class RefCounted
{
public:
    virtual void* Destroy(uint32_t flags);

    long refCount;
};

class KeywordList
{
public:
    virtual void Slot00();
    virtual bool HasKeyword(void* keyword, RefCounted* instance);
};

struct ActorData
{
    uint8_t unk000[0x158];
    KeywordList keywords;
};

struct LookupResult
{
    ActorData* actor;
    RefCounted* instance;

    void Release()
    {
        RefCounted* current = instance;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            current->Destroy(1);
    }
};

struct ActorManager
{
    LookupResult Actor_GetCurrentWeapon(uint32_t handle);
};

struct SoundGroup
{
    uint8_t unk00[0x20];
    void* sound;
};

struct TaskQueue;

extern ActorManager* pPlayer_f;
extern uint32_t BGSEquipIndex_DEFAULT;
extern TaskQueue* DAT_1459da218;
extern void* DAT_1459dbd18;
extern SoundGroup PlayerCoverSoundWeaponAIn;
extern SoundGroup PlayerCoverSoundWeaponDefaultIn;

void PlayerControls_DoAction(TaskQueue* queue, uint32_t id, uint32_t priority);
void UIUtils_PlayMenuSound(void* sound, bool play);

struct MenuState
{
    uint8_t unk000[0x6b0];
    uint32_t unk6B0;
    uint8_t unk6B4[8];
    uint32_t mode;
    bool ready;

    bool PlayerCharacter_CanUseCover();
    bool PlayerCharacter_CanEnterIronSights();
    void PlayerCharacter_EnterIronSights();
};

void MenuState::PlayerCharacter_EnterIronSights()
{
    if (!PlayerCharacter_CanUseCover())
        return;
    if (mode == 0 && (!PlayerCharacter_CanEnterIronSights() || !ready))
        return;
    if (mode == 1)
        PlayerControls_DoAction(DAT_1459da218, 0x30, 2);
    else
        unk6B0 = 0;
    LookupResult result = pPlayer_f->Actor_GetCurrentWeapon(BGSEquipIndex_DEFAULT);
    if (result.actor)
    {
        SoundGroup* group = !result.actor->keywords.HasKeyword(DAT_1459dbd18, result.instance) ? &PlayerCoverSoundWeaponDefaultIn : &PlayerCoverSoundWeaponAIn;
        UIUtils_PlayMenuSound(group->sound, true);
    }
    result.Release();
}
}   // namespace f4m_140efcc20

// @f4 0x140efcd00
// PlayerCharacter::ExitIronSights   playercharacter_combat.cpp:650
namespace f4m_140efcd10 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};

enum ACTOR_STANCE { kCrouchedStance = 1 };
enum ACTOR_STANCE_MODIFIER { kUnmodifiedStance = 0 };

class ActorStance {
public:
    ActorStance(ACTOR_STANCE stance, ACTOR_STANCE_MODIFIER modifier, bool graphStance)
        : stance(static_cast<uint8_t>(stance)), modifier(static_cast<uint8_t>(modifier)), graphStance(graphStance)
    {}

private:
    uint8_t stance;
    uint8_t modifier;
    bool graphStance;
};

enum DEFAULT_OBJECT { kActionSneak = 0x30 };
class ActionInput {
public:
    enum ACTIONPRIORITY { kTry = 2 };
};

class PlayerControls {
public:
    bool DoAction(DEFAULT_OBJECT action, ActionInput::ACTIONPRIORITY priority);
};

extern "C" PlayerControls* DAT_1459da218;
extern "C" const float DAT_143729120;
extern "C" const float DAT_143729048;
extern "C" const float DAT_142c48d60;
extern "C" void GetLineOfFireData_f(float distance, NiPoint3& origin, NiPoint3& ray);
extern "C" float CalculatePickHitFraction_f(const NiPoint3& origin, const NiPoint3& ray, bool useWeapon);

class Actor {
public:
    float GetStanceEyeLevel(const ActorStance& stance) const;

protected:
    enum { kStanceMask = 0x3800, kSneaking = 0x800 };
    bool IsSneaking() const { return (movementState & kStanceMask) == kSneaking; }

    unsigned char beforePosition[0xd0];
    NiPoint3A position;
    unsigned char beforeMovementState[0x134 - 0xe0];
    unsigned int movementState;
};

class PlayerCharacter : public Actor {
public:
    void ExitIronSights();
    bool CanUseCover() const;
    void UpdateGunBlocked(float amount);

private:
    enum CoverState { kNoCover, kCoverCrouch };
    unsigned char beforePlayerFields[0x6a4 - 0x140];
    NiPoint3 coverPosition;
    float coverOffset;
    unsigned char beforeCoverState[8];
    CoverState coverState;
};

// src: PC_PDB_2019 0x140efcd10
void PlayerCharacter::ExitIronSights()
{
    if (!CanUseCover() || coverState == kNoCover)
        return;
    {
        const float coverX = coverPosition.x;
        const float coverY = coverPosition.y;
        const __m128 playerPosition = _mm_load_ps(&position.x);
        NiPoint3A cover(coverX, coverY, coverPosition.z);
        const __m128 delta = _mm_sub_ps(playerPosition, _mm_load_ps(&cover.x));
        const float radiusSquared = DAT_143729120 * DAT_143729120;
        const float deltaX = _mm_cvtss_f32(delta);
        const float deltaY = _mm_cvtss_f32(_mm_shuffle_ps(delta, delta, _MM_SHUFFLE(1, 1, 1, 1)));
        const float distanceSquared = deltaY * deltaY + deltaX * deltaX;
        if (!(distanceSquared >= radiusSquared)) {
            if (coverState != kCoverCrouch)
                coverOffset = 0.0f;
            else if (!IsSneaking())
                DAT_1459da218->DoAction(kActionSneak, ActionInput::kTry);
        } else if (coverState == kCoverCrouch && !IsSneaking()) {
            NiPoint3 rayOrigin;
            GetLineOfFireData_f(DAT_143729048, rayOrigin, cover);
            const ActorStance crouch(kCrouchedStance, kUnmodifiedStance, false);
            const float eyeHeight = GetStanceEyeLevel(crouch);
            const NiPoint3 crouchedOrigin = { rayOrigin.x, rayOrigin.y, eyeHeight + position.z };
            if (!(CalculatePickHitFraction_f(crouchedOrigin, cover, true) >= DAT_142c48d60))
                DAT_1459da218->DoAction(kActionSneak, ActionInput::kTry);
        }
    }
    coverState = kNoCover;
    return UpdateGunBlocked(0.0f);
}
}   // namespace f4m_140efcd10

// @f4 0x140efd180
// PlayerCharacter::GetNumberActorsInCombat   playercharacter_combat.cpp:193
namespace f4m_140efd190 {
struct Obj {
    char m_pad_0x0[0xc78];
    char* m_value;
};

int PlayerCharacter_GetNumberActorsInCombat(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x18) : 0; }
}   // namespace f4m_140efd190

// @f4 0x140efe5a0
// PlayerCharacter::GetAutoAimActor   playercharacter_combat.cpp:1071
namespace f4m_140efe5b0 {
class Actor;
class NiAVObject;
class TESObjectREFR;

// src: RTTI
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis(); // src: modding community

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    void DecRefCount()
    {
        const long refCountMask = 0x3ff; // src: reference count bits in the handle object
        if ((_InterlockedDecrement(&refCount) & refCountMask) == 0)
            DeleteThis();
    }

private:
    volatile long refCount; // src: modding community
};

// src: reasoned names for virtual methods preceding the scene object query
template <size_t Count, class Base>
class ReferenceVirtualSlots : public ReferenceVirtualSlots<Count - 1, Base> {
    virtual void UnmappedMethod(ReferenceVirtualSlots<Count, Base>*);
};

template <class Base>
class ReferenceVirtualSlots<0, Base> : public Base {};

class BaseFormVirtuals {
protected:
    virtual ~BaseFormVirtuals();
};

// src: RTTI
class TESForm : public ReferenceVirtualSlots<73, BaseFormVirtuals> {
    void* sourceFiles; // src: modding community
    uint32_t formFlags; // src: modding community
    uint32_t formID; // src: modding community
    uint16_t inGameFlags; // src: modding community
    uint8_t formType; // src: modding community
};

// src: RTTI
class TESObjectREFR : public ReferenceVirtualSlots<66, TESForm>, public BSHandleRefObject {
public:
    virtual NiAVObject* Get3D() const; // src: modding community

private:
    std::aligned_storage<0xe0, 8>::type referenceData; // src: reference state following the handle base
};

// src: RTTI
class Actor : public TESObjectREFR {
    std::aligned_storage<0x380, 8>::type actorData; // src: Actor extent in PlayerCharacter base layout
};

// src: PC_PDB_2019 0x140efe5b0
template <class T>
class NiPointer {
    friend class PlayerCharacter;

public:
    NiPointer() : m_pObject(nullptr) {}

    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = m_pObject;
        if (previous != other.m_pObject) {
            if (other.m_pObject)
                other.m_pObject->IncRefCount();
            m_pObject = other.m_pObject;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(T* object)
    {
        T* previous = m_pObject;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PC_PDB_2019 0x140023870
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
    Handle handle;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

// src: PC_PDB_2019 0x140efe5b0
class PlayerAutoAimActorEvent {
public:
    BSPointerHandle<Actor> actor; // src: actor handle stored in the event payload
};

template <class Event>
class BSTValueEventSource {
public:
    virtual ~BSTValueEventSource();

    Event value; // src: current event payload

private:
    BSSpinLock valueLock; // src: modding community
};

// src: PC_PDB_2019 0x140efe5b0
class AlchemyItem;
class BGSActorCellEvent;
class BGSActorDeathEvent;
class BGSNote;
class BSPathingSolution;
class DialoguePackage;
class MenuModeChangeEvent;
class MenuOpenCloseEvent;
class OtherEventEnabledEvent;
class PickRefUpdateEvent;
class PositionPlayerEvent;
class TESClass;
class TESFaction;
class TESForm;
class TESHitEvent;
class TESObjectCELL;
class TESQuestStageItem;
class TESWorldSpace;
class TeleportPath;
class UserEventEnabledEvent;
namespace PerkValueEvents {
struct PerkEntryUpdatedEvent;
}

// src: RTTI
template <class Event>
class BSTEventSink {
protected:
    virtual ~BSTEventSink();
};

// src: RTTI
template <class Event>
class BSTEventSource {
    std::aligned_storage<88, 8>::type eventSourceData;
};

// src: RTTI
class IMovementPlayerControlsFilter {
protected:
    virtual ~IMovementPlayerControlsFilter();
};

// src: PC_PDB_2019 0x140efe5b0
struct __declspec(align(16)) NiPoint3A {
    float x;
    float y;
    float z;
};
struct HeapArrayLayout : BSTArrayHeapAllocator, BSTArrayBase {};
typedef std::aligned_storage<48, 8>::type HashMapLayout;
typedef std::aligned_storage<24, 8>::type PlayerCommandEventSourceLayout;
typedef std::aligned_storage<96, 8>::type PlayerTargetLocationLayout;
typedef std::aligned_storage<8, 4>::type BSSoundHandle;

// src: PC_PDB_2019 0x140efe5b0
class PlayerCharacter
    : public Actor
    , public BSTEventSink<MenuOpenCloseEvent>
    , public BSTEventSink<MenuModeChangeEvent>
    , public BSTEventSink<UserEventEnabledEvent>
    , public BSTEventSink<OtherEventEnabledEvent>
    , public BSTEventSink<TESHitEvent>
    , public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>
    , public IMovementPlayerControlsFilter
    , public BSTEventSource<BGSActorCellEvent>
    , public BSTEventSource<BGSActorDeathEvent>
    , public BSTEventSource<PositionPlayerEvent>
    , public BSTEventSource<PickRefUpdateEvent>
{
public:
    void GetAutoAimActor(NiPointer<Actor>& arAutoAimActor) const;

private:
    BSSpinLock ActorToDisplayOnHUDLock;
    BSSpinLock QuestTargetLock;
    HashMapLayout CrimeGoldMap;
    HashMapLayout StolenItemValueMap;
    std::aligned_storage<44, 4>::type CoverData;
    BSPointerHandle<TESObjectREFR> hCommandWaitMarker;
    HashMapLayout FactionOwnerFriendsMap;
    NiPoint3A LastKnownGoodPosition;
    NiPoint3A LastKnownGoodNavmeshPosition;
    NiPoint3 BulletAutoAim;
    NiPoint3 CachedVelocity;
    HeapArrayLayout CurrentMapMarkers;
    HeapArrayLayout VelocityArray;
    HeapArrayLayout RunesCast;
    HeapArrayLayout pAnimationImageSpaceModifierA;
    HeapArrayLayout pAnimationImageSpaceInstanceA;
    HeapArrayLayout PlayerLights;
    BSSimpleList<TESQuestStageItem *> listQuestLog;
    HeapArrayLayout listObjectives;
    HashMapLayout QuestTargets;
    HashMapLayout CurrentSayOnceInfosMap;
    HashMapLayout CurrentSpeechRepeatMap;
    BSSimpleList<BSPointerHandle<TESObjectREFR>> DroppedRefList;
    std::aligned_storage<32, 8>::type RandomDoorSpaceMap;
    TESWorldSpace* pCachedWorldspace;
    NiPoint3 ExteriorPosition;
    std::aligned_storage<32, 8>::type PipboyAnimSubGraph;
    PlayerTargetLocationLayout kQueuedTargetLoc;
    PlayerTargetLocationLayout QueuedFlightLoc;
    NiPoint3A FlightGridCenter;
    BSPathingSolution* pFlightMountPathingSolution;
    const TESObjectCELL* pFlightMountPreloadCell;
    BSSoundHandle MagicFailureSound;
    HeapArrayLayout RumorTopicInfoList;
    unsigned int TestChallangeInfoID;
    DialoguePackage* pClosestConversation;
    DialoguePackage* pAIConversationRunning;
    int iNumberofStealWarnings;
    float fStealWarningTimer;
    int iNumberofPickpocketWarnings;
    float fPickPocketWarningTimer;
    uint32_t WarnToLeaveTimeStamp;
    uint32_t UsingTeleportDoorTimeStamp;
    std::aligned_storage<8, 8>::type spIronsightsDOFInstance;
    TESFaction* pCurrentPrisonFaction;
    unsigned int iJailSentence;
    std::aligned_storage<8, 8>::type spAutoAimDebugSphere;
    BGSNote* pCurrHolotape;
    BSSoundHandle soundHand;
    int iVampireFeedDetection;
    unsigned int uiMapMarkerIterator;
    BSPointerHandle<TESObjectREFR> hForceActivateRef;
    BSPointerHandle<TESObjectREFR> hLoopingActivateRef;
    unsigned int uiDialogueCameraLastSceneID;
    std::aligned_storage<180, 4>::type PlayerActionObjectsA;
    unsigned int eMostRecentAction;
    BSPointerHandle<Actor> hActorDoingPlayerCommand;
    PlayerCommandEventSourceLayout PlayerCurrentCommandType;
    HeapArrayLayout GrabSpringA;
    NiPoint3 GrabUserRotation;
    BSPointerHandle<TESObjectREFR> hGrabbedObject;
    float fGrabObjectWeight;
    float fGrabDistance;
    unsigned int uiSecondsToSleepPerUpdate;
    unsigned int uiSleepSeconds;
    std::aligned_storage<8, 8>::type sp1stPersonBipedAnim;
    std::aligned_storage<8, 8>::type sp1stPerson3D;
    NiAVObject* p1stPersonTorso;
    NiAVObject* p1stPersonEye;
    float fEyeHeight;
    float fGreetTimer;
    float fEncumberedTimer;
    float fPowerAttackTimer;
    float fAutoReloadTimer;
    float fPivotToFaceCamera;
    int ihourstosleep;
    int iAmountStolenSold;
    unsigned int uiValueStolen;
    BSPointerHandle<Actor> hLastRiddenMount;
    BSPointerHandle<Actor> hLightTarget;
    float fSortActorDistanceTimer;
    float fSitHeadingDelta;
    BSPointerHandle<TESObjectREFR> hPlayerMapMarker;
    TeleportPath* pPlayerMarkerPath;
    unsigned int uiSkillTrainingsThisLevel;
    TESClass* pDefaultClass;
    unsigned int pCrimeCounts[7];
    AlchemyItem* pPendingPoison;
    unsigned __int64 iLastPlayingTimeUpdate;
    unsigned __int64 iTotalPlayingTime;
    unsigned int iCharacterSeed;
    TESForm* pLastKnownGoodLocation;
    std::aligned_storage<8, 8>::type sp1stPersonLight;
    std::aligned_storage<8, 8>::type sp3rdPersonLight;
    std::aligned_storage<8, 8>::type spPipboyLight;
    std::aligned_storage<8, 8>::type spNiPipboyLight;
    float fDropAngleMod;
    float fLastDropAngleMod;
    BSTValueEventSource<PlayerAutoAimActorEvent> hAutoAimActor;
};

// src: PC_PDB_2019 0x140efe5b0
void PlayerCharacter::GetAutoAimActor(NiPointer<Actor>& arAutoAimActor) const
{
    static_assert(sizeof(Actor) == 1168, "Actor layout");
    static_assert(offsetof(PlayerCharacter, hAutoAimActor) == 3152, "Player auto-aim event layout");

    NiPointer<Actor> spautoAim;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
        hAutoAimActor.value.actor, spautoAim);
    Actor* autoAimActor = spautoAim;
    if (autoAimActor && autoAimActor->Get3D()) {
        Actor* previous = arAutoAimActor.m_pObject;
        if (previous != autoAimActor) {
            autoAimActor->IncRefCount();
            autoAimActor = spautoAim.m_pObject;
            arAutoAimActor.m_pObject = autoAimActor;
            if (previous) {
                previous->DecRefCount();
                autoAimActor = spautoAim.m_pObject;
            }
        }
    } else {
        Actor* previous = arAutoAimActor.m_pObject;
        if (previous) {
            arAutoAimActor.m_pObject = nullptr;
            previous->DecRefCount();
            autoAimActor = spautoAim.m_pObject;
        }
    }
    if (autoAimActor)
        autoAimActor->DecRefCount();
}
}   // namespace f4m_140efe5b0

// @f4 0x140eff6b0
// PlayerCharacter::GetAutoAimDistance   playercharacter_combat.cpp:1435
namespace f4m_140eff6c0 {
extern __m128 DirectX_g_XMInfinity;

struct Object
{
    uint8_t unknown000[0xd0];
    float positionX;
    float positionY;
    float positionZ;
    uint8_t unknown0dc[0x644];
    float targetX;
    float targetY;
    float targetZ;
};

float PlayerCharacter_GetAutoAimDistance(Object* object)
{
    __m128 values;
    float dx = object->targetX - object->positionX;
    float dy = object->targetY - object->positionY;
    values.m128_f32[0] = dx;
    float dz = object->targetZ - object->positionZ;
    values.m128_f32[1] = dy;
    values.m128_f32[2] = dz;

    __m128 squared = _mm_mul_ps(values, values);
    __m128 paired = _mm_shuffle_ps(squared, squared, 0x66);
    squared = _mm_add_ss(squared, paired);
    paired = _mm_shuffle_ps(paired, paired, 0x55);
    squared = _mm_add_ss(squared, paired);

    __m128 mask = DirectX_g_XMInfinity;
    squared = _mm_shuffle_ps(squared, squared, 0);
    squared = _mm_sqrt_ps(squared);
    mask = _mm_cmpneq_ps(mask, squared);
    mask = _mm_and_ps(mask, squared);
    return _mm_cvtss_f32(mask);
}
}   // namespace f4m_140eff6c0

// @f4 0x140eff8b0
// PlayerCharacter::StopIronSightsImageSpace   playercharacter_combat.cpp:1121
namespace f4m_140eff8c0 {
extern "C" void ImageSpaceModifierInstance_Stop(void* self);

struct RefCounted_140eff8c0 {
    void* vtable;
    volatile long refCount;
};

struct Obj_140eff8c0 {
    uint8_t unk00[0xA20];
    RefCounted_140eff8c0* ptr;
};

extern "C" void PlayerCharacter_StopIronSightsImageSpace(Obj_140eff8c0* self)
{
    RefCounted_140eff8c0* p = self->ptr;
    if (p != nullptr) {
        ImageSpaceModifierInstance_Stop(p);
        p = self->ptr;
        if (p != nullptr) {
            self->ptr = nullptr;
            if (_InterlockedDecrement(&p->refCount) == 0) {
                void** vt = *reinterpret_cast<void***>(p);
                reinterpret_cast<void(*)(RefCounted_140eff8c0*)>(vt[1])(p);
            }
        }
    }
}
}   // namespace f4m_140eff8c0

// @f4 0x140eff900
// PlayerCharacter::AttachArrow   playercharacter_combat.cpp:1903
namespace f4m_140eff910 {
class PC_140eff910 {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void* GetSlot(uint8_t which);
};

struct Opt_140eff910 { int v; };

void Actor_AttachArrow(PC_140eff910* self, void* p, Opt_140eff910 o);

void PlayerCharacter_AttachArrow(PC_140eff910* self, void* unused, Opt_140eff910 value)
{
    Actor_AttachArrow(self, self->GetSlot(0), value);
    Actor_AttachArrow(self, self->GetSlot(1), value);
}
}   // namespace f4m_140eff910

// @f4 0x140eff960
// PlayerCharacter::DetachArrow   playercharacter_combat.cpp:1911
namespace f4m_140eff970 {
struct BipedAnim;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R>
struct BSTSmartPointer
{
    T* ptr;
};

struct BGSEquipIndex
{
    uint32_t index;
};

struct PlayerCharacterVTable;

struct PlayerCharacter
{
    PlayerCharacterVTable* vtable;
    virtual void DetachArrow(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> const& __formal, BGSEquipIndex aEquipIndex);
};

struct PlayerCharacterVTable
{
    uint8_t pad00[0x508];
    void* (*unk508)(PlayerCharacter* self, bool flag);
};

void Actor_DetachArrow(PlayerCharacter* self, void* anim, BGSEquipIndex aEquipIndex);

// src: PC_PDB_2019 0x140eff970
void PlayerCharacter::DetachArrow(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> const& __formal, BGSEquipIndex aEquipIndex)
{
    PlayerCharacterVTable* vtable = *(PlayerCharacterVTable**)this;
    void* anim = vtable->unk508(this, false);
    Actor_DetachArrow(this, anim, aEquipIndex);
    vtable = *(PlayerCharacterVTable**)this;
    anim = vtable->unk508(this, true);
    Actor_DetachArrow(this, anim, aEquipIndex);
}
}   // namespace f4m_140eff970

// @f4 0x140eff9c0
// PlayerCharacter::ClearLastOneHandItems   playercharacter_combat.cpp:1918
namespace f4m_140eff9d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0xc98];
    unsigned char mc98; // +0xc98
};

struct Object2
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object4
{
    Object6* m0; // +0x0
    uint8_t pad8[0x10];
    Object5* m18; // +0x18
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object6
{
    virtual void vf0(int);
    int m8; // +0x8
};


void BSTArrayHeapAllocator_Deallocate(Object2*);

void PlayerCharacter_ClearLastOneHandItems(Object* apArg1)
{
    Object2* sub = (Object2*)&apArg1->mc98;
    Object4* value12 = (Object4*)sub->m0;
    if (sub->m0 != 0)
    {
        Object4* value10 = (Object4*)sub->m0;
        if (sub->m10 != 0)
        {
            void* value2 = &sub->m0->m8;
            int value3 = sub->m10;
            Object4* cur = (Object4*)value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                if (cur->m18 != 0)
                {
                    Object5* value6 = cur->m18;
                    long count0 = _InterlockedDecrement((long*)&cur->m18->m8);
                    if (count0 == 0)
                    {
                        value6->vf1();
                    }
                }
                if (cur->m0 != 0)
                {
                    Object6* value8 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m8) == 0)
                    {
                        value8->vf0(1);
                    }
                }
                cur = (Object4*)((uint8_t*)cur + 0x28);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value10 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value12 = value10;
    }
}
}   // namespace f4m_140eff9d0

// @f4 0x140effa50
// PlayerCharacter::AddLastOneHandItem   playercharacter_combat.cpp:1925
namespace f4m_140effa60 {
extern "C" {
    extern void BSTArray_Add(void* rcx);
}

struct FUN_140effa60_Target
{
    uint8_t unk00[0x30];
    uint32_t type;
};

extern "C" void PlayerCharacter_AddLastOneHandItem(void* rcx, void* rdx)
{
    FUN_140effa60_Target* rax = *(FUN_140effa60_Target**)((uint8_t*)rdx + 0x10);
    if (rax->type < 2)
    {
        void* next_rcx = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(rcx) + 0xC98);
        BSTArray_Add(next_rcx);
    }
}
}   // namespace f4m_140effa60

// @f4 0x140effa70
// PlayerCharacter::GetLastOneHandItem   playercharacter_combat.cpp:1934
namespace f4m_140effa80 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAtC98Stride28(const uint64_t* const* fields, uint32_t index) {
    return fields[403] + static_cast<size_t>(index) * 5;
}
}   // namespace f4m_140effa80

// @f4 0x140effa90
// <lambda_b8c8fbadfc917a8f6659c02768aec9d8>::<lambda_b8c8fbadfc917a8f6659c02768aec9d8>   aiprocess.h:1380
namespace f4m_140effaa0 {
void* lambda_b8c8fbad_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_140effaa0

// @f4 0x140effaa0
// <lambda_b8c8fbadfc917a8f6659c02768aec9d8>::operator()   aiprocess.h:1380
namespace f4m_140effab0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_b8c8fbad_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140effab0

// @f4 0x140effad0
// <lambda_f9dcde784e947f36b96320384e8daeb0>::operator()   aiprocess.h:1395
namespace f4m_140effae0 {
struct Target;
void BSTArray_Add_3(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_f9dcde78_op_call(Target** slot)
{
    BSTArray_Add_3(*slot);
    return 1;
}
}   // namespace f4m_140effae0

// @f4 0x140effc90
// <lambda_33a1f69aea8228acdb78735cfe519a24>::operator()   playercharacter_combat.cpp:387
namespace f4m_140effca0 {
struct Object {
    uint32_t id;
};

struct Object2 {
    void* handle;
    struct Inner* inner;
    void* owner;
};

struct Inner {
    float value;
};

class Arr : public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct Functor {
    Functor(void* v, void* a) : vt(v), allocator(a) {}
    void* vt;
    void* allocator;
};

extern unsigned char DAT_142c4a948[];
extern unsigned char ShouldDisplayHUDMarker_f(void* a, void* b, float c);

unsigned int lambda_33a1f69a_op_call(Object2* a, Object* b)
{
    uint32_t tmp = b->id;
    if (ShouldDisplayHUDMarker_f(&tmp, a->handle, a->inner->value)) {
        Arr* arr = (Arr*)((uint8_t*)a->owner + 0xc80);
        uint32_t index = arr->AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&Functor((void*)DAT_142c4a948, arr), arr->capacity, 4);
        if (index != (uint32_t)-1) {
            uint32_t* slot = (uint32_t*)arr->data + index;
            if (slot) {
                *slot = b->id;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140effca0

// @f4 0x140effd20
// `anonymous namespace'::GetLineOfFireData   playercharacter_combat.cpp:417
namespace f4m_140effd30 {
struct VATSData {
    char unknown00[0x40];
    int32_t eMode;
};

struct VATS {
    VATSData* pData;
};

struct PlayerCharacter;
typedef float (*GetEyeLevelFn)(PlayerCharacter*);

struct PlayerCharacter {
    void** vtable;
    char unknown08[0xd0 - 8];
    NiPoint3 location;  // +0xd0

    float GetEyeLevel() { return ((GetEyeLevelFn)vtable[0x6e8 / 8])(this); }
};

struct NiCamera;

struct WorldRoot {
    char unknown00[0x140];
    NiCamera* spCamera;
};

extern "C" VATS DAT_1458e2a30;
extern "C" WorldRoot* Main_spWorldRoot;
extern "C" PlayerCharacter* pPlayer_f;

extern "C" void Actor_GetAimVector(PlayerCharacter* pActor, NiPoint3& arAimVector);
extern "C" void NiCamera_ViewPointToRay(NiCamera* pCamera, float fX, float fY, NiPoint3& arOrigin, NiPoint3& arDirection);

// GetLineOfFireData
void GetLineOfFireData_f(float afDistance, NiPoint3& arLocation, NiPoint3& arVector)
{
    if (DAT_1458e2a30.pData->eMode != 0) {
        Actor_GetAimVector(pPlayer_f, arVector);
        arLocation = pPlayer_f->location;
        arLocation.z = pPlayer_f->GetEyeLevel() + arLocation.z;
    } else {
        NiCamera_ViewPointToRay(Main_spWorldRoot->spCamera, 0.0f, 0.0f, arLocation, arVector);
        PlayerCharacter* pPlayer = pPlayer_f;
        arLocation.z = pPlayer->GetEyeLevel() + pPlayer->location.z;
    }
    arVector.x = afDistance * arVector.x;
    arVector.y = afDistance * arVector.y;
    arVector.z = afDistance * arVector.z;
}
}   // namespace f4m_140effd30

// @f4 0x140effe10
// `anonymous namespace'::CalculatePickHitFraction   playercharacter_combat.cpp:440
namespace f4m_140effe20 {
class BGSProjectile;
class TESAmmo;
class TESFile;
class Actor;
class BGSEquipIndex;
template <class T> class BGSObjectInstanceT;

// src: PC_PDB_2019 0x140effe20
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3 operator+(const NiPoint3& rhs) const
    {
        NiPoint3 sum = {x + rhs.x, y + rhs.y, z + rhs.z};
        return sum;
    }
};

// src: reasoned from form layout and the actor form ID
enum ENUM_FORM_ID : uint8_t {
    kActorReference = 0x41
};

class TESForm {
public:
    void** virtualFunctions;
    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    ENUM_FORM_ID formType;
};

// src: PC_PDB_2019 0x14040f520
class TESObjectREFR : public TESForm {
};

// src: reasoned from intrusive reference release
class TBO_InstanceData {
public:
    __declspec(nothrow) virtual ~TBO_InstanceData() throw();

    volatile long refCount;
};

// src: PC_PDB_2019 0x14034c870
class TESObjectWEAP : public TESForm {
public:
    struct InstanceData : public TBO_InstanceData {
        std::aligned_storage<0x58, 8>::type weaponAttributes;
        TESAmmo* ammo;
    };

    std::aligned_storage<0x178, 8>::type weaponFormComponents;
    InstanceData weaponData;

    __declspec(nothrow) BGSProjectile* GetProjectile(const TESAmmo* ammo, const InstanceData* instanceData) const throw();

    __declspec(nothrow) BGSProjectile* GetProjectile(const InstanceData* instanceData) const
    {
        return GetProjectile(instanceData ? instanceData->ammo : weaponData.ammo, instanceData);
    }
};

// src: PC_PDB_2019 0x1402f7b50
class BGSObjectInstance {
public:
    __declspec(nothrow) BGSObjectInstance(TESForm* form, TBO_InstanceData* instanceData) throw();
    __declspec(nothrow) BGSObjectInstance(const BGSObjectInstance& other) throw();

    __declspec(nothrow) ~BGSObjectInstance() throw()
    {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0) {
            delete data;
        }
    }

    TESForm* object;
    TBO_InstanceData* instanceData;

protected:
    BGSObjectInstance() {}
};

// src: PC_PDB_2019 0x140dffd00
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    __declspec(nothrow) BGSObjectInstanceT(T* form, TBO_InstanceData* instanceData)
        throw() : BGSObjectInstance(form, instanceData)
    {
    }

    BGSObjectInstanceT(const Actor* actor, BGSEquipIndex equipIndex);

    T* GetObject() const { return static_cast<T*>(object); }
};

// src: PC_PDB_2019 0x140dffd00
class BGSEquipIndex {
public:
    unsigned int index;
};

class Actor : public TESObjectREFR {
public:
    __declspec(nothrow) bool GetHostileToActor(Actor* actor) throw();

    // src: PC_PDB_2019 0x14040f520
    __declspec(nothrow) bool IsDead(bool checkDying) const throw()
    {
        typedef bool (*IsDeadFunction)(const Actor*, bool);
        const unsigned int isDeadSlot = 192;
        return reinterpret_cast<IsDeadFunction>(virtualFunctions[isDeadSlot])(this, checkDying);
    }
};

// src: PC_PDB_2019 0x1410b0dc0 and 0x1410b16a0
class CombatUtilities {
public:
    static __declspec(nothrow) bool CalculateProjectileLOS(Actor* actor, BGSProjectile* projectile, float maxDistance,
                                       const NiPoint3& start, const NiPoint3& end, NiPoint3* hitLocation,
                                       TESObjectREFR** hitRef, float* hitFraction) throw();
    static __declspec(nothrow) bool CalculateMovementLOS(Actor& actor, const NiPoint3& start, const NiPoint3& end,
                                     NiPoint3* hitLocation, TESObjectREFR** hitRef, float* hitFraction) throw();
};

// src: PC_PDB_2019 0x140dffd00
__declspec(nothrow) void Actor_GetCurrentWeapon(const Actor* actor, BGSObjectInstanceT<TESObjectWEAP>* weapon,
                                    BGSEquipIndex equipIndex);

template <>
__declspec(nothrow) inline BGSObjectInstanceT<TESObjectWEAP>::BGSObjectInstanceT(
    const Actor* actor, BGSEquipIndex equipIndex)
{
    Actor_GetCurrentWeapon(actor, this, equipIndex);
}

extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern Actor* pPlayer_f;

namespace {

// src: PC_PDB_2019 0x140effe20
float CalculatePickHitFraction(const NiPoint3& arLocation, const NiPoint3& arVector, bool abProjectileLOS) throw()
{
    typedef BGSObjectInstanceT<TESObjectWEAP> WeaponInstance;
    WeaponInstance weapon =
        abProjectileLOS ? WeaponInstance(pPlayer_f, BGSEquipIndex_DEFAULT)
                        : WeaponInstance(nullptr, nullptr);
    BGSProjectile* projectile =
        weapon.GetObject() ? weapon.GetObject()->GetProjectile(
                                 static_cast<const TESObjectWEAP::InstanceData*>(weapon.instanceData))
                           : nullptr;

    TESObjectREFR* phitRef = nullptr;
    float result = 1.0f;
    float fhitFraction = result;
    bool clearLOS;
    if (abProjectileLOS) {
        clearLOS = CombatUtilities::CalculateProjectileLOS(pPlayer_f, projectile, FLT_MAX,
                                                           arLocation, arLocation + arVector,
                                                           nullptr, &phitRef, &fhitFraction);
    } else {
        clearLOS = CombatUtilities::CalculateMovementLOS(*pPlayer_f, arLocation,
                                                         arLocation + arVector, nullptr, &phitRef,
                                                         &fhitFraction);
    }

    Actor* hitActor = nullptr;
    if (phitRef && phitRef->formType == kActorReference) {
        hitActor = static_cast<Actor*>(phitRef);
    }
    if (clearLOS || !hitActor || (!hitActor->IsDead(false) && !hitActor->GetHostileToActor(pPlayer_f))) {
        result = fhitFraction;
    }
    return result;
}

}
}   // namespace f4m_140effe20

// @f4 0x140f00050
// `anonymous namespace'::CheckLineOfFire   playercharacter_combat.cpp:458
namespace f4m_140f00060 {
extern "C" {
    float CalculatePickHitFraction_f(void* param_rcx, void* param_rdx, uint8_t param_r8);
    extern float DAT_142c48d60;
}

extern "C" bool CheckLineOfFire_f(void* param_rcx, void* param_rdx)
{
    float result = CalculatePickHitFraction_f(param_rcx, param_rdx, 1);
    return (result >= DAT_142c48d60) != 0;
}
}   // namespace f4m_140f00060

// @f4 0x140f00080
// `anonymous namespace'::PlayCoverSound   playercharacter_combat.cpp:518
namespace f4m_140f00090 {
extern "C" void Actor_GetCurrentWeapon(void* a, void** out, uint32_t c);
extern "C" void UIUtils_PlayMenuSound(void* a, uint8_t b);
extern "C" uint32_t BGSEquipIndex_DEFAULT;
extern "C" void* pPlayer_f;
extern "C" void* DAT_1459dbd18;
extern "C" uint8_t PlayerCoverSoundWeaponAIn;
extern "C" uint8_t PlayerCoverSoundWeaponAOut;
extern "C" uint8_t PlayerCoverSoundWeaponDefaultIn;
extern "C" uint8_t PlayerCoverSoundWeaponDefaultOut;

struct RefCounted_140f00090 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void PlayCoverSound_f(uint8_t flag)
{
    void* out[2];
    Actor_GetCurrentWeapon(pPlayer_f, out, BGSEquipIndex_DEFAULT);
    void* ptr = out[0];
    if (ptr != nullptr) {
        void* r8 = out[1];
        void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(ptr) + 0x158);
        bool r = reinterpret_cast<bool(*)(void*, void*, void*)>(vtbl[1])(reinterpret_cast<uint8_t*>(ptr) + 0x158, DAT_1459dbd18, r8);
        uint8_t* rax;
        uint8_t* rcx;
        if (r) {
            rax = &PlayerCoverSoundWeaponAIn;
            rcx = &PlayerCoverSoundWeaponAOut;
        } else {
            rax = &PlayerCoverSoundWeaponDefaultIn;
            rcx = &PlayerCoverSoundWeaponDefaultOut;
        }
        if (flag != 0) {
            rcx = rax;
        }
        void* target = *reinterpret_cast<void**>(rcx + 0x20);
        UIUtils_PlayMenuSound(target, 1);
    }
    RefCounted_140f00090* rc = static_cast<RefCounted_140f00090*>(out[1]);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
}
}   // namespace f4m_140f00090

// @f4 0x140f00130
// <lambda_14007028b8b72c52b492f70bfc6ba2a7>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f00140 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_14007028_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140f00140

// @f4 0x140f001b0
// <lambda_81eb0dc51214c71d0fa544a22e6d9000>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f001c0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_81eb0dc5_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f001c0

// @f4 0x140f00240
// <lambda_1eb3a4eab4c768b33e0eca9976315c6d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f00250 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_1eb3a4ea_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f00250

// @f4 0x140f00260
// <lambda_1eb3a4eab4c768b33e0eca9976315c6d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f00270 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_1eb3a4ea(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f00270

// @f4 0x140f002b0
// <lambda_cefb49e7bbd428b8f1078cec11c32bc5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f002c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cefb49e7_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f002c0

// @f4 0x140f00300
// <lambda_cefb49e7bbd428b8f1078cec11c32bc5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f00310 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_cefb49e7(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f00310

// @f4 0x140f003e0
// <lambda_356736eee4a92add348a7e9fba46537b>::operator()   aiprocess.h:1441
namespace f4m_140f003f0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_356736ee_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f003f0

// @f4 0x140f00420
// <lambda_8db5473bb88e29c21fce00ff65227bd0>::operator()   aiprocess.h:1453
namespace f4m_140f00430 {
void BSTArray_Add_3(void* apArg1);

int lambda_8db5473b_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_3(apArg1);
    return 1;
}
}   // namespace f4m_140f00430

// @f4 0x140f004b0
// <lambda_a7ff9e04cc2494663288a808823d3cb3>::operator()   aiprocess.h:1441
namespace f4m_140f004c0 {
struct Form_140f004c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f004c0
{
    void* unk00;
};

void BSTArray_Add_3(void* collector, Form_140f004c0** form);

struct Functor_140f004c0
{
    const uint8_t* formType;
    Collector_140f004c0** collector;

    uint32_t operator()(Form_140f004c0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_3((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_a7ff9e04_op_call(Functor_140f004c0* self, Form_140f004c0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f004c0

// @f4 0x140f00550
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<<lambda_33a1f69aea8228acdb78735cfe519a24> >   bstarray.h:700
namespace f4m_140f00560 {
// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140f00560Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Actor;

// An untyped handle.  src: PC_PDB_2019 BSUntypedPointerHandle<21,5>
class Unknown140f00560UntypedHandle {
public:
    Unknown140f00560UntypedHandle(const Unknown140f00560UntypedHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

// A handle to an actor.  src: PC_PDB_2019 BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >
class Unknown140f00560Handle : public Unknown140f00560UntypedHandle {
};

// ShouldDisplayHUDMarker (anonymous namespace).  src: PC_PDB_2019 0x140effb60
bool ShouldDisplayHUDMarker_f(Unknown140f00560Handle ahActor, const NiPoint3& arPlayerPos, float aCompassDistSquare);

// A position in the array.
class Unknown140f00560Iterator {
public:
    explicit Unknown140f00560Iterator(Unknown140f00560Handle* item) : item(item) {}
    Unknown140f00560Handle*& Get() { return item; }
    Unknown140f00560Handle& operator*() const { return *item; }
    Unknown140f00560Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140f00560Iterator& other) const { return item != other.item; }

    Unknown140f00560Handle* item;
};

// A BSTArray<BSPointerHandle<Actor> > on the heap allocator.  src: PC_PDB_2019 0x140f00560
class Unknown140f00560Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140f00560Iterator begin()
    {
        Unknown140f00560Handle* first = nullptr;
        if (size) {
            first = static_cast<Unknown140f00560Handle*>(data);
        }
        return Unknown140f00560Iterator(first);
    }
    Unknown140f00560Iterator end()
    {
        Unknown140f00560Handle* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140f00560Handle*>(data) + size;
        }
        return Unknown140f00560Iterator(last);
    }

    void Add(const Unknown140f00560Handle& item)
    {
        Unknown140f00560Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown140f00560Handle));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown140f00560Handle*>(data) + index) Unknown140f00560Handle(item);
        }
    }

    struct Lambda;
    // Visits every handle with the HUD marker lambda.  src: PC_PDB_2019 0x140f00560
    BSContainer::ForEachResult BSTArray_ForEach(const Lambda& functor);
};

// The player.  src: PC_PDB_2019 PlayerCharacter (ActorsToDisplayOnTheHUDArray at 0xc80)
class PlayerCharacter {
public:
    void* vtable;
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
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    void* unkb8;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    void* unke0;
    void* unke8;
    void* unkf0;
    void* unkf8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* unk1d8;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2a0;
    void* unk2a8;
    void* unk2b0;
    void* unk2b8;
    void* unk2c0;
    void* unk2c8;
    void* unk2d0;
    void* unk2d8;
    void* unk2e0;
    void* unk2e8;
    void* unk2f0;
    void* unk2f8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3a0;
    void* unk3a8;
    void* unk3b0;
    void* unk3b8;
    void* unk3c0;
    void* unk3c8;
    void* unk3d0;
    void* unk3d8;
    void* unk3e0;
    void* unk3e8;
    void* unk3f0;
    void* unk3f8;
    void* unk400;
    void* unk408;
    void* unk410;
    void* unk418;
    void* unk420;
    void* unk428;
    void* unk430;
    void* unk438;
    void* unk440;
    void* unk448;
    void* unk450;
    void* unk458;
    void* unk460;
    void* unk468;
    void* unk470;
    void* unk478;
    void* unk480;
    void* unk488;
    void* unk490;
    void* unk498;
    void* unk4a0;
    void* unk4a8;
    void* unk4b0;
    void* unk4b8;
    void* unk4c0;
    void* unk4c8;
    void* unk4d0;
    void* unk4d8;
    void* unk4e0;
    void* unk4e8;
    void* unk4f0;
    void* unk4f8;
    void* unk500;
    void* unk508;
    void* unk510;
    void* unk518;
    void* unk520;
    void* unk528;
    void* unk530;
    void* unk538;
    void* unk540;
    void* unk548;
    void* unk550;
    void* unk558;
    void* unk560;
    void* unk568;
    void* unk570;
    void* unk578;
    void* unk580;
    void* unk588;
    void* unk590;
    void* unk598;
    void* unk5a0;
    void* unk5a8;
    void* unk5b0;
    void* unk5b8;
    void* unk5c0;
    void* unk5c8;
    void* unk5d0;
    void* unk5d8;
    void* unk5e0;
    void* unk5e8;
    void* unk5f0;
    void* unk5f8;
    void* unk600;
    void* unk608;
    void* unk610;
    void* unk618;
    void* unk620;
    void* unk628;
    void* unk630;
    void* unk638;
    void* unk640;
    void* unk648;
    void* unk650;
    void* unk658;
    void* unk660;
    void* unk668;
    void* unk670;
    void* unk678;
    void* unk680;
    void* unk688;
    void* unk690;
    void* unk698;
    void* unk6a0;
    void* unk6a8;
    void* unk6b0;
    void* unk6b8;
    void* unk6c0;
    void* unk6c8;
    void* unk6d0;
    void* unk6d8;
    void* unk6e0;
    void* unk6e8;
    void* unk6f0;
    void* unk6f8;
    void* unk700;
    void* unk708;
    void* unk710;
    void* unk718;
    void* unk720;
    void* unk728;
    void* unk730;
    void* unk738;
    void* unk740;
    void* unk748;
    void* unk750;
    void* unk758;
    void* unk760;
    void* unk768;
    void* unk770;
    void* unk778;
    void* unk780;
    void* unk788;
    void* unk790;
    void* unk798;
    void* unk7a0;
    void* unk7a8;
    void* unk7b0;
    void* unk7b8;
    void* unk7c0;
    void* unk7c8;
    void* unk7d0;
    void* unk7d8;
    void* unk7e0;
    void* unk7e8;
    void* unk7f0;
    void* unk7f8;
    void* unk800;
    void* unk808;
    void* unk810;
    void* unk818;
    void* unk820;
    void* unk828;
    void* unk830;
    void* unk838;
    void* unk840;
    void* unk848;
    void* unk850;
    void* unk858;
    void* unk860;
    void* unk868;
    void* unk870;
    void* unk878;
    void* unk880;
    void* unk888;
    void* unk890;
    void* unk898;
    void* unk8a0;
    void* unk8a8;
    void* unk8b0;
    void* unk8b8;
    void* unk8c0;
    void* unk8c8;
    void* unk8d0;
    void* unk8d8;
    void* unk8e0;
    void* unk8e8;
    void* unk8f0;
    void* unk8f8;
    void* unk900;
    void* unk908;
    void* unk910;
    void* unk918;
    void* unk920;
    void* unk928;
    void* unk930;
    void* unk938;
    void* unk940;
    void* unk948;
    void* unk950;
    void* unk958;
    void* unk960;
    void* unk968;
    void* unk970;
    void* unk978;
    void* unk980;
    void* unk988;
    void* unk990;
    void* unk998;
    void* unk9a0;
    void* unk9a8;
    void* unk9b0;
    void* unk9b8;
    void* unk9c0;
    void* unk9c8;
    void* unk9d0;
    void* unk9d8;
    void* unk9e0;
    void* unk9e8;
    void* unk9f0;
    void* unk9f8;
    void* unka00;
    void* unka08;
    void* unka10;
    void* unka18;
    void* unka20;
    void* unka28;
    void* unka30;
    void* unka38;
    void* unka40;
    void* unka48;
    void* unka50;
    void* unka58;
    void* unka60;
    void* unka68;
    void* unka70;
    void* unka78;
    void* unka80;
    void* unka88;
    void* unka90;
    void* unka98;
    void* unkaa0;
    void* unkaa8;
    void* unkab0;
    void* unkab8;
    void* unkac0;
    void* unkac8;
    void* unkad0;
    void* unkad8;
    void* unkae0;
    void* unkae8;
    void* unkaf0;
    void* unkaf8;
    void* unkb00;
    void* unkb08;
    void* unkb10;
    void* unkb18;
    void* unkb20;
    void* unkb28;
    void* unkb30;
    void* unkb38;
    void* unkb40;
    void* unkb48;
    void* unkb50;
    void* unkb58;
    void* unkb60;
    void* unkb68;
    void* unkb70;
    void* unkb78;
    void* unkb80;
    void* unkb88;
    void* unkb90;
    void* unkb98;
    void* unkba0;
    void* unkba8;
    void* unkbb0;
    void* unkbb8;
    void* unkbc0;
    void* unkbc8;
    void* unkbd0;
    void* unkbd8;
    void* unkbe0;
    void* unkbe8;
    void* unkbf0;
    void* unkbf8;
    void* unkc00;
    void* unkc08;
    void* unkc10;
    void* unkc18;
    void* unkc20;
    void* unkc28;
    void* unkc30;
    void* unkc38;
    void* unkc40;
    void* unkc48;
    void* unkc50;
    void* unkc58;
    void* unkc60;
    void* unkc68;
    void* unkc70;
    void* unkc78;
    Unknown140f00560Array ActorsToDisplayOnTheHUDArray;
};

// The lambda's captures: the player position, the compass distance and the player.
struct Unknown140f00560Array::Lambda {
    const NiPoint3* pPlayerPos;
    const float* pCompassDistSquare;
    PlayerCharacter* pPlayer;

    BSContainer::ForEachResult operator()(Unknown140f00560Handle hActor) const
    {
        const float& fDist = *pCompassDistSquare;
        if (ShouldDisplayHUDMarker_f(hActor, *pPlayerPos, fDist)) {
            pPlayer->ActorsToDisplayOnTheHUDArray.Add(hActor);
        }
        return BSContainer::kContinue;
    }
};

BSContainer::ForEachResult Unknown140f00560Array::BSTArray_ForEach(const Lambda& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (Unknown140f00560Handle& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            result = BSContainer::kStop;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140f00560

// @f4 0x140f00640
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_5cd76efe0fd17922ed8c5fb1768f2c73> >   bstarray.h:712
namespace f4m_140f00650 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_ForEach_2(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140f00650

// @f4 0x140f006c0
// BGSEquipSlot::ForEachBaseSlot<<lambda_0d2081efaebebaf44b51278397988710>,<lambda_968d5fc97d1a787e1ad0b1081d915e61> >   bgsequipslot.h:126
namespace f4m_140f006d0 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140f006d0

// @f4 0x140f00790
// CombatManager::ForEachCombatGroupMember<PlayerEvaluateCombatFunctor>   combatmanager.h:136
namespace f4m_140f007a0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

struct PairHolder
{
    __int64 found;
    __int64 copy;
};

extern void* pPlayer_f;
void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
void PlayerEvaluateCombatFunctor_op_call(void*, void*);
bool CombatGroup_IsTarget(void*, void*);

static inline int64_t GetSmartPointer(uint32_t handle)
{
    PairHolder holder;
    holder.found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&handle, &holder.found);
    int64_t spmember = holder.found;
    holder.copy = spmember;
    return spmember;
}

static inline bool AcceptGroup(__int64 a1, __int64 group)
{
    if (!CombatGroup_IsTarget((void*)group, pPlayer_f)) {
        return false;
    }
    *(int*)((char*)a1 + 4) += *(int*)((char*)group + 0x30);
    return *(uint32_t*)((char*)group + 0x98) <= 0;
}

void CombatManager_ForEachCombatGroupMember(__int64 a0, __int64 a1)
{
    uint32_t i = 0;
    if (0 < *(uint16_t*)((char*)a0 + 0x1a)) {
        do {
            __int64* arr = *(__int64**)((char*)a0 + 0x10);
            __int64 group = arr[i];
            if (group != 0) {
                if (AcceptGroup(a1, group)) {
                    uint32_t j = 0;
                    if (*(uint32_t*)((char*)group + 0x30) > j) {
                        do {
                            __int64 members = *(__int64*)((char*)group + 0x20);
                            uint32_t handle = *(uint32_t*)((char*)members + (__int64)j * 0x18);
                            int64_t spmember = GetSmartPointer(handle);
                            if (spmember != 0) {
                                PlayerEvaluateCombatFunctor_op_call((void*)a1, (void*)spmember);
                                __int64 ref = spmember + 0x20;
                                long n = _InterlockedDecrement((long*)((char*)ref + 8));
                                if ((n & 0x3ff) == 0) {
                                    ((vc0*)ref)->s1();
                                }
                            }
                            j++;
                        } while (j < *(uint32_t*)((char*)group + 0x30));
                    }
                }
            }
            i++;
        } while (i < *(uint16_t*)((char*)a0 + 0x1a));
    }
}
}   // namespace f4m_140f007a0

// @f4 0x140f008a0
// ProcessLists::ForHighProcessArray<PlayerMagnetismUtil::ActorTargetFinder>   processlists.h:413
namespace f4m_140f008b0 {
struct Object
{
    uint8_t unknown000[0x40];
    uint32_t* items;
    uint8_t unknown048[0x8];
    uint32_t count;
};

bool PlayerMagnetismUtil_ActorTargetFinder_op_call(void* destination, uint32_t* element, uint32_t* items);

void ProcessLists_ForHighProcessArray(Object* object, void* destination)
{
    bool keepGoing = true;
    for (uint32_t index = 0; index < object->count && keepGoing; ++index)
        keepGoing = PlayerMagnetismUtil_ActorTargetFinder_op_call(destination, &object->items[index], object->items);
}
}   // namespace f4m_140f008b0

// @f4 0x140f00b00
// PlayerMagnetismUtil::ActorTargetFinder::~ActorTargetFinder
namespace f4m_140f00b10 {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void PlayerMagnetismUtil_ActorTargetFinder_dtor(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace f4m_140f00b10

// @f4 0x140f00b60
// NiPointer<ImageSpaceModifierInstanceDOF>::operator=   nismartpointer.h:155
namespace f4m_140f00b70 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140f00b70

// @f4 0x140f01390
// PlayerEvaluateCombatFunctor::operator()   playercharacter_combat.cpp:234
namespace f4m_140f013a0 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	char pad34[0x64];
	unsigned int u98;
};

struct Object
{
	char pad00[0x4];
	unsigned int u4;
};

extern unsigned __int64 pPlayer_f;
unsigned char CombatGroup_IsTarget(Arg1*, unsigned __int64);

unsigned char PlayerEvaluateCombatFunctor_op_call_2(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = CombatGroup_IsTarget(apArg1, pPlayer_f);
	if ((unsigned char)r0)
	{
	unsigned int v0 = apArg1->u30;
	apThis->u4 = apThis->u4 + v0;
	return apArg1->u98 <= 0;
	}
	return 0;
}
}   // namespace f4m_140f013a0

// @f4 0x140f013f0
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140f01400 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;

extern "C" uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern "C" void BGSObjectInstance_ctor(void* a1, const void* a2);

struct Functor_140f01400 {
    void* vftable;
    void* m_o8;
    Functor_140f01400(void* a) : vftable(&DAT_142c4a948), m_o8(a) {}
    ~Functor_140f01400() { vftable = &DAT_142c496c8; }
};

struct Ref_140f01400 {
    uint64_t m_o0;
    long m_o8;
};

struct Elem_140f01400 {
    uint64_t m_o0;
    uint64_t m_o8;
    uint64_t m_o10;
    uint32_t m_o18;
    uint32_t m_o1c;
    Ref_140f01400* m_o20;
};

struct Obj_140f01400 {
    Elem_140f01400* m_o0;
    uint32_t m_o8;

    uint32_t BSTArray_Add(const Elem_140f01400* src);
};

uint32_t Obj_140f01400::BSTArray_Add(const Elem_140f01400* src) {
    uint32_t idx;
    {
        Functor_140f01400 f(this);
        idx = BSTArrayBase_AddUninitialized(reinterpret_cast<char*>(this) + 0x10, &f, m_o8, 0x28);
    }
    if (idx != 0xFFFFFFFF) {
        Elem_140f01400* dst = reinterpret_cast<Elem_140f01400*>(reinterpret_cast<char*>(m_o0) + static_cast<uint64_t>(idx) * 0x28);
        if (dst) {
            BGSObjectInstance_ctor(dst, src);
            dst->m_o10 = src->m_o10;
            dst->m_o18 = src->m_o18;
            dst->m_o20 = src->m_o20;
            Ref_140f01400* p = src->m_o20;
            if (p) {
                _InterlockedIncrement(&p->m_o8);
            }
            dst->m_o20 = p;
        }
    }
    return idx;
}
}   // namespace f4m_140f01400

// @f4 0x140f014a0
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140f014b0 {
struct EquippedItem;  // EquippedItem

// BSTArray<EquippedItem, BSTArrayHeapAllocator>
struct EquippedItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EquippedItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(EquippedItem) */);
}
}   // namespace f4m_140f014b0

// @f4 0x142aabd30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aabd40 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142aabd40

// @f4 0x142aabd60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aabd70 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aabd70

// @f4 0x142aabd70
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstscattertable.h:163
namespace f4m_142aabd80 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142aabd80()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142aabd80

// @f4 0x142aabdc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aabdd0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aabdd0

// @f4 0x142aabdd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142aabde0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aabde0

// @f4 0x142aabde0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aabdf0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aabdf0

// @f4 0x142aabdf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142aabe00 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142aabe00

// @f4 0x142aabe00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142aabe10 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142aabe10

// @f4 0x142aabe10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aabe20 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_6();

void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142aabe20

// @f4 0x142aabe20
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aabe30 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aabe30

// @f4 0x142aabe40
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142aabe50 {
extern float DEG_1_f;
extern float DAT_142c54434;
extern float DEG_180_f;

void init_DEG_180()
{
	DEG_180_f = DAT_142c54434 * DEG_1_f;
}
}   // namespace f4m_142aabe50

// @f4 0x142aabe60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aabe70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aabe70

// @f4 0x142aabe80
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142aabe90 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_142aabe90

// @f4 0x142aabea0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aabeb0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aabeb0

// @f4 0x142aabf70
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aabf80 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aabf80

// @f4 0x142aacd90
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aacda0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aacda0

// @f4 0x142aacdb0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142aacdc0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142aacdc0

// @f4 0x142aace40
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aace50 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aace50

// @f4 0x142aace60
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aace70 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aace70

// @f4 0x142aacef0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aacf00 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ac8dc4;
extern float DAT_145ac8dc8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ac8dc4 = fBS2HkScaleSC_f;
	DAT_145ac8dc8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aacf00

// @f4 0x142aacf20
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aacf30 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ac8db4;
extern float DAT_145ac8db8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ac8db4 = fHk2BSScaleSC;
	DAT_145ac8db8 = fHk2BSScaleSC;
}
}   // namespace f4m_142aacf30

// @f4 0x142be3a30
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be3a40 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142be3a40() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142be3a40

// @f4 0x142be3a90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be3aa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be3aa0

// @f4 0x142be3aa0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142be3ab0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be3ab0

// @f4 0x142be3ab0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be3ac0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be3ac0

// @f4 0x142be3ac0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142be3ad0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be3ad0

// @f4 0x142be3ad0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142be3ae0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142be3ae0

// @f4 0x142be3ae0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be3af0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142be3af0
