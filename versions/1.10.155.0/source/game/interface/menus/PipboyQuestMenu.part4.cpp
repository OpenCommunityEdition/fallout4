#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140b99560
// PipboyQuestMenu::UpdateData   pipboyquestmenu.cpp:44
namespace f4m_140b99570 {
struct PipboyQuestMenu;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct PipboyQuestMenu
{
    uint8_t pad0[0x8];
    Object2* m8;
};

struct Object2
{
    void* m0;
    volatile uint32_t m8;
    int8_t padc[0x4];
    void* m10;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object4
{
    char pad0[0x5a0];
    Object5* m5a0;
};

struct Object5
{
    uint8_t pad0[0x18];
    void* m18;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

struct StackObj40
{
    Object3* m0;
    volatile uint32_t m8;
    uint8_t padc[0x4];
    void* m10;
};

extern char DAT_142d234c0;
extern void* DAT_1458d0af0;
void* lambda_28924bb7_op_call(void*, void*);
unsigned int PipboyArray_GetSize(void*);
void* Value_ObjectInterface_GetMember(void*, void*, const char*, void*, unsigned char);
void* Value_ObjectInterface_ObjectRelease(void*, void*, void*) throw();
void* Value_ObjectInterface_RemoveElements(void*, void*, int, int);

void PipboyQuestMenu_UpdateData(PipboyQuestMenu* apThis)
{
    StackObj40 tmp;
    void* tmp2;
    StackObj30 tmp3;
    Object2* value = apThis->m8;
    tmp.m0 = 0;
    tmp.m8 = 0;
    Value_ObjectInterface_GetMember(value->m0, value->m10, &DAT_142d234c0, &tmp, (unsigned char)((value->m8 & 0x8f) == 0xau));
    uint32_t value11 = 0;
    if ((0x8f & tmp.m8) == 9)
    {
        tmp2 = tmp.m0->m8;
        Value_ObjectInterface_RemoveElements(tmp.m0, tmp.m10, 0, -1);
        Object4* value5 = (Object4*)DAT_1458d0af0;
        Object5* obj = value5->m5a0;
        tmp3.m0 = &tmp2;
        tmp3.m8 = &tmp;
        uint32_t value10 = 0;
        if ((PipboyArray_GetSize(obj)) != 0)
        {
            int cur = 0;
            int result5;
            do
            {
                auto t1 = (void**)value5->m5a0->m18;
                lambda_28924bb7_op_call(&tmp3, (t1)[(unsigned int)cur]);
                result5 = PipboyArray_GetSize(value5->m5a0);
                cur = 1 + cur;
            } while (((unsigned int)(cur)) < (unsigned int)result5);
            value10 = (uint32_t)cur;
            value11 = value10;
        }
    }
    uint32_t flags = tmp.m8;
    if (0 != (((uint8_t)(flags >> 6) & 1)))
    {
        Value_ObjectInterface_ObjectRelease(tmp.m0, &tmp, tmp.m10);
    }
}
}   // namespace f4m_140b99570

// @f4 0x140b99670
// PipboyQuestMenu::PopulateObjectivesData   pipboyquestmenu.cpp:102
namespace f4m_140b99680 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint32_t m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x4f0];
    unsigned char m4f0; // +0x4f0
};

struct Object5
{
    void* m0; // +0x0
    uint32_t m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Locals
{
    uint32_t formID; // +0x0
    uint8_t pad0[0x4];
    uint32_t instance; // +0x8
    uint8_t pad1[0x4];
    void* oredText; // +0x10
    uint32_t textCount; // +0x18
    uint8_t pad2[0x4];
    void* tempValue; // +0x20
    uint32_t tempFlags; // +0x28
    uint8_t pad3[0x4];
    uint64_t tempData; // +0x30
    uint8_t pad4[0x8];
    void* objectiveData; // +0x40
    void* args[7]; // +0x48
};

extern Object4* DAT_1458d0af0;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PipboyQuestData_ForEachQuest(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void* Value_ObjectInterface_GetMember(void*, void*, const char*, void*, unsigned char);
void Value_ObjectInterface_Invoke(void*, void*, void*, const char*, void*, int64_t, uint8_t);
void* Value_ObjectInterface_ObjectRelease(void*, void*, void*);
void* Value_ObjectInterface_RemoveElements(void*, void*, int, int);

void PipboyQuestMenu_PopulateObjectivesData(void* apThis, Object2* arObjectiveArray, Object* arSelectedQuest, Object5* arQuestMenu)
{
    uint32_t questFlags = arSelectedQuest->m8 & 0x8f;
    if ((uint32_t)(questFlags - 8) <= 3)
    {
        uint32_t questType;
        uint32_t value5;
        uint32_t value6;
        Locals loc;

        loc.tempValue = 0;
        loc.tempFlags = 0;
        questType = 0;
        Value_ObjectInterface_GetMember(arSelectedQuest->m0, arSelectedQuest->m10, "formID", &loc.tempValue, (unsigned char)(questFlags == 0xau));
        value5 = (uint32_t)loc.tempData;
        Value_ObjectInterface_GetMember(arSelectedQuest->m0, arSelectedQuest->m10, "instance", &loc.tempValue, (unsigned char)((arSelectedQuest->m8 & 0x8f) == 0xau));
        value6 = (uint32_t)loc.tempData;
        Value_ObjectInterface_GetMember(arSelectedQuest->m0, arSelectedQuest->m10, "type", &loc.tempValue, (unsigned char)((arSelectedQuest->m8 & 0x8f) == 0xau));
        questType = (uint32_t)loc.tempData;
        loc.objectiveData = arObjectiveArray->m0->m8;
        Value_ObjectInterface_RemoveElements(arObjectiveArray->m0, arObjectiveArray->m10, 0, -1);
        loc.args[3] = &loc.oredText;
        loc.args[4] = &loc.objectiveData;
        loc.oredText = 0;
        loc.args[5] = &questType;
        loc.textCount = 0;
        loc.args[6] = arObjectiveArray;
        loc.args[0] = &loc.formID;
        loc.instance = value6;
        loc.args[1] = &loc.instance;
        loc.args[2] = &loc.args[3];
        loc.formID = value5;
        PipboyQuestData_ForEachQuest(&DAT_1458d0af0->m4f0, loc.args);
        Value_ObjectInterface_Invoke(arQuestMenu->m0, arQuestMenu->m10, 0, "onObjectivesReady", 0, 0, (unsigned char)((arQuestMenu->m8 & 0x8f) == 0xau));
        void* textValue = loc.oredText;
        if (loc.oredText != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, textValue, 0);
            loc.oredText = 0;
        }
        if (((uint8_t)(loc.tempFlags >> 6) & 1) != 0)
        {
            Value_ObjectInterface_ObjectRelease(loc.tempValue, &loc.tempValue, (void*)loc.tempData);
        }
    }
}
}   // namespace f4m_140b99680

// @f4 0x140b99870
// PipboyQuestMenu::ToggleQuestActiveStatus   pipboyquestmenu.cpp:81
namespace f4m_140b99880 {
// src: PC_PDB_2019 0x140b99880
namespace Scaleform { namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        bool GetMember(void* pData, const char* name, Value* pval, bool isdobj) const throw();
        void ObjectRelease(Value* val, void* pData) throw();
    };
    union ValueUnion {
        unsigned int UInt;
        void* pData;
    };
    Value() throw() : pObjectInterface(0), Type(0) {}
    static bool TestFlag(unsigned f, int n) { return ((f >> n) & 1) != 0; }
    ~Value() throw() { if (TestFlag(Type, 6)) pObjectInterface->ObjectRelease(this, mValue.pData); }
    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    bool GetMember(const char* name, Value* pval) const {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }
    unsigned int GetUInt() const { return mValue.UInt; }
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
} }

enum QUEST_TYPE { QT0 };
class QuestMenuUtils {
public:
    static void ToggleQuestActiveStatus(unsigned int uiFormID, unsigned int uiInstance, QUEST_TYPE eType) throw();
};

class PipboyQuestMenu {
public:
    void ToggleQuestActiveStatus(Scaleform::GFx::Value& arSelectedQuest);
};

void PipboyQuestMenu::ToggleQuestActiveStatus(Scaleform::GFx::Value& arSelectedQuest)
{
    Scaleform::GFx::Value kValue;
    if ((arSelectedQuest.Type & 0x8f) != 0) {
        unsigned int uiFormID = 0;
        if (arSelectedQuest.GetMember("formID", &kValue)) uiFormID = kValue.GetUInt();
        unsigned int uiInstance = 0;
        if (arSelectedQuest.GetMember("instance", &kValue)) uiInstance = kValue.GetUInt();
        unsigned int uiType = 0;
        if (arSelectedQuest.GetMember("type", &kValue)) uiType = kValue.GetUInt();
        QuestMenuUtils::ToggleQuestActiveStatus(uiFormID, uiInstance, (QUEST_TYPE)uiType);
    }
}
}   // namespace f4m_140b99880

// @f4 0x140b9ac00
// PipboyQuestData::ForEachObjective<<lambda_bc6a57aae46b84ddc292930f65cd7e3e> >   pipboyquestdata.h:139
namespace f4m_140b9ac10 {
struct Args_140b9ac10 {
    int* first;
    int* second;
    void* third;
};

void PipboyQuestData_ForEachQuest(void* self, Args_140b9ac10* args);

void PipboyQuestData_ForEachObjective(void* self, int first, int second, void* third)
{
    Args_140b9ac10 args;
    args.first = &first;
    args.second = &second;
    args.third = third;
    PipboyQuestData_ForEachQuest(self, &args);
}
}   // namespace f4m_140b9ac10

// @f4 0x140b9ac40
// PipboyQuestData::ForEachQuest<<lambda_28924bb7407cb1f8f7fd88af9a2f1c08> >   pipboyquestdata.h:126
namespace f4m_140b9ac50 {
struct ObjectWithValue28
{
    char pad00[0x18];
    void** items;           // 0x18
};

uint32_t ReadValue28(const ObjectWithValue28* object) throw();

void lambda_28924bb7_op_call(void* target, void* item) throw();

class Menu_140b9ac50
{
public:
    void PipboyQuestData_ForEachQuest_2(void* target);

    char pad00[0xb0];
    ObjectWithValue28* list;    // 0xb0
};

void Menu_140b9ac50::PipboyQuestData_ForEachQuest_2(void* target)
{
    for (uint32_t i = 0; i < ReadValue28(list); ++i)
        lambda_28924bb7_op_call(target, list->items[i]);
}
}   // namespace f4m_140b9ac50

// @f4 0x140b9afb0
// PipboyPrimitiveValue<BSFixedString>::operator BSFixedString   pipboyprimitivevalue.h:111
namespace f4m_140b9afc0 {
void BSFixedString_ctor(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_op_convert(char* arg0, char* arg1)
{
    BSFixedString_ctor(arg1, (arg0 + 0x18));
    return arg1;
}
}   // namespace f4m_140b9afc0

// @f4 0x142a88980
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a88990 {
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
}   // namespace f4m_142a88990

// @f4 0x142a889b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a889c0 {
// src: reasoned - static-init thunk: hands the object at BSPointerHandleManager_HandleManagerLock to BSReadWriteLock_ctor.
extern "C" char BSPointerHandleManager_HandleManagerLock;
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a889c0

// @f4 0x142a889c0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a889d0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a889d0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a889d0

// @f4 0x142bcf440
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bcf450 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bcf450
