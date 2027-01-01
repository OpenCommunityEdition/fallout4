#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x14292c150
// BSSaveDataSystemUtility::~BSSaveDataSystemUtility   bssavedatasystemutility.cpp:32
namespace f4m_14292c160 {
extern uint8_t DAT_1430a1e08[];

void BSSaveDataSystemUtility_dtor(uint64_t *argument1)

{
  *argument1 = (uint64_t)DAT_1430a1e08;
  if (argument1[0x48] != 0) {
    argument1[0x48] = 0;
  }
  return;
}
}   // namespace f4m_14292c160

// @f4 0x14292c180
// BSSaveDataSystemUtility::Initialize   bssavedatasystemutility.cpp:40
namespace f4m_14292c190 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void BSSaveDataSystemUtility_Initialize(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s2();
    return;
}
}   // namespace f4m_14292c190

// @f4 0x14292c190
// BSSaveDataSystemUtility::Destroy   bssavedatasystemutility.cpp:49
namespace f4m_14292c1a0 {
struct Object_14292c1a0
{
    void BSSaveDataSystemUtility_Destroy();

    uint8_t unk00[0x8];
    void* first; // 0x08
    uint8_t unk10[0x10];
    void* second; // 0x20
};

// Clears both pointers.
void Object_14292c1a0::BSSaveDataSystemUtility_Destroy()
{
    first = NULL;
    second = NULL;
}
}   // namespace f4m_14292c1a0

// @f4 0x14292c1b0
// BSSaveDataSystemUtility::GetCanSave   bssavedatasystemutility.cpp:59
namespace f4m_14292c1c0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
};


void BSSaveDataSystemUtility_GetCanSave(Object* apArg1)
{
    apArg1->vf19();
}
}   // namespace f4m_14292c1c0

// @f4 0x14292c1c0
// BSSaveDataSystemUtility::ValidateUser   bssavedatasystemutility.cpp:68
namespace f4m_14292c1d0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
};


void BSSaveDataSystemUtility_ValidateUser(Object* apArg1)
{
    apArg1->vf20();
}
}   // namespace f4m_14292c1d0

// @f4 0x14292c1d0
// BSSaveDataSystemUtility::ValidateUserAsync   bssavedatasystemutility.cpp:77
namespace f4m_14292c1e0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
};


void BSSaveDataSystemUtility_ValidateUserAsync(Object* apArg1)
{
    apArg1->vf21();
}
}   // namespace f4m_14292c1e0

// @f4 0x14292c1e0
// BSSaveDataSystemUtility::GetFreeSpaceSize   bssavedatasystemutility.cpp:86
namespace f4m_14292c1f0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
};


void BSSaveDataSystemUtility_GetFreeSpaceSize(Object* apArg1)
{
    apArg1->vf22();
}
}   // namespace f4m_14292c1f0

// @f4 0x14292c1f0
// BSSaveDataSystemUtility::CreateUtilFile   bssavedatasystemutility.cpp:114
namespace f4m_14292c200 {
class BSSaveDataSystemUtility;

int BSSaveDataSystemUtility_CreateUtilFile(const BSSaveDataSystemUtility*)
{
    return 0;
}
}   // namespace f4m_14292c200

// @f4 0x14292c200
// BSSaveDataSystemUtility::GetMostRecentlyAccessedSaveDataEntry   bssavedatasystemutility.cpp:95
namespace f4m_14292c210 {
struct Object_14292c210 {
    char pad00[0x28];
    char name[0x104];  // 28
};

// Copies the name into out (MAX_PATH bytes); false when it is empty.
bool BSSaveDataSystemUtility_GetMostRecentlyAccessedSaveDataEntry(Object_14292c210* object, char* out)
{
    if (strlen(object->name)) {
        strcpy_s(out, 0x104, object->name);
        return true;
    }
    return false;
}
}   // namespace f4m_14292c210

// @f4 0x14292c260
// BSSaveDataSystemUtility::BSSaveDataSystemUtility   bssavedatasystemutility.cpp:25
namespace f4m_14292c270 {
struct FileTime { uint32_t dwLowDateTime; uint32_t dwHighDateTime; };
template <int N> struct FixedLengthMemoryManagementPol { char storage[N]; };
template <int N> struct BSStaticStringT : FixedLengthMemoryManagementPol<N> {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    BSStaticStringT() : pString(0), sLen(0), sMaxLen(0) {}
};
class BSSaveDataSystemUtilityFile;
class BSSaveDataSystemUtility {
public:
    struct SaveDataEntry {
        char cName[260];
        FileTime LastModifiedTime;
        bool NeedsSynchronization;
        BSStaticStringT<260> Metadata;
        SaveDataEntry() : NeedsSynchronization(false) {
            cName[0] = 0;
            memset(&LastModifiedTime, 0, sizeof(LastModifiedTime));
        }
    };
    virtual ~BSSaveDataSystemUtility();
    void* pSaveDataEventCallback;
    bool bIsActive;
    uint64_t FilterID;
    BSSaveDataSystemUtilityFile* pSaveDataFile;
    SaveDataEntry MostRecentEntry;
    int eCurrentOperation;
    int eSaveResult;
    int eLoadResult;
    int eDeleteResult;
    int eResultFailedReason;
    unsigned int uiInsufficientSpaceFileSize;
    void* pDeleteCompleteCallback;
    void* pfnTranslateFileIDToPlayerIDFunc;
    void* pfnTranslatePlayerIDToPlayerNameSuffixFunc;
    BSSaveDataSystemUtility();
};

// src: PC_PDB_2019 0x14292c270
BSSaveDataSystemUtility::BSSaveDataSystemUtility()
    : pSaveDataEventCallback(0), bIsActive(false), FilterID(0), pSaveDataFile(0),
      eCurrentOperation(0), pDeleteCompleteCallback(0)
{}
}   // namespace f4m_14292c270

// @f4 0x14292c2b0
// BSSaveDataSystemUtility::`scalar deleting destructor'
namespace f4m_14292c2c0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned layout: a handle the utility owns, cleared when it is destroyed
struct SaveDataHandle {
    void* handle;

    ~SaveDataHandle()
    {
        if (handle) {
            handle = 0;
        }
    }
};

// src: RTTI (.?AVBSSaveDataSystemUtility@@); fields from this function
class BSSaveDataSystemUtility {
public:
    virtual ~BSSaveDataSystemUtility() {}

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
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
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    SaveDataHandle unk240;  // 240 (cleared on destruction)
};

// src: RTTI (slot 0 of BSSaveDataSystemUtility's vtable: its scalar deleting destructor, written out). Runs the
// destructor, which clears the pointer at +0x240, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSSaveDataSystemUtility* object, unsigned int flags)
{
    object->BSSaveDataSystemUtility::~BSSaveDataSystemUtility();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14292c2c0

// @f4 0x14292c440
// BSSaveDataSystemUtility::SaveDataEntry::SetName   bssavedatasystemutility.h:119
namespace f4m_14292c450 {
// Copies text into a MAX_PATH (260) character buffer.
void BSSaveDataSystemUtility_SaveDataEntry_SetName(char* buffer, const char* text)
{
    strcpy_s(buffer, 0x104, text);
}
}   // namespace f4m_14292c450
