#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <functional>
#include <memory>
#include <stdint.h>
#include <xutility>
#include <vector>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdlib.h>
#include <atomic>

// @f4 0x1412a7a40
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412a7a50 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412a7a50

// @f4 0x1412a7a90
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412a7aa0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412a7aa0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412a7aa0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412a7aa0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1412a7aa0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1412a7aa0** item)
{
    EntryManager1412a7aa0* manager = DAT_1458cd0a0;
    Entry1412a7aa0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412a7aa0

// @f4 0x1412a7ae0
// MenuControls::MenuControls   menucontrols.cpp:81
namespace f4m_1412a7af0 {
extern const void* const DAT_142d1d1d8;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* arrayBase);

class MenuControls;
extern MenuControls* DAT_1458d0ad8;

class BSInputEventUser;

struct HandlerArray
{
    HandlerArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSInputEventReceiver
{
public:
    BSInputEventReceiver() : uiCurrInputTimeCount(-1) {}
    virtual ~BSInputEventReceiver();

    int32_t uiCurrInputTimeCount;
};

class BSTSingletonMenuControls
{
public:
    BSTSingletonMenuControls();
    uint64_t singletonStorage;
};

class MenuControls : public BSInputEventReceiver, public BSTSingletonMenuControls
{
public:
    MenuControls() throw();
    virtual ~MenuControls();
    void RegisterHandlers();

    HandlerArray HandlersA;
    void* pConvertHandler;
    void* pDisconnectHandler;
    void* pClickHandler;
    void* pQuickSaveLoadHandler;
    void* pMenuOpenHandler;
    void* pScreenshotHandler;
    void* pCameraZoomHandler;
    void* pPipboyHandler;
};

inline BSTSingletonMenuControls::BSTSingletonMenuControls()
{
    DAT_1458d0ad8 = static_cast<MenuControls*>(this);
}

// src: PC_PDB_2019 0x1412a7af0
MenuControls::MenuControls() throw()
{
    pConvertHandler = nullptr;
    pDisconnectHandler = nullptr;
    pClickHandler = nullptr;
    pQuickSaveLoadHandler = nullptr;
    pMenuOpenHandler = nullptr;
    pScreenshotHandler = nullptr;
    pCameraZoomHandler = nullptr;
    pPipboyHandler = nullptr;
    RegisterHandlers();
}
}   // namespace f4m_1412a7af0

// @f4 0x1412a7be0
// MenuControls::IsScreenshotQueued   menucontrols.cpp:753
namespace f4m_1412a7bf0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool MenuControls_IsScreenshotQueued(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x58));
    if (value1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((value1 + 0x10));
        if (value2 != 0) {
            *reinterpret_cast<uint8_t*>((value1 + 0x10)) = 0;
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_1412a7bf0

// @f4 0x1412a7c00
// MenuControls::IsMultiScreenshotQueued   menucontrols.cpp:766
namespace f4m_1412a7c10 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool MenuControls_IsMultiScreenshotQueued(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x58));
    if (value1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((value1 + 0x11));
        if (value2 != 0) {
            *reinterpret_cast<uint8_t*>((value1 + 0x11)) = 0;
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_1412a7c10

// @f4 0x1412a7c20
// MenuControls::QueueScreenshot   menucontrols.cpp:778
namespace f4m_1412a7c30 {
// The object reached through the +0x58 member carries a one-byte state flag at +0x10.
struct FlagHolder {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    uint8_t flag; // +0x10
};

// The receiver holds the FlagHolder pointer at offset 0x58.
struct FlagOwner {
    char unk00[0x58];
    FlagHolder* holder; // +0x58
};

// Atomically-style one-shot flag test and set: returns true only when it changes the flag.
bool MenuControls_QueueScreenshot(FlagOwner* self)
{
    FlagHolder* holder = self->holder;
    if (holder != nullptr && holder->flag == 0)
    {
        holder->flag = 1;
        return true;
    }
    return false;
}
}   // namespace f4m_1412a7c30

// @f4 0x1412a7c40
// MenuControls::ForcePauseGame   menucontrols.cpp:792
namespace f4m_1412a7c50 {
struct IntField { int value; };

struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8(__int64);
};

extern "C" int atexit(void(*)());
extern unsigned char QEmptyString_2_destroy_empty[];
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142d1e218[];
extern unsigned char DAT_142d1e238[];
extern unsigned char DAT_1458cec18[];
extern unsigned char DAT_1458d0898[];
extern unsigned char DAT_1458d0ac8[];
extern unsigned char DAT_1458d4170[];
extern unsigned char DAT_1458d4178[];
extern unsigned char tes_f[];
extern unsigned char DAT_145adc2e0[];
extern unsigned char DAT_145adc2f0[];
void PauseMenu_TogglePauseMenu();
__int64 BSTGlobalEvent_EventSource_ctor(__int64, __int64);
__int64 BSTEventSource_Notify(__int64, __int64);
__int64 UserEvents_QPause();
void ButtonEvent_Init(void*, int, int, int, float, float);
struct AppPausedEvent { unsigned char flag; };
void BSFixedString_ctor(__int64, __int64);
void BSFixedString_ctor_2(__int64, __int64);
void BSFixedString_dtor(__int64);
void BSFixedString_op_assign(__int64, __int64);
unsigned char UI_GetMenuOpen(__int64, __int64);
__int64 InterfaceStrings_QFaderMenu();
__int64 InterfaceStrings_QPauseMenu();
void UIMessageQueue_AddMessage(__int64, __int64, int);

__int64 MenuControls_ForcePauseGame(__int64 a0)
{
    struct { __int64 q[8]; } lframe;
    __int64 v1003;
    __int64 v1005;
    __int64 v1010;
    __int64 v1019;
    __int64 v1020;
    unsigned char v1025;
    __int64 v1034;
    __int64 v1035;
    unsigned int v1036;
    unsigned int v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1067;
    __int64 v1068;
    unsigned int v1082;
    __int64 v1083;
    float v1084;
    __int64 v1085;
    unsigned int v1086;
    unsigned int v1087;
    __int64 v1105;
    __int64 v1114;
    __int64 v1115;
    __int64 v1129;
    __int64 v1130;
    __int64 v1131;
    __int64 v1145;
    __int64 v1163;
    __int64 v1172;
    __int64 v1173;
    unsigned char v1178;
    __int64 v1187;
    __int64 v1192;
    unsigned int v1201;
    __int64 v1202;
    __int64 v1203;
    __int64 v1230;
    AppPausedEvent appPausedEvent;
    __int64 v1232;
    __int64 v1233;
    __int64 v1234;
    __int64 v1247;
    __int64 v1248;
    unsigned char t8;
    v1003 = (__int64)((__int64)(*(__int64*)tes_f));
    if (v1003 != (__int64)0) {
        if ((unsigned char)*(unsigned char*)((char*)(v1003) + 197) != (unsigned char)0) goto L1412a7e29;
        if ((unsigned char)*(unsigned char*)((char*)(v1003) + 198) != (unsigned char)0) goto L1412a7e29;
    }
    v1005 = (__int64)((__int64)(*(__int64*)DAT_1458d0898));
    if ((unsigned int)*(int*)((char*)(v1005) + 480) <= (unsigned int)0) {
        v1010 = (__int64)InterfaceStrings_QFaderMenu();
        v1019 = (__int64)(v1005);
        v1020 = (__int64)(v1010);
        v1025 = (unsigned char)UI_GetMenuOpen((__int64)(v1019), (__int64)(v1020));
        if (v1025 == (unsigned char)0) {
            v1034 = (unsigned int)((unsigned int)0);
            v1035 = (__int64)((__int64)DAT_142d1e218);
            *(int*)((char*)((__int64)&lframe) + 8) = (int)((int)(-1));
            *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1035);
            v1036 = (unsigned int)((int)(*(int*)DAT_1458d4178));
            *(int*)((char*)((__int64)&lframe) + 16) = (int)((int)7);
            *(int*)((char*)((__int64)&lframe) + 12) = (int)((unsigned int)(v1034));
            *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1034);
            *(int*)((char*)((__int64)&lframe) + 32) = (int)((int)(-1));
            *(int*)((char*)((__int64)&lframe) + 36) = (int)((unsigned int)(v1034));
            t8 = (unsigned char)((unsigned char)(v1036) & (unsigned char)1);
            if (t8 == (unsigned char)0) {
                v1037 = (unsigned int)(v1036 | (unsigned int)1);
                v1038 = (__int64)((__int64)DAT_142c4bb83);
                v1039 = (__int64)((__int64)DAT_1458d4170);
                *(int*)DAT_1458d4178 = (int)(v1037);
                BSFixedString_ctor((__int64)(v1039), (__int64)(v1038));
                atexit((void(*)())(void*)QEmptyString_2_destroy_empty);
            }
            v1067 = (__int64)((__int64)DAT_1458d4170);
            v1068 = (__int64)((__int64)&lframe + (__int64)40);
            BSFixedString_ctor_2((__int64)(v1068), (__int64)(v1067));
            v1082 = (unsigned int)((unsigned int)0);
            v1083 = (__int64)((__int64)DAT_142d1e238);
            v1084 = (float)((float)0);
            v1085 = (__int64)((__int64)&lframe);
            v1086 = (unsigned int)(v1082 + (unsigned int)2);
            v1087 = (unsigned int)((unsigned int)0);
            (&((IntField*)((char*)&lframe + 48))->value)[0] = -1;
            *(unsigned char*)((char*)((__int64)&lframe) + 52) = (unsigned char)((unsigned char)(v1034));
            *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1083);
            *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1034);
            *(int*)((char*)((__int64)&lframe) + 16) = (int)((unsigned int)(v1034));
            ButtonEvent_Init((void*)&lframe, (int)((int)(v1086)), (int)((int)(v1087)), (int)((int)(v1082)), (float)(v1084), (float)(v1084));
            v1105 = (__int64)UserEvents_QPause();
            v1114 = (__int64)((__int64)&lframe + (__int64)40);
            v1115 = (__int64)(v1105);
            BSFixedString_op_assign((__int64)(v1114), (__int64)(v1115));
            v1129 = (__int64)(*(__int64*)((char*)(a0) + 80));
            v1130 = (__int64)((__int64)&lframe);
            v1131 = (__int64)(*(__int64*)((char*)(v1129)));
            ((vc0*)(v1129))->s8((__int64)(v1130));
            v1145 = (__int64)((__int64)&lframe + (__int64)40);
            BSFixedString_dtor((__int64)(v1145));
            goto L1412a7dde;
        }
        v1005 = (__int64)((__int64)(*(__int64*)DAT_1458d0898));
    }
    v1163 = (__int64)InterfaceStrings_QPauseMenu();
    v1172 = (__int64)(v1005);
    v1173 = (__int64)(v1163);
    v1178 = (unsigned char)UI_GetMenuOpen((__int64)(v1172), (__int64)(v1173));
    if (v1178 != (unsigned char)0) {
        v1187 = (__int64)((__int64)(*(__int64*)DAT_1458d0ac8));
        if (v1187 == (__int64)0) goto L1412a7dde;
        v1192 = (__int64)InterfaceStrings_QPauseMenu();
        v1201 = (unsigned int)((int)1);
        v1202 = (__int64)(v1187);
        v1203 = (__int64)(v1192);
        UIMessageQueue_AddMessage((__int64)(v1202), (__int64)(v1203), (int)((int)(v1201)));
        goto L1412a7dde;
    }
    PauseMenu_TogglePauseMenu();
    L1412a7dde:;
    v1230 = (__int64)((__int64)(*(__int64*)DAT_145adc2e0));
    (&appPausedEvent.flag)[0] = 1;
    if (v1230 == (__int64)0) {
        v1232 = (__int64)((__int64)(*(__int64*)DAT_1458cec18));
        v1233 = (__int64)((__int64)DAT_145adc2f0);
        v1234 = (__int64)(v1232 + (__int64)16);
        v1230 = (__int64)BSTGlobalEvent_EventSource_ctor((__int64)(v1233), (__int64)(v1234));
        *(__int64*)DAT_145adc2e0 = (__int64)(v1230);
    }
    v1247 = (__int64)(v1230 + (__int64)16);
    v1248 = (__int64)((__int64)&appPausedEvent);
    v1003 = (__int64)BSTEventSource_Notify((__int64)(v1247), (__int64)(v1248));
    L1412a7e29:;
    return (__int64)(v1003);
}
}   // namespace f4m_1412a7c50

// @f4 0x1412a7f90
// MenuControls::RegisterHandler   menucontrols.cpp:102
namespace f4m_1412a7fa0 {
extern void* DAT_142c4a948;
uint32_t BSTArrayBase_AddUninitialized(void* pBase, void* pFunctor, uint32_t uiCount, uint32_t uiElemSize);

struct Functor_1412a7fa0
{
	void* m_o0;
	void* m_o8;
};

struct Elem_1412a7fa0
{
	uint8_t m_o0[8];
	uint8_t m_o8;
};

struct Array_1412a7fa0
{
	Elem_1412a7fa0** m_o0;
	uint32_t m_o8;
	uint32_t m_oc;
	uint8_t m_o10[1];
};

struct Outer_1412a7fa0
{
	uint8_t m_o0[0x18];
	Array_1412a7fa0 m_o18;
};

void MenuControls_RegisterHandler(Outer_1412a7fa0* pThis, Elem_1412a7fa0* pElem)
{
	if (!pElem)
	{
		return;
	}

	pElem->m_o8 = 1;
	Array_1412a7fa0* pArr = &pThis->m_o18;
	Functor_1412a7fa0 functor;
	functor.m_o0 = &DAT_142c4a948;
	functor.m_o8 = pArr;

	uint32_t idx = BSTArrayBase_AddUninitialized(pArr->m_o10, &functor, pArr->m_o8, 8);
	if (idx != (uint32_t)-1)
	{
		Elem_1412a7fa0** pSlot = &pArr->m_o0[idx];
		if (pSlot)
		{
			*pSlot = pElem;
		}
	}
}
}   // namespace f4m_1412a7fa0

// @f4 0x1412a8000
// MenuControls::UnregisterHandler   menucontrols.cpp:115
namespace f4m_1412a8010 {
struct Holder_1412a8010 {
    uint8_t unk00[0x18];
    uint64_t* data;
    uint32_t capacity;
    uint32_t unk24;
    BSTArrayBase base;
};

void MenuControls_UnregisterHandler(Holder_1412a8010* obj, uint64_t val) {
    uint32_t size = obj->base.size;
    int32_t idx = -1;
    for (uint32_t i = 0; i < size && idx == -1; ++i) {
        if (obj->data[i] == val) {
            idx = (int32_t)i;
        }
    }
    if (idx != -1) {
        uint32_t count = 1;
        uint32_t rem = size - (uint32_t)idx - 1;
        if (rem < count) {
            count = rem;
        }
        obj->base.MoveItems(obj->data, (uint32_t)idx, size - count, count, sizeof(uint64_t));
        obj->base.size--;
    }
}
}   // namespace f4m_1412a8010

// @f4 0x1412a8620
// MenuControls::UnregisterHandlers   menucontrols.cpp:723
namespace f4m_1412a8630 {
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
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
    Object3* m38; // +0x38
    Object4* m40; // +0x40
    Object5* m48; // +0x48
    Object6* m50; // +0x50
    Object7* m58; // +0x58
    Object8* m60; // +0x60
    Object9* m68; // +0x68
};

struct Object2
{
    virtual void* vf0(int);
};

struct Object3
{
    virtual void* vf0(int);
};

struct Object4
{
    virtual void* vf0(int);
};

struct Object5
{
    virtual void* vf0(int);
};

struct Object6
{
    virtual void* vf0(int);
};

struct Object7
{
    virtual void* vf0(int);
};

struct Object8
{
    virtual void* vf0(int);
};

struct Object9
{
    virtual void* vf0(int);
};

void* MenuControls_UnregisterHandler(Object*, void*);

void MenuControls_UnregisterHandlers(Object* apArg1)
{
    MenuControls_UnregisterHandler(apArg1, apArg1->m30);
    MenuControls_UnregisterHandler(apArg1, apArg1->m38);
    MenuControls_UnregisterHandler(apArg1, apArg1->m40);
    MenuControls_UnregisterHandler(apArg1, apArg1->m48);
    MenuControls_UnregisterHandler(apArg1, apArg1->m50);
    MenuControls_UnregisterHandler(apArg1, apArg1->m58);
    MenuControls_UnregisterHandler(apArg1, apArg1->m60);
    MenuControls_UnregisterHandler(apArg1, apArg1->m68);
    if (apArg1->m30 != 0)
    {
        apArg1->m30->vf0(1);
    }
    (&apArg1->m30)[0] = 0;
    if (apArg1->m38 != 0)
    {
        apArg1->m38->vf0(0 + 1);
    }
    (&apArg1->m38)[0] = 0;
    if (apArg1->m40 != 0)
    {
        apArg1->m40->vf0(1);
    }
    (&apArg1->m40)[0] = 0;
    if (apArg1->m48 != 0)
    {
        apArg1->m48->vf0(1);
    }
    (&apArg1->m48)[0] = 0;
    if (apArg1->m50 != 0)
    {
        apArg1->m50->vf0(1);
    }
    (&apArg1->m50)[0] = 0;
    if (apArg1->m58 != 0)
    {
        apArg1->m58->vf0(1);
    }
    (&apArg1->m58)[0] = 0;
    if (apArg1->m60 != 0)
    {
        apArg1->m60->vf0(1);
    }
    (&apArg1->m60)[0] = 0;
    if (apArg1->m68 != 0)
    {
        apArg1->m68->vf0(1);
    }
    apArg1->m68 = 0;
}
}   // namespace f4m_1412a8630

// @f4 0x1412a8760
// <lambda_3cde0ce583a14de78d843d332eaf3b48>::operator()   bgsbasealias.h:166
namespace f4m_1412a8770 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_3cde0ce5_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1412a8770

// @f4 0x1412a8790
// <lambda_3cde0ce583a14de78d843d332eaf3b48>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1412a87a0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_3cde0ce5(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1412a87a0

// @f4 0x1412a87d0
// <lambda_ab67ec2a3600ff3ff1959072b31066dc>::operator()   aiprocess.h:1380
namespace f4m_1412a87e0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_ab67ec2a_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1412a87e0

// @f4 0x1412a8800
// <lambda_76a223c7c0064dd22b4e3cbbb5062513>::operator()   aiprocess.h:1395
namespace f4m_1412a8810 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_76a223c7_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1412a8810

// @f4 0x1412a8820
// <lambda_d145360e10301832dca671df64083795>::operator()   menucontrols.cpp:520
namespace f4m_1412a8830 {
inline void* operator new(size_t size, void* address) { return address; }

struct BSFixedString {
    BSFixedString(const char* text) throw();
    void* unk00; 
};

struct Interface_1412a8830 {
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual bool unkA8(const BSFixedString* name, bool* found);
};

struct Holder_1412a8830 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint64_t unk40; 
    Interface_1412a8830 iface; 
};

extern BSFixedString blockPipboy_f;
extern int32_t DAT_145adc2d8;
extern uint8_t operator_5_destroy_blockPipboy;
extern Holder_1412a8830* pPlayer;

void atexit_f(void* arg);

bool lambda_d145360e_op_call(void* unused)
{
    int32_t flags = DAT_145adc2d8;
    bool found = false;
    if (!(flags & 1))
    {
        DAT_145adc2d8 = flags | 1;
        new (&blockPipboy_f) BSFixedString("bBlockPipboy");
        atexit_f(&operator_5_destroy_blockPipboy);
    }
    return pPlayer->iface.unkA8(&blockPipboy_f, &found) && found;
}
}   // namespace f4m_1412a8830

// @f4 0x1412a88d0
// <lambda_33fbded84b2ed4314b1a040f6f440814>::operator()   menucontrols.cpp:531
namespace f4m_1412a88e0 {
// src: PC_PDB_2019 0x1412a88e0

struct PipboyBlockState {
    char pad00[0x20];
    uint8_t value;
    uint8_t hasValue;
    char pad22[2];
    BSSpinLock lock;
};

struct OptionalBool {
    uint8_t value;
    uint8_t hasValue;
};

struct BlockPipboyEventLambda {
    PipboyBlockState* state;
    bool lambda_33fbded8_op_call() const;
};

bool BlockPipboyEventLambda::lambda_33fbded8_op_call() const
{
    PipboyBlockState* st = state;
    OptionalBool blockPipboyEvent;
    OptionalBool* pEvent = &blockPipboyEvent;
    {
        BSAutoLock<BSSpinLock> lock(st->lock);
        pEvent->hasValue = 0;
        if (st->hasValue) {
            pEvent->value = st->value;
            pEvent->hasValue = 1;
        }
    }
    if (blockPipboyEvent.hasValue && blockPipboyEvent.value)
        return true;
    return false;
}
}   // namespace f4m_1412a88e0

// @f4 0x1412a8960
// <lambda_ea821aeaa729333264585f0fc30b42a8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412a8970 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ea821aea_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412a8970

// @f4 0x1412a89e0
// <lambda_619b2b47d2ac878152dd5f0a9a40eba1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412a89f0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_619b2b47_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412a89f0

// @f4 0x1412a8a60
// <lambda_0b8d429f039cab3dd7edb59d3f469c97>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412a8a70 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0b8d429f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412a8a70

// @f4 0x1412a8ae0
// <lambda_dd88321ae6a936d4582f139bc0e74c4c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412a8af0 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_dd88321a_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412a8af0

// @f4 0x1412a8b60
// <lambda_21809fd9d50587262ef7b1a4db0ba68d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412a8b70 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_21809fd9_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412a8b70

// @f4 0x1412a8bf0
// <lambda_aa5a4952f35b4bdfba146d50b6159d45>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412a8c00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_aa5a4952_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1412a8c00

// @f4 0x1412a8c40
// <lambda_aa5a4952f35b4bdfba146d50b6159d45>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412a8c50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_aa5a4952(ManagedObject* const& object)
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
}   // namespace f4m_1412a8c50

// @f4 0x1412a8cc0
// <lambda_c85c891216e0a4c2e5c4e859a94709b0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412a8cd0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c85c8912_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412a8cd0

// @f4 0x1412a8ce0
// <lambda_c85c891216e0a4c2e5c4e859a94709b0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412a8cf0 {
// Hands the object to the global manager and reports success.
// src: reasoned name unknown; kept as the placeholder.

extern void* DAT_1438ccfd8;   // the manager

void BSResource_EntryDB_Force(void* manager, void* object);

bool lambda_c85c8912(void* object)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1412a8cf0

// @f4 0x1412a8d10
// <lambda_e22cfb0b2ca328c5bdc81f536ae8343f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412a8d20 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412a8d20 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412a8d20 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412a8d20* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1412a8d20* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_e22cfb0b_op_call(void* context, Entry1412a8d20** item)
{
    EntryManager1412a8d20* manager = DAT_1458cd0a0;
    Entry1412a8d20* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412a8d20

// @f4 0x1412a8d60
// <lambda_e22cfb0b2ca328c5bdc81f536ae8343f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412a8d70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e22cfb0b(ManagedObject* const& object)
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
}   // namespace f4m_1412a8d70

// @f4 0x1412a8dc0
// <lambda_22811c615c4b6a718a22e47a6ed01f13>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412a8dd0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_22811c61_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1412a8dd0

// @f4 0x1412a8de0
// <lambda_22811c615c4b6a718a22e47a6ed01f13>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412a8df0 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force_2(void* owner, void* entry);

bool lambda_22811c61(void* entry)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, entry);
    return true;
}
}   // namespace f4m_1412a8df0

// @f4 0x1412a8e10
// <lambda_85a8e6581064058d13af308afde1aac2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412a8e20 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_85a8e658_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_1412a8e20

// @f4 0x1412a8e30
// <lambda_85a8e6581064058d13af308afde1aac2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412a8e40 {
// Global object pointer and the forwarding call target (src: executable data/callee at the referenced addresses).
extern "C" {
    extern void* DAT_1458cf070;
    void BSResource_EntryDB_Force_3(void* object, void* value);
}

// 26 bytes: forwards the supplied value to the global object's handler, then reports success.
bool lambda_85a8e658(void* value)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, value);
    return true;
}
}   // namespace f4m_1412a8e40

// @f4 0x1412a8ea0
// <lambda_dd506b958665839726ffeb8b5f175b44>::operator()   aiprocess.h:1441
namespace f4m_1412a8eb0 {
struct EntryFilter1412a8eb0 { const uint8_t* acceptedType; void** receiver; };
void BSTArray_Add(void* receiver, const void* const* entry);

int lambda_dd506b95_op_call(const EntryFilter1412a8eb0* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_1412a8eb0

// @f4 0x1412a8ee0
// <lambda_c4883228033a68d5f4c2476165fbed57>::operator()   aiprocess.h:1453
namespace f4m_1412a8ef0 {
void BSTArray_Add_2(void* apArg1);

int lambda_c4883228_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1412a8ef0

// @f4 0x1412a8f20
// <lambda_9dd6657174e8cd4784a1c229d20e70df>::operator()   aiprocess.h:1441
namespace f4m_1412a8f30 {
struct Form_1412a8f30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_1412a8f30
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_1412a8f30** form);

struct Functor_1412a8f30
{
    const uint8_t* formType;
    Collector_1412a8f30** collector;

    uint32_t operator()(Form_1412a8f30** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_9dd66571_op_call(Functor_1412a8f30* self, Form_1412a8f30** form)
{
    return (*self)(form);
}
}   // namespace f4m_1412a8f30

// @f4 0x1412a8fc0
// `anonymous namespace'::DeleteAndClear<CameraZoomHandler>   menucontrols.cpp:716
namespace f4m_1412a8fd0 {
// DeleteAndClear_f: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_1412a8fd0 {
public:
    virtual ~Inner_1412a8fd0();
};

struct Object_1412a8fd0 {
    Inner_1412a8fd0* object;  // 00

    void DeleteAndClear_f();
};

void Object_1412a8fd0::DeleteAndClear_f()
{
    delete object;
    object = 0;
}
}   // namespace f4m_1412a8fd0

// @f4 0x1412a8ff0
// `anonymous namespace'::DeleteAndClear<ClickHandler>   menucontrols.cpp:716
namespace f4m_1412a9000 {
// DeleteAndClear_2: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_1412a9000 {
public:
    virtual ~Inner_1412a9000();
};

struct Object_1412a9000 {
    Inner_1412a9000* object;  // 00

    void DeleteAndClear_2();
};

void Object_1412a9000::DeleteAndClear_2()
{
    delete object;
    object = 0;
}
}   // namespace f4m_1412a9000

// @f4 0x1412a9020
// `anonymous namespace'::DeleteAndClear<DisconnectHandler>   menucontrols.cpp:716
namespace f4m_1412a9030 {
// DeleteAndClear_3: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_1412a9030 {
public:
    virtual ~Inner_1412a9030();
};

struct Object_1412a9030 {
    Inner_1412a9030* object;  // 00

    void DeleteAndClear_3();
};

void Object_1412a9030::DeleteAndClear_3()
{
    delete object;
    object = 0;
}
}   // namespace f4m_1412a9030

// @f4 0x1412a9050
// `anonymous namespace'::DeleteAndClear<GFxConvertHandler>   menucontrols.cpp:716
namespace f4m_1412a9060 {
struct Object_1412a9060
{
    virtual ~Object_1412a9060();
};

struct Owner_1412a9060
{
    void DeleteAndClear_4();

    Object_1412a9060* object; // 0x00
};

// Deletes the owned object and clears the pointer.
void Owner_1412a9060::DeleteAndClear_4()
{
    if (object)
    {
        delete object;
    }
    object = NULL;
}
}   // namespace f4m_1412a9060

// @f4 0x1412a9080
// `anonymous namespace'::DeleteAndClear<MenuOpenHandler>   menucontrols.cpp:716
namespace f4m_1412a9090 {
// DeleteAndClear_5: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_1412a9090 {
public:
    virtual ~Inner_1412a9090();
};

struct Object_1412a9090 {
    Inner_1412a9090* object;  // 00

    void DeleteAndClear_5();
};

void Object_1412a9090::DeleteAndClear_5()
{
    delete object;
    object = 0;
}
}   // namespace f4m_1412a9090

// @f4 0x1412a90b0
// `anonymous namespace'::DeleteAndClear<PipboyHandler>   menucontrols.cpp:716
namespace f4m_1412a90c0 {
// DeleteAndClear_6: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_1412a90c0 {
public:
    virtual ~Inner_1412a90c0();
};

struct Object_1412a90c0 {
    Inner_1412a90c0* object;  // 00

    void DeleteAndClear_6();
};

void Object_1412a90c0::DeleteAndClear_6()
{
    delete object;
    object = 0;
}
}   // namespace f4m_1412a90c0

// @f4 0x1412a90e0
// `anonymous namespace'::DeleteAndClear<QuickSaveLoadHandler>   menucontrols.cpp:716
namespace f4m_1412a90f0 {
// DeleteAndClear_7: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_1412a90f0 {
public:
    virtual ~Inner_1412a90f0();
};

struct Object_1412a90f0 {
    Inner_1412a90f0* object;  // 00

    void DeleteAndClear_7();
};

void Object_1412a90f0::DeleteAndClear_7()
{
    delete object;
    object = 0;
}
}   // namespace f4m_1412a90f0

// @f4 0x1412a9110
// `anonymous namespace'::DeleteAndClear<ScreenshotHandler>   menucontrols.cpp:716
namespace f4m_1412a9120 {
// DeleteAndClear_8: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class Inner_1412a9120 {
public:
    virtual ~Inner_1412a9120();
};

struct Object_1412a9120 {
    Inner_1412a9120* object;  // 00

    void DeleteAndClear_8();
};

void Object_1412a9120::DeleteAndClear_8()
{
    delete object;
    object = 0;
}
}   // namespace f4m_1412a9120

// @f4 0x1412a9900
// PipboyHandler::PipboyHandler   menucontrols.cpp:413
namespace f4m_1412a9910 {
// PipboyHandler vtable.  src: RTTI (class key)
extern "C" char DAT_142d8bb58[];
// Initialises the handler sub-object at +0x18.  src: reasoned name
extern "C" void BSTValueEventSink_ctor(void* sub);

// Pipboy handler object.  src: RTTI
struct PipboyHandler {
    char** vtbl;        // +0
    uint8_t field8;     // +8
    char pad009[7];
    uint8_t field10;    // +0x10
    uint8_t field11;    // +0x11
    char pad012[6];
    char member18[1];   // +0x18
};

// Constructs a Pipboy handler.  src: reasoned name
PipboyHandler* PipboyHandler_ctor(PipboyHandler* self)
{
    self->field8 = 1;
    self->field10 = 0;
    self->field11 = 0;
    self->vtbl = (char**)DAT_142d8bb58;
    BSTValueEventSink_ctor(self->member18);
    return self;
}
}   // namespace f4m_1412a9910

// @f4 0x1412a9bf0
// CameraZoomHandler::~CameraZoomHandler
namespace f4m_1412a9c00 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

struct SharedHandler;

int BSInputEnableLayer_DecRef(SharedHandler* handler) throw();

// Receiver of input events.  src: RTTI
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser() {}

    uint8_t pad08[0x10];
};

// Input user that shares a handler; the last release frees it.
class SharedHandlerInputUser : public BSInputEventUser
{
public:
    void CameraZoomHandler_dtor();

    SharedHandler* handler;  // 0x18
};

// Destructor: releases the shared handler.
void SharedHandlerInputUser::CameraZoomHandler_dtor()
{
    SharedHandler* held = handler;
    if (held && BSInputEnableLayer_DecRef(held) == 0)
        GameHeapFree(held);
    this->BSInputEventUser::~BSInputEventUser();
}
}   // namespace f4m_1412a9c00

// @f4 0x1412a9cb0
// PipboyHandler::~PipboyHandler
namespace f4m_1412a9cc0 {
class BlockPipboyOpeningEvent { public: uint8_t value; };

// src: RTTI (??_7?$BSTEventSink@...@@6B@)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() throw() {}
    virtual int ProcessEvent(const Event* event, void* source);
};

void BSTEventSource_UnregisterSink(void* source, void* sink) throw();

struct ValueEventSourceSingleton {
    void* pad00[2];
    char source[1];     // BSTEventSource<...> at +0x10
};

extern ValueEventSourceSingleton* DAT_145a65b40;

inline void UnregisterValueSink(BSTEventSink<BlockPipboyOpeningEvent>* sink) {
    if (DAT_145a65b40)
        BSTEventSource_UnregisterSink(DAT_145a65b40->source, sink);
}

// src: RTTI (??_7?$BSTValueEventSink@...@@6B@)
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    struct Optional {
        Event value;
        bool hasValue;
        ~Optional() throw() {
            if (hasValue)
                hasValue = false;
        }
    };

    virtual ~BSTValueEventSink() throw() { UnregisterValueSink(this); }
    virtual int ProcessEvent(const Event* event, void* source);

    Optional value;
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser() throw() {}
    void* inputState;
};

class __declspec(novtable) PipboyOpeningUser_FUN_1412a9cc0 : public BSInputEventUser {
public:
    ~PipboyOpeningUser_FUN_1412a9cc0() throw();
    void* pad10;
    BSTValueEventSink<BlockPipboyOpeningEvent> sink;    // 0x18
};

PipboyOpeningUser_FUN_1412a9cc0::~PipboyOpeningUser_FUN_1412a9cc0() throw() {
}
}   // namespace f4m_1412a9cc0

// @f4 0x1412a9f50
// CameraZoomHandler::`scalar deleting destructor'
namespace f4m_1412a9f60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void CameraZoomHandler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CameraZoomHandler_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CameraZoomHandler_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1412a9f60

// @f4 0x1412a9fb0
// ClickHandler::`scalar deleting destructor'
namespace f4m_1412a9fc0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSInputEventUser, vtable slot 0 is its scalar deleting destructor)
class BSInputEventUser
{
public:
	virtual ~BSInputEventUser() {}

	void* ClickHandler_scalar_deleting_destructor(unsigned int flags);
};

void* BSInputEventUser::ClickHandler_scalar_deleting_destructor(unsigned int flags)
{
	this->BSInputEventUser::~BSInputEventUser();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412a9fc0

// @f4 0x1412aa000
// DisconnectHandler::`scalar deleting destructor'
namespace f4m_1412aa010 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSInputEventUser, vtable slot 0 is its scalar deleting destructor)
class BSInputEventUser
{
public:
	virtual ~BSInputEventUser() {}

	void* DisconnectHandler_scalar_deleting_destructor(unsigned int flags);
};

void* BSInputEventUser::DisconnectHandler_scalar_deleting_destructor(unsigned int flags)
{
	this->BSInputEventUser::~BSInputEventUser();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412aa010

// @f4 0x1412aa050
// GFxConvertHandler::`scalar deleting destructor'
namespace f4m_1412aa060 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSInputEventUser, vtable slot 0 is its scalar deleting destructor)
class BSInputEventUser
{
public:
	virtual ~BSInputEventUser() {}

	void* GFxConvertHandler_scalar_deleting_destructor(unsigned int flags);
};

void* BSInputEventUser::GFxConvertHandler_scalar_deleting_destructor(unsigned int flags)
{
	this->BSInputEventUser::~BSInputEventUser();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412aa060

// @f4 0x1412aa0a0
// MenuOpenHandler::`scalar deleting destructor'
namespace f4m_1412aa0b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSInputEventUser, vtable slot 0 is its scalar deleting destructor)
class BSInputEventUser
{
public:
	virtual ~BSInputEventUser() {}

	void* MenuOpenHandler_scalar_deleting_destructor(unsigned int flags);
};

void* BSInputEventUser::MenuOpenHandler_scalar_deleting_destructor(unsigned int flags)
{
	this->BSInputEventUser::~BSInputEventUser();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412aa0b0

// @f4 0x1412aa0f0
// PipboyHandler::`scalar deleting destructor'
namespace f4m_1412aa100 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x1];
    unsigned char m21; // +0x21
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern Object2* DAT_145a65b40;
extern int DAT_1438cce00;
extern unsigned char DAT_142c5fba8[];
extern unsigned char DAT_142d8bb28[];
extern unsigned char DAT_142d8bb40[];
extern unsigned char DAT_1438cc980[];
void* BSTEventSource_UnregisterSink(void*, void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PipboyHandler_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m18 = DAT_142d8bb40;
    if (DAT_145a65b40 != 0)
    {
        BSTEventSource_UnregisterSink(&DAT_145a65b40->m10, &apArg1->m18);
    }
    if (apArg1->m21 != 0)
    {
        apArg1->m21 = 0;
    }
    apArg1->m18 = DAT_142d8bb28;
    apArg1->m0 = DAT_142c5fba8;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1412aa100

// @f4 0x1412aa190
// QuickSaveLoadHandler::`scalar deleting destructor'
namespace f4m_1412aa1a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSInputEventUser, vtable slot 0 is its scalar deleting destructor)
class BSInputEventUser
{
public:
	virtual ~BSInputEventUser() {}

	void* QuickSaveLoadHandler_scalar_deleting_destructor(unsigned int flags);
};

void* BSInputEventUser::QuickSaveLoadHandler_scalar_deleting_destructor(unsigned int flags)
{
	this->BSInputEventUser::~BSInputEventUser();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412aa1a0

// @f4 0x1412aa1e0
// ScreenshotHandler::`scalar deleting destructor'
namespace f4m_1412aa1f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSInputEventUser, vtable slot 0 is its scalar deleting destructor)
class BSInputEventUser
{
public:
	virtual ~BSInputEventUser() {}

	void* ScreenshotHandler_scalar_deleting_destructor(unsigned int flags);
};

void* BSInputEventUser::ScreenshotHandler_scalar_deleting_destructor(unsigned int flags)
{
	this->BSInputEventUser::~BSInputEventUser();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412aa1f0

// @f4 0x1412aa9a0
// DisconnectHandler::HandleEvent   menucontrols.cpp:318
namespace f4m_1412aa9b0 {
extern "C" void UI_UpdateControllerType(void* self);
extern "C" void UIUtils_UpdateGamepadDependentButtonCodes(uint8_t value);
extern "C" void* DAT_1458d0898;
extern "C" void* DAT_1459da210;

extern "C" void DisconnectHandler_HandleEvent(void* unused, uint8_t* obj)
{
    UI_UpdateControllerType(DAT_1458d0898);
    uint8_t value = obj[0x28];
    UIUtils_UpdateGamepadDependentButtonCodes(value);
    uint8_t* target = reinterpret_cast<uint8_t*>(DAT_1459da210);
    target[0x141] = value;
    *reinterpret_cast<uint32_t*>(obj + 0x24) = 1;
}
}   // namespace f4m_1412aa9b0

// @f4 0x1412aaf40
// GFxConvertHandler::HandleEvent   menucontrols.cpp:141
namespace f4m_1412aaf50 {
class BSFixedString;

namespace Scaleform {
namespace GFx {
class Event {};
class CharEvent : public Event {};
}
}

namespace InterfaceStrings {
const BSFixedString& QTopMenu();
}

class BSUIScaleformData {
public:
    static void SendUIScaleformEvent(const BSFixedString& menuName, Scaleform::GFx::Event* event);
};

class BSGFxEventBuffer {
public:
    Scaleform::GFx::CharEvent* GetCharEvent(unsigned long charCode, unsigned char flags);
};

class InputEvent {
public:
    void* vtable;
    uint32_t deviceType;
    uint32_t eventType;
    InputEvent* next;
    uint64_t reserved18;
    uint32_t reserved20;
    mutable uint32_t handled;
};

class CharacterEvent : public InputEvent {
public:
    unsigned int uiChar;
};

struct GFxConvertHandler {
    virtual void HandleEvent(const CharacterEvent* apEvent);
};

extern __declspec(thread) int32_t etMemContextS;
extern BSGFxEventBuffer* DAT_145aa46f8;

struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context) {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() {
        etMemContextS = previous;
    }
};

// src: PC_PDB_2019 0x1412aaf50
void GFxConvertHandler::HandleEvent(const CharacterEvent* apEvent) {
    AllocationContextScope scope;
    scope.Enter(0x42);
    Scaleform::GFx::CharEvent* charEvent = DAT_145aa46f8->GetCharEvent(apEvent->uiChar, 0);
    if (charEvent) {
        BSUIScaleformData::SendUIScaleformEvent(InterfaceStrings::QTopMenu(), charEvent);
    }
    apEvent->handled = 1;
    scope.Leave();
}
}   // namespace f4m_1412aaf50

// @f4 0x1412aafd0
// GFxConvertHandler::HandleEvent   menucontrols.cpp:173
namespace f4m_1412aafe0 {
// src: PC_PDB_2019 0x1412aafe0

class BSFixedString {
public:
    BSFixedString(char const* apText) throw();
    void* data;
};

namespace Scaleform {
    enum PadKeyCode { kPadKeyCode_LeftStick = 0xff1a };
    namespace GFx {
        class Event {};
        class GamePadAnalogEvent : public Event {};
    }
}

class BSGFxEventBuffer {
public:
    Scaleform::GFx::GamePadAnalogEvent* GetGamePadAnalogEvent(Scaleform::PadKeyCode aKey, float aX, float aY);
};

namespace InterfaceStrings {
    BSFixedString const& QTopMenu();
}

class BSUIScaleformData {
public:
    static void SendUIScaleformEvent(BSFixedString const& aName, Scaleform::GFx::Event* apEvent);
};

enum DIRECTION_VAL {
    kDirection_None = 0,
    kDirection_Left = 1,
    kDirection_Right = 2
};

class ThumbstickEvent {
public:
    virtual ~ThumbstickEvent();
    virtual void unk08() = 0;
    virtual BSFixedString* GetName() const = 0;
    unsigned char pad08[0x1c];
    mutable unsigned int handled;
    unsigned char pad28[8];
    unsigned int key;
    unsigned int pad34;
    float fXValue;
    float fYValue;
    DIRECTION_VAL ePrevDir;
    DIRECTION_VAL eCurrDir;
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    unsigned char pad08[8];
};

class GFxConvertHandler : public BSInputEventUser {
public:
    virtual void HandleEvent(ThumbstickEvent const* apEvent);
    void HandleDirectionalEvent(DIRECTION_VAL aDir, bool abFlag);
};

extern "C" {
    extern __declspec(thread) unsigned int etMemContextS;
    extern BSGFxEventBuffer* DAT_145aa46f8;
    extern BSFixedString DAT_145a671a8;
    extern unsigned int DAT_145a671b0;
    extern void QLeftStick_2_destroy_LeftStickStr();
    extern int atexit(void (*apFn)());
}

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

void GFxConvertHandler::HandleEvent(ThumbstickEvent const* apEvent)
{
    struct Saved { unsigned int v; } saved;
    saved.v = etMemContextS;
    etMemContextS = 0x42;

    float fx = apEvent->fXValue;
    float fy = apEvent->fYValue;
    unsigned int code = (apEvent->key == 0xb);
    Scaleform::GFx::GamePadAnalogEvent* analog =
        DAT_145aa46f8->GetGamePadAnalogEvent(Scaleform::PadKeyCode(code + 0xff1a),
                                             fx, fy);
    if (analog)
        BSUIScaleformData::SendUIScaleformEvent(InterfaceStrings::QTopMenu(), analog);

    if ((DAT_145a671b0 & 1) == 0)
    {
        DAT_145a671b0 |= 1;
        new (&DAT_145a671a8) BSFixedString("LeftStick");
        atexit(&QLeftStick_2_destroy_LeftStickStr);
    }

    if (apEvent->GetName()->data == DAT_145a671a8.data)
    {
        HandleDirectionalEvent((apEvent->ePrevDir == 0 || apEvent->eCurrDir != 0) ? kDirection_None : apEvent->ePrevDir, false);
        HandleDirectionalEvent((apEvent->ePrevDir != 0 || apEvent->eCurrDir == 0) ? kDirection_None : apEvent->eCurrDir, true);
    }

    apEvent->handled = 1;
    etMemContextS = saved.v;
}
}   // namespace f4m_1412aafe0

// @f4 0x1412ab8b0
// PipboyHandler::IsValidPipboyOpenEvent   menucontrols.cpp:417
namespace f4m_1412ab8c0 {
extern const char DAT_142d16ecc[];     // "Pipboy"
extern const char DAT_142d22ae0[];     // "QuickStats"
extern unsigned __int64 DAT_145a67390; // PipboyStr.pData
extern unsigned DAT_145a67398;         // PipboyStr init guard
extern unsigned __int64 DAT_145a68310; // QuickStatsStr.pData
extern unsigned DAT_145a68318;         // QuickStatsStr init guard

extern "C" {
    // src: PDB 1.10.155 BSFixedString::BSFixedString
    void BSFixedString_ctor(unsigned __int64* str, const char* text);
    // Register a cleanup callback to run at process exit.
    int atexit_f(void (*cleanup)());
    // src: PDB 1.10.155 dynamic atexit destructors
    void QPipboy_2_destroy_PipboyStr();
    void QQuickStats_2_destroy_QuickStatsStr();
    // src: PDB 1.10.155 UserEvents::QQuick* accessors
    unsigned __int64* UserEvents_QQuickInventory();
    unsigned __int64* UserEvents_QQuickData();
    unsigned __int64* UserEvents_QQuickMap();
    unsigned __int64* UserEvents_QQuickRadio();
}

// src: PDB 1.10.155 PipboyHandler::IsValidPipboyOpenEvent
bool IsValidPipboyOpenEvent(void* thisPtr, const unsigned __int64* arEventName)
{
    int guard = DAT_145a67398;
    if ((guard & 1) == 0)
    {
        DAT_145a67398 = guard | 1;
        BSFixedString_ctor(&DAT_145a67390, DAT_142d16ecc);
        atexit_f(QPipboy_2_destroy_PipboyStr);
    }
    if (*arEventName != DAT_145a67390)
    {
        int guard2 = DAT_145a68318;
        if ((guard2 & 1) == 0)
        {
            DAT_145a68318 = guard2 | 1;
            BSFixedString_ctor(&DAT_145a68310, DAT_142d22ae0);
            atexit_f(QQuickStats_2_destroy_QuickStatsStr);
        }
        if (*arEventName != DAT_145a68310)
        {
            if (*arEventName != *UserEvents_QQuickInventory())
            {
                if (*arEventName != *UserEvents_QQuickData())
                {
                    if (*arEventName != *UserEvents_QQuickMap())
                    {
                        if (*arEventName != *UserEvents_QQuickRadio())
                            return false;
                    }
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1412ab8c0

// @f4 0x1412ac140
// UserEvents::QCameraPath   usereventdefines.h:106
namespace f4m_1412ac150 {
extern int DAT_145adc238;
extern unsigned char DAT_145adc230[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QCameraPath_2_destroy_CameraPathStr();

void* UserEvents_QCameraPath()
{
    if ((DAT_145adc238 & 1) == 0)
    {
        DAT_145adc238 = DAT_145adc238 | 1;
        BSFixedString_ctor(DAT_145adc230, "CameraPath");
        atexit_f(QCameraPath_2_destroy_CameraPathStr);
    }
    return DAT_145adc230;
}
}   // namespace f4m_1412ac150

// @f4 0x1412ac1c0
// UserEvents::QConsole   usereventdefines.h:112
namespace f4m_1412ac1d0 {
extern int DAT_145adc248;
extern unsigned char DAT_145adc240[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QConsole_2_destroy_ConsoleStr();

void* UserEvents_QConsole()
{
    if ((DAT_145adc248 & 1) == 0)
    {
        DAT_145adc248 = DAT_145adc248 | 1;
        BSFixedString_ctor(DAT_145adc240, "Console");
        atexit_f(QConsole_2_destroy_ConsoleStr);
    }
    return DAT_145adc240;
}
}   // namespace f4m_1412ac1d0

// @f4 0x1412ac220
// UserEvents::QConsoleToggles   usereventdefines.h:115
namespace f4m_1412ac230 {
extern int DAT_145adc258;
extern unsigned char DAT_145adc250[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QConsoleToggles_2_destroy_ConsoleTogglesStr();

void* UserEvents_QConsoleToggles()
{
    if ((DAT_145adc258 & 1) == 0)
    {
        DAT_145adc258 = DAT_145adc258 | 1;
        BSFixedString_ctor(DAT_145adc250, "ConsoleToggles");
        atexit_f(QConsoleToggles_2_destroy_ConsoleTogglesStr);
    }
    return DAT_145adc250;
}
}   // namespace f4m_1412ac230

// @f4 0x1412ac2f0
// UserEvents::QLand   usereventdefines.h:126
namespace f4m_1412ac300 {
extern int DAT_145adc268;
extern unsigned char DAT_145adc260[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QLand_2_destroy_LandStr();

void* UserEvents_QLand()
{
    if ((DAT_145adc268 & 1) == 0)
    {
        DAT_145adc268 = DAT_145adc268 | 1;
        BSFixedString_ctor(DAT_145adc260, "Land");
        atexit_f(QLand_2_destroy_LandStr);
    }
    return DAT_145adc260;
}
}   // namespace f4m_1412ac300

// @f4 0x1412ac360
// UserEvents::QPageDown   usereventdefines.h:146
namespace f4m_1412ac370 {
extern int DAT_145adc278;
extern unsigned char DAT_145adc270[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QPageDown_2_destroy_PageDownStr();

void* UserEvents_QPageDown()
{
    if ((DAT_145adc278 & 1) == 0)
    {
        DAT_145adc278 = DAT_145adc278 | 1;
        BSFixedString_ctor(DAT_145adc270, "PageDown");
        atexit_f(QPageDown_2_destroy_PageDownStr);
    }
    return DAT_145adc270;
}
}   // namespace f4m_1412ac370

// @f4 0x1412ac3c0
// UserEvents::QPageUp   usereventdefines.h:147
namespace f4m_1412ac3d0 {
extern int DAT_145adc288;
extern unsigned char DAT_145adc280[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QPageUp_2_destroy_PageUpStr();

void* UserEvents_QPageUp()
{
    if ((DAT_145adc288 & 1) == 0)
    {
        DAT_145adc288 = DAT_145adc288 | 1;
        BSFixedString_ctor(DAT_145adc280, "PageUp");
        atexit_f(QPageUp_2_destroy_PageUpStr);
    }
    return DAT_145adc280;
}
}   // namespace f4m_1412ac3d0

// @f4 0x1412ac420
// UserEvents::QPause   usereventdefines.h:148
namespace f4m_1412ac430 {
extern int DAT_145adc298;
extern unsigned char DAT_145adc290[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QPause_2_destroy_PauseStr();

void* UserEvents_QPause()
{
    if ((DAT_145adc298 & 1) == 0)
    {
        DAT_145adc298 = DAT_145adc298 | 1;
        BSFixedString_ctor(DAT_145adc290, "Pause");
        atexit_f(QPause_2_destroy_PauseStr);
    }
    return DAT_145adc290;
}
}   // namespace f4m_1412ac430

// @f4 0x1412ac490
// UserEvents::QQuickload   usereventdefines.h:183
namespace f4m_1412ac4a0 {
extern int DAT_145adc2a8;
extern unsigned char DAT_145adc2a0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuickload_2_destroy_QuickloadStr();

void* UserEvents_QQuickload()
{
    if ((DAT_145adc2a8 & 1) == 0)
    {
        DAT_145adc2a8 = DAT_145adc2a8 | 1;
        BSFixedString_ctor(DAT_145adc2a0, "Quickload");
        atexit_f(QQuickload_2_destroy_QuickloadStr);
    }
    return DAT_145adc2a0;
}
}   // namespace f4m_1412ac4a0

// @f4 0x1412ac4f0
// UserEvents::QQuicksave   usereventdefines.h:186
namespace f4m_1412ac500 {
extern int DAT_145adc2b8;
extern unsigned char DAT_145adc2b0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QQuicksave_2_destroy_QuicksaveStr();

void* UserEvents_QQuicksave()
{
    if ((DAT_145adc2b8 & 1) == 0)
    {
        DAT_145adc2b8 = DAT_145adc2b8 | 1;
        BSFixedString_ctor(DAT_145adc2b0, "Quicksave");
        atexit_f(QQuicksave_2_destroy_QuicksaveStr);
    }
    return DAT_145adc2b0;
}
}   // namespace f4m_1412ac500

// @f4 0x1412ac550
// UserEvents::QScreenshot   usereventdefines.h:198
namespace f4m_1412ac560 {
extern int DAT_145adc2c8;
extern unsigned char DAT_145adc2c0[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QScreenshot_2_destroy_ScreenshotStr();

void* UserEvents_QScreenshot()
{
    if ((DAT_145adc2c8 & 1) == 0)
    {
        DAT_145adc2c8 = DAT_145adc2c8 | 1;
        BSFixedString_ctor(DAT_145adc2c0, "Screenshot");
        atexit_f(QScreenshot_2_destroy_ScreenshotStr);
    }
    return DAT_145adc2c0;
}
}   // namespace f4m_1412ac560

// @f4 0x1412ac840
// CameraZoomHandler::ShouldHandleEvent   menucontrols.cpp:386
namespace f4m_1412ac850 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual Object2* vf2();
};

struct Object2
{
    void* m0; // +0x0
};

extern int DAT_145a673a8;
extern int DAT_145a673b8;
extern void* DAT_145a673a0;
extern void* DAT_145a673b0;
void* BSFixedString_ctor(void*, const char*);
void* atexit_f(void (*)());
void QZoomIn_2_destroy_ZoomInStr();
void QZoomOut_2_destroy_ZoomOutStr();

bool CameraZoomHandler_ShouldHandleEvent(void* apArg1, Object* apArg2)
{
    if ((DAT_145a673a8 & 1) == 0)
    {
        DAT_145a673a8 = DAT_145a673a8 | 1;
        BSFixedString_ctor(&DAT_145a673a0, "ZoomIn");
        atexit_f(QZoomIn_2_destroy_ZoomInStr);
    }
    Object2* result3 = (Object2*)apArg2->vf2();
    if ((void*)result3->m0 != (void*)DAT_145a673a0)
    {
        if ((DAT_145a673b8 & 1) == 0)
        {
            DAT_145a673b8 = DAT_145a673b8 | 1;
            BSFixedString_ctor(&DAT_145a673b0, "ZoomOut");
            atexit_f(QZoomOut_2_destroy_ZoomOutStr);
        }
        Object2* result6 = (Object2*)apArg2->vf2();
        if ((void*)result6->m0 != (void*)DAT_145a673b0)
        {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1412ac850

// @f4 0x1412ac8f0
// ClickHandler::ShouldHandleEvent   menucontrols.cpp:348
namespace f4m_1412ac900 {
void BSFixedString_ctor(char**, const char*);
void atexit_f(char*);
extern char QClick_2_destroy_ClickStr[];
extern char* DAT_145a69000;
extern uint32_t DAT_145a69008;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ClickHandler_ShouldHandleEvent(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_145a69008;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        DAT_145a69008 = value2;
        BSFixedString_ctor(&DAT_145a69000, "Click");
        atexit_f(QClick_2_destroy_ClickStr);
    }
    char* value6 = *reinterpret_cast<char**>(arg1);
    char* result7 = (*reinterpret_cast<char* (***)(char*)>(arg1))[2](arg1);
    char* value8 = DAT_145a69000;
    char* value9 = *reinterpret_cast<char**>(result7);
    bool value10 = value9 == value8;
    return value10;
}
}   // namespace f4m_1412ac900

// @f4 0x1412ac950
// DisconnectHandler::ShouldHandleEvent   menucontrols.cpp:313
namespace f4m_1412ac960 {
struct Other_1412ac960
{
    uint8_t unk00[0x10];
    uint32_t state; // 0x10
};

struct Object_1412ac960
{
    bool DisconnectHandler_ShouldHandleEvent(const Other_1412ac960* other) const;
};

// Whether the other object is in state 5.
bool Object_1412ac960::DisconnectHandler_ShouldHandleEvent(const Other_1412ac960* other) const
{
    return other->state == 5;
}
}   // namespace f4m_1412ac960

// @f4 0x1412ac960
// GFxConvertHandler::ShouldHandleEvent   menucontrols.cpp:135
namespace f4m_1412ac970 {
struct Arg1;
struct Type_1459da210;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

struct Type_1459da210
{
	char pad00[0x140];
	unsigned char u140;
};

extern Type_1459da210* DAT_1459da210;

unsigned char GFxConvertHandler_ShouldHandleEvent(void*, Arg1* apArg1)
{
	unsigned int v0 = apArg1->u10;
	Type_1459da210* v1 = DAT_1459da210;
	if (v0 != 3 || DAT_1459da210->u140 <= 0)
	{
	if ((v0 & 0xfffffffb))
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace f4m_1412ac970

// @f4 0x1412ac990
// MenuOpenHandler::ShouldHandleEvent   menucontrols.cpp:555
namespace f4m_1412ac9a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual Object2* vf2();
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    void* m0; // +0x0
};

extern int DAT_145adc238;
extern int DAT_145adc298;
extern void* DAT_145adc230;
extern void* DAT_145adc290;
Object5* UserEvents_QVATS(void*);
Object3* UserEvents_QConsole(void*);
Object4* UserEvents_QConsoleToggles(void*);
void* BSFixedString_ctor(void*, const char*);
void* atexit_f(void (*)());
void QCameraPath_2_destroy_CameraPathStr();
void QPause_2_destroy_PauseStr();

bool MenuOpenHandler_ShouldHandleEvent(void* apArg1, Object* apArg2)
{
    if ((DAT_145adc238 & 1) == 0)
    {
        DAT_145adc238 = DAT_145adc238 | 1;
        BSFixedString_ctor(&DAT_145adc230, "CameraPath");
        atexit_f(QCameraPath_2_destroy_CameraPathStr);
    }
    Object2* result3 = (Object2*)apArg2->vf2();
    if ((void*)result3->m0 != (void*)DAT_145adc230)
    {
        if ((DAT_145adc298 & 1) == 0)
        {
            DAT_145adc298 = DAT_145adc298 | 1;
            BSFixedString_ctor(&DAT_145adc290, "Pause");
            atexit_f(QPause_2_destroy_PauseStr);
        }
        Object2* result6 = (Object2*)apArg2->vf2();
        if ((void*)result6->m0 != (void*)DAT_145adc290)
        {
            Object3* result7 = (Object3*)UserEvents_QConsole(DAT_145adc290);
            Object2* result8 = (Object2*)apArg2->vf2();
            Object5* value14 = (Object5*)result7;
            if ((void*)result8->m0 != (void*)result7->m0)
            {
                Object4* result9 = (Object4*)UserEvents_QConsoleToggles(result7->m0);
                Object2* result10 = (Object2*)apArg2->vf2();
                Object5* value13 = (Object5*)result9;
                if ((void*)result10->m0 != (void*)result9->m0)
                {
                    Object5* result11 = (Object5*)UserEvents_QVATS(result9->m0);
                    Object2* result12 = (Object2*)apArg2->vf2();
                    if ((void*)result12->m0 != (void*)result11->m0)
                    {
                        return false;
                    }
                    value13 = result11;
                }
                value14 = value13;
            }
        }
    }
    return true;
}
}   // namespace f4m_1412ac9a0

// @f4 0x1412acaa0
// PipboyHandler::ShouldHandleEvent   menucontrols.cpp:424
namespace f4m_1412acab0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual __int64 s2();
};

extern unsigned char DAT_1458ceb28[];
extern unsigned char DAT_1458d0898[];
extern unsigned char DAT_1459d9dd0[];
extern unsigned char pPlayer[];
bool PipboyManager_QPipboyActive(__int64);
unsigned char PlayerCamera_QCameraEquals(__int64, int);
unsigned char PipboyHandler_IsValidPipboyOpenEvent(__int64, __int64);
bool UI_GetMenuOpen(__int64, __int64);
__int64 InterfaceStrings_QVATSMenu();

bool PipboyHandler_ShouldHandleEvent(__int64 a0, __int64 a1)
{
    struct { __int64 rz_v; } v1002;
    __int64 v1003;
    __int64 v1004;
    unsigned int v1005;
    unsigned int v1006;
    unsigned int v1007;
    unsigned int v1008;
    unsigned char v1009;
    unsigned int v1010;
    unsigned int v1011;
    unsigned int v1012;
    unsigned int v1013;
    unsigned char v1014;
    __int64 v1015;
    __int64 v1016;
    __int64 v1021;
    __int64 v1030;
    __int64 v1031;
    unsigned char v1036;
    __int64 v1045;
    unsigned char v1050;
    __int64 v1059;
    __int64 v1064;
    __int64 v1073;
    __int64 v1074;
    unsigned char v1079;
    __int64 v1088;
    __int64 v1089;
    unsigned int v1090;
    unsigned char v1095;
    unsigned char v1104;
    unsigned char v1106;
    unsigned int t4;
    v1002.rz_v = (__int64)((__int64)(*(__int64*)pPlayer));
    v1003 = (__int64)((__int64)(a1));
    v1004 = (__int64)((__int64)(a0));
    if (v1002.rz_v != (__int64)0) {
        v1005 = (unsigned int)(*(int*)((char*)(v1002.rz_v) + 304));
        v1006 = (unsigned int)(v1005 >> (unsigned char)17);
        v1007 = (unsigned int)(v1006 & (unsigned int)15);
        v1008 = (unsigned int)(v1007 - (unsigned int)1);
        if (v1008 <= (unsigned int)1) {
            v1009 = (unsigned char)((unsigned char)1);
            goto L1412acae6;
        }
    }
    v1009 = (unsigned char)((unsigned char)0);
    L1412acae6:;
    if (v1002.rz_v != (__int64)0) {
        v1010 = (unsigned int)(*(int*)((char*)(v1002.rz_v) + 308));
        v1011 = (unsigned int)(v1010 >> (unsigned char)14);
        v1012 = (unsigned int)(v1011 & (unsigned int)15);
        v1013 = (unsigned int)(v1012 - (unsigned int)6);
        t4 = (unsigned int)(v1013 & (unsigned int)(-3));
        if (t4 == (unsigned int)0) {
            v1014 = (unsigned char)((unsigned char)1);
            goto L1412acb08;
        }
    }
    v1014 = (unsigned char)((unsigned char)0);
    L1412acb08:;
    if (v1009 == (unsigned char)0) {
        if (v1014 == (unsigned char)0) {
            v1015 = (__int64)(*(__int64*)((char*)(v1003)));
            v1016 = (__int64)(v1003);
            v1021 = (__int64)((vc0*)(v1016))->s2();
            v1030 = (__int64)(v1004);
            v1031 = (__int64)(v1021);
            v1036 = (unsigned char)PipboyHandler_IsValidPipboyOpenEvent((__int64)(v1030), (__int64)(v1031));
            if (v1036 != (unsigned char)0) {
                v1045 = (__int64)((__int64)(*(__int64*)DAT_1459d9dd0));
                if ((unsigned char)*(unsigned char*)((char*)(v1045) + 454) == (unsigned char)0) {
                    if ((unsigned char)*(unsigned char*)((char*)(v1045) + 455) == (unsigned char)0) {
                        if ((int)*(int*)((char*)(v1045) + 424) == (int)0) {
                            v1050 = (unsigned char)PipboyManager_QPipboyActive((__int64)(v1045));
                            if (v1050 == (unsigned char)0) {
                                v1059 = (__int64)((__int64)(*(__int64*)DAT_1458d0898));
                                v1064 = (__int64)InterfaceStrings_QVATSMenu();
                                v1073 = (__int64)(v1059);
                                v1074 = (__int64)(v1064);
                                v1079 = (unsigned char)UI_GetMenuOpen((__int64)(v1073), (__int64)(v1074));
                                if (v1079 == (unsigned char)0) {
                                    v1088 = (__int64)((__int64)(*(__int64*)DAT_1458d0898));
                                    if ((unsigned int)*(int*)((char*)(v1088) + 480) <= (unsigned int)0) {
                                        v1089 = (__int64)((__int64)(*(__int64*)DAT_1458ceb28));
                                        v1090 = (unsigned int)((int)12);
                                        v1095 = (unsigned char)PlayerCamera_QCameraEquals((__int64)(v1089), (int)((int)(v1090)));
                                        if (v1095 == (unsigned char)0) {
                                            v1104 = (unsigned char)((unsigned char)1);
                                            return ((unsigned char)(v1104)) != 0;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    v1106 = (unsigned char)((unsigned char)0);
    return ((unsigned char)(v1106)) != 0;
}
}   // namespace f4m_1412acab0

// @f4 0x1412acba0
// QuickSaveLoadHandler::ShouldHandleEvent   menucontrols.cpp:664
namespace f4m_1412acbb0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x1e0];
    unsigned int m1e0; // +0x1e0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual Object3* vf2();
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

extern Object* DAT_1458d0898;
extern int DAT_145adc2b8;
extern void* DAT_145adc2b0;
Object4* UserEvents_QQuickload(void*);
void* BSFixedString_ctor(void*, const char*);
void* atexit_f(void (*)());
void QQuicksave_2_destroy_QuicksaveStr();

bool QuickSaveLoadHandler_ShouldHandleEvent(void* apArg1, Object2* apArg2)
{
    if (DAT_1458d0898->m1e0 <= 0)
    {
        if ((DAT_145adc2b8 & 1) == 0)
        {
            DAT_145adc2b8 = DAT_145adc2b8 | 1;
            BSFixedString_ctor(&DAT_145adc2b0, "Quicksave");
            atexit_f(QQuicksave_2_destroy_QuicksaveStr);
        }
        Object3* result3 = (Object3*)apArg2->vf2();
        if ((void*)result3->m0 != (void*)DAT_145adc2b0)
        {
            Object4* result4 = (Object4*)UserEvents_QQuickload(DAT_145adc2b0);
            Object3* result5 = (Object3*)apArg2->vf2();
            if ((void*)result5->m0 != (void*)result4->m0)
            {
                return false;
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_1412acbb0

// @f4 0x1412acc40
// ScreenshotHandler::ShouldHandleEvent   menucontrols.cpp:640
namespace f4m_1412acc50 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual Object2* vf2();
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual unsigned char vf5();
};

extern int DAT_145adc2c8;
extern void* DAT_145adc2c0;
void* BSFixedString_ctor(void*, const char*);
Object3* BSGameStreamUtility_QInstance(void*);
void* atexit_f(void (*)());
void QScreenshot_2_destroy_ScreenshotStr();

bool ScreenshotHandler_ShouldHandleEvent(void* apArg1, Object* apArg2)
{
    if ((DAT_145adc2c8 & 1) == 0)
    {
        DAT_145adc2c8 = DAT_145adc2c8 | 1;
        BSFixedString_ctor(&DAT_145adc2c0, "Screenshot");
        atexit_f(QScreenshot_2_destroy_ScreenshotStr);
    }
    Object2* result3 = (Object2*)apArg2->vf2();
    if ((void*)result3->m0 == (void*)DAT_145adc2c0)
    {
        Object3* result4 = (Object3*)BSGameStreamUtility_QInstance(DAT_145adc2c0);
        unsigned char result5 = result4->vf5();
        if (result5 != 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1412acc50

// @f4 0x142ace400
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ace410 {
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
}   // namespace f4m_142ace410

// @f4 0x142ace430
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ace440 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ace440

// @f4 0x142ace440
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142ace450 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ace450()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142ace450

// @f4 0x142ace490
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ace4a0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ace4a0

// @f4 0x142ace4a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ace4b0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ace4b0

// @f4 0x142ace4b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142ace4c0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ace4c0

// @f4 0x142ace4c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ace4d0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ace4d0

// @f4 0x142ace4d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ace4e0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142ace4e0

// @f4 0x142ace4e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ace4f0 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142ace4f0

// @f4 0x142ace530
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ace540 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ace540

// @f4 0x142ace540
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ace550 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ace550

// @f4 0x142ace6b0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ace6c0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ace6c0

// @f4 0x142ace6d0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ace6e0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ace6e0

// @f4 0x142ace7d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ace7e0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ace7e0

// @f4 0x142ace7f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ace800 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ace800

// @f4 0x142ace810
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ace820 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adc224;
extern float DAT_145adc228;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adc224 = fBS2HkScaleSC_f;
	DAT_145adc228 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ace820

// @f4 0x142ace840
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ace850 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adc214;
extern float DAT_145adc218;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adc214 = fHk2BSScaleSC;
	DAT_145adc218 = fHk2BSScaleSC;
}
}   // namespace f4m_142ace850

// @f4 0x142bf4f10
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf4f20 {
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
void DestroyNiPtrArray_142bf4f20() {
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
}   // namespace f4m_142bf4f20

// @f4 0x142bf4f70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bf4f80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bf4f80

// @f4 0x142bf4f80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bf4f90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bf4f90

// @f4 0x142bf4f90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bf4fa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bf4fa0

// @f4 0x142bf4fa0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bf4fb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bf4fb0

// @f4 0x142bf4fb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bf4fc0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bf4fc0

// @f4 0x142bf4fc0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bf4fd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bf4fd0

// @f4 0x142bf4fd0
// `UserEvents::QCameraPath'::`2'::`dynamic atexit destructor for 'CameraPathStr''
namespace f4m_142bf4fe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc230;
void BSFixedString_dtor(void *object);

void QCameraPath_2_destroy_CameraPathStr() { BSFixedString_dtor(&DAT_145adc230); }
}   // namespace f4m_142bf4fe0

// @f4 0x142bf4fe0
// `UserEvents::QConsole'::`2'::`dynamic atexit destructor for 'ConsoleStr''
namespace f4m_142bf4ff0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc240;
void BSFixedString_dtor(void *object);

void QConsole_2_destroy_ConsoleStr() { BSFixedString_dtor(&DAT_145adc240); }
}   // namespace f4m_142bf4ff0

// @f4 0x142bf4ff0
// `UserEvents::QConsoleToggles'::`2'::`dynamic atexit destructor for 'ConsoleTogglesStr''
namespace f4m_142bf5000 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc250;
void BSFixedString_dtor(void *object);

void QConsoleToggles_2_destroy_ConsoleTogglesStr() { BSFixedString_dtor(&DAT_145adc250); }
}   // namespace f4m_142bf5000

// @f4 0x142bf5000
// `UserEvents::QLand'::`2'::`dynamic atexit destructor for 'LandStr''
namespace f4m_142bf5010 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc260;
void BSFixedString_dtor(void *object);

void QLand_2_destroy_LandStr() { BSFixedString_dtor(&DAT_145adc260); }
}   // namespace f4m_142bf5010

// @f4 0x142bf5010
// `UserEvents::QPageDown'::`2'::`dynamic atexit destructor for 'PageDownStr''
namespace f4m_142bf5020 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc270;
void BSFixedString_dtor(void *object);

void QPageDown_2_destroy_PageDownStr() { BSFixedString_dtor(&DAT_145adc270); }
}   // namespace f4m_142bf5020

// @f4 0x142bf5020
// `UserEvents::QPageUp'::`2'::`dynamic atexit destructor for 'PageUpStr''
namespace f4m_142bf5030 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc280;
void BSFixedString_dtor(void *object);

void QPageUp_2_destroy_PageUpStr() { BSFixedString_dtor(&DAT_145adc280); }
}   // namespace f4m_142bf5030

// @f4 0x142bf5030
// `UserEvents::QPause'::`2'::`dynamic atexit destructor for 'PauseStr''
namespace f4m_142bf5040 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc290;
void BSFixedString_dtor(void *object);

void QPause_2_destroy_PauseStr() { BSFixedString_dtor(&DAT_145adc290); }
}   // namespace f4m_142bf5040

// @f4 0x142bf5040
// `UserEvents::QQuickload'::`2'::`dynamic atexit destructor for 'QuickloadStr''
namespace f4m_142bf5050 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc2a0;
void BSFixedString_dtor(void *object);

void QQuickload_2_destroy_QuickloadStr() { BSFixedString_dtor(&DAT_145adc2a0); }
}   // namespace f4m_142bf5050

// @f4 0x142bf5050
// `UserEvents::QQuicksave'::`2'::`dynamic atexit destructor for 'QuicksaveStr''
namespace f4m_142bf5060 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc2b0;
void BSFixedString_dtor(void *object);

void QQuicksave_2_destroy_QuicksaveStr() { BSFixedString_dtor(&DAT_145adc2b0); }
}   // namespace f4m_142bf5060

// @f4 0x142bf5060
// `UserEvents::QScreenshot'::`2'::`dynamic atexit destructor for 'ScreenshotStr''
namespace f4m_142bf5070 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145adc2c0;
void BSFixedString_dtor(void *object);

void QScreenshot_2_destroy_ScreenshotStr() { BSFixedString_dtor(&DAT_145adc2c0); }
}   // namespace f4m_142bf5070

// @f4 0x142bf5070
// `<lambda_d145360e10301832dca671df64083795>::operator()'::`5'::`dynamic atexit destructor for 'blockPipboy''
namespace f4m_142bf5080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char blockPipboy_f;
void BSFixedString_dtor(void *object);

void operator_5_destroy_blockPipboy_2() { BSFixedString_dtor(&blockPipboy_f); }
}   // namespace f4m_142bf5080
