#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <cstdint>
#include <string.h>

// @f4 0x140ba34b0
// PowerArmorModMenu::GetCurrent3D   powerarmormodmenu.cpp:176
namespace f4m_140ba34c0 {
// PowerArmorModMenu_GetCurrent3D: calls virtual function 140 of the object held at +0x2F8.
// src: reasoned (name unknown)
class Inner_140ba34c0 {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();  // 460
};

struct Object_140ba34c0 {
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
    Inner_140ba34c0* inner;  // 2F8

    void PowerArmorModMenu_GetCurrent3D();
};

void Object_140ba34c0::PowerArmorModMenu_GetCurrent3D()
{
    inner->Unk8C();
}
}   // namespace f4m_140ba34c0

// @f4 0x140ba70c0
// BGSMod::Template::Item::ForEachUniqueAttachmentInHierarchy<<lambda_cf9576ac3dd65d4f5c3d3e3f991b498b> >   bgsmod_template.h:265
namespace f4m_140ba70d0 {
extern unsigned char DAT_143781f08[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
__int64 Template_Item_GetParentItem(__int64);
int lambda_9189089c_op_call(__int64, __int64);
void BSTScatterTableBase_dtor(__int64);
__int64 MemoryManager_GetThreadScrapHeap(__int64);
void MemoryManager_UpdateInitState(__int64, __int64);

void Template_Item_ForEachUniqueAttachmentInHierarchy(__int64 a0, __int64 a1)
{
    struct { __int64 q[10]; } lframe;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1026;
    __int64 v1031;
    __declspec(align(16)) int v_lh2;
    int v_lh0;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    __int64 v1043;
    __int64 v1044;
    __int64 v1045;
    unsigned int v1046;
    unsigned int v1047;
    unsigned int v1048;
    unsigned int v1049;
    unsigned int v1050;
    __int64 v1051;
    unsigned int v1052;
    unsigned int v1053;
    __int64 v1054;
    __int64 v1055;
    __int64 v1056;
    __int64 v1057;
    unsigned int v1062;
    __int64 v1071;
    __int64 v1076;
    __int64 v1088;
    unsigned int v1105;
    __int64 v1106;
    unsigned int v1107;
    v1007 = (unsigned int)((unsigned int)0);
    v1008 = (__int64)((__int64)DAT_143781f08);
    v1009 = (__int64)((__int64)(a1));
    v1010 = (__int64)((__int64)(a0));
    *(__int64*)((char*)((__int64)&lframe) + 44) = (__int64)(v1007);
    *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1008);
    *(int*)((char*)((__int64)&lframe) + 52) = (int)((unsigned int)(v1007));
    if ((int)(*(int*)DAT_1438cce00) != (int)2) {
        v1011 = (__int64)((__int64)DAT_1438cce00);
        v1012 = (__int64)((__int64)DAT_1438cc980);
        MemoryManager_UpdateInitState((__int64)(v1012), (__int64)(v1011));
    }
    v1026 = (__int64)((__int64)DAT_1438cc980);
    v1031 = (__int64)MemoryManager_GetThreadScrapHeap((__int64)(v1026));
    *(__int64*)((char*)((__int64)&lframe) + 72) = (__int64)(v1007);
    v_lh2 = (int)((int)1);
    v_lh0 = (int)((unsigned int)(v1007));
    *(__int64*)((char*)((__int64)&lframe) + 64) = (__int64)(v1031);
    if (v1010 == (__int64)0) goto L140ba7225;
    L140ba7160:;
    v1040 = (__int64)(*(__int64*)((char*)(v1010) + 16));
    v1041 = (__int64)((__int64)&lframe + (__int64)32);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1009);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1041);
    v1042 = ((__int64)&v_lh0);
    v1043 = (__int64)((__int64)&v_lh2);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1042);
    v1043 = (__int64)((__int64)&v_lh2);
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1043);
    if (v1040 != (__int64)0) {
        v1044 = (unsigned int)(*(int*)((char*)(v1010) + 24));
        v1045 = (__int64)(v1044 + v1040);
        if (v1045 != (__int64)0) {
            v1046 = (unsigned int)((unsigned int)(v1007));
            v1047 = (unsigned int)((unsigned int)(v1007));
            L140ba71a0:;
            v1048 = (unsigned int)(*(unsigned char*)((char*)(v1045) + 3));
            if ((unsigned char)(v1048) == (unsigned char)0) goto L140ba723c;
            if ((unsigned char)(v1048) != (unsigned char)255) {
                v1049 = (unsigned int)(*(int*)((char*)(v1045)));
                v1047 = (unsigned int)(v1047 + (unsigned int)1);
                v1045 = (__int64)(v1045 + (__int64)4);
                v1050 = (unsigned int)(v1049 & (unsigned int)16777215);
                v1046 = (unsigned int)(v1046 + v1050);
                if (v1047 < (unsigned int)2) goto L140ba71a0;
            }
        }
    }
    v1051 = (__int64)(v1007);
    v1052 = (unsigned int)((unsigned int)(v1007));
    L140ba71cd:;
    v1053 = (unsigned int)((unsigned int)(v1007));
    L140ba71d0:;
    if (v1053 < v1052) {
        v1054 = (unsigned int)(v1053);
        v1055 = (__int64)((__int64)&lframe);
        v1056 = (__int64)(v1054 << (unsigned char)4);
        v1057 = (__int64)(v1056 + v1051);
        v1062 = (int)lambda_9189089c_op_call((__int64)(v1055), (__int64)(v1057));
        v1053 = (unsigned int)(v1053 + (unsigned int)1);
        if (v1062 == (unsigned int)1) goto L140ba71d0;
    }
    if (v_lh2 == (int)1) {
        v_lh0 = (int)(v_lh0 + (int)1);
        v1071 = (__int64)(v1010);
        v1076 = (__int64)Template_Item_GetParentItem((__int64)(v1071));
        v1010 = (__int64)(v1076);
        if (v1076 != (__int64)0) goto L140ba7160;
    }
    L140ba7225:;
    v1088 = (__int64)((__int64)&lframe + (__int64)40);
    BSTScatterTableBase_dtor((__int64)(v1088));
    return;
    L140ba723c:;
    v1105 = (unsigned int)(*(int*)((char*)(v1045)));
    v1106 = (unsigned int)(v1046);
    v1107 = (unsigned int)(v1105 >> (unsigned char)4);
    v1051 = (__int64)(v1106 + v1040);
    v1052 = (unsigned int)(v1107 & (unsigned int)1048575);
    goto L140ba71cd;
}
}   // namespace f4m_140ba70d0

// @f4 0x142a8a010
// `dynamic initializer for 'g_PowerArmorModMenuFactory''   powerarmormodmenu.cpp:29
namespace f4m_142a8a020 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu();

uint64_t init_g_PowerArmorModMenuFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "PowerArmorModMenu", (void*)&TMenuFactory_CreateMenu, 0);
}
}   // namespace f4m_142a8a020
