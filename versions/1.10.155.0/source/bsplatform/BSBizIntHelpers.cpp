#include "f4_common.h"
#include <new>
#include <assert.h>
#include <intrin.h>
#include <type_traits>
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "Setting.h"

// @f4 0x1425b0f70
// BSPlatform::BSBizIntEventManager::HandleBNetInitialize   bsbizinthelpers.cpp:343
namespace f4m_1425b0f80 {
void BSPlatform_BSBizIntEventManager_HandleFirstPartyUserSignedIn();

void BSPlatform_BSBizIntEventManager_HandleBNetInitialize(void)
{
    BSPlatform_BSBizIntEventManager_HandleFirstPartyUserSignedIn();
    return;
}
}   // namespace f4m_1425b0f80

// @f4 0x1425b0f80
// BSPlatform::BSBizIntEventManager::HandleBNetShutdown   bsbizinthelpers.cpp:353
namespace f4m_1425b0f90 {
// Does nothing (an empty override or callback).
void BSPlatform_BSBizIntEventManager_HandleBNetShutdown()
{
}
}   // namespace f4m_1425b0f90

// @f4 0x1425b0f90
// BSPlatform::BSBizIntEventManager::HandleBNetLogin   bsbizinthelpers.cpp:362
namespace f4m_1425b0fa0 {
extern const char DAT_142c4bb83[];
extern const char DAT_143043410[];
extern const char DAT_143043430[];
extern void* imp_stricmp;

struct StaticString_1425b0fa0
{
    uint8_t unk00[0x30];
    uint16_t length;
    uint8_t unk32[6];
};

struct AccountIdString_1425b0fa0
{
    char* data;
    uint16_t length;
    uint8_t unk0a[6];
};

struct EventManager_1425b0fa0
{
    StaticString_1425b0fa0 session;
    StaticString_1425b0fa0 persistent;
    AccountIdString_1425b0fa0 accountId;
    uint32_t menuType;
    uint8_t didInitial;
    uint8_t unk85[3];
};

extern "C" void GenerateUuid_f(EventManager_1425b0fa0* manager, uint32_t mode);
extern "C" void GetPersistentUuid_f(StaticString_1425b0fa0* str);
extern "C" bool BSStringT_Set(AccountIdString_1425b0fa0* str, const char* value, uint64_t count);
extern "C" void LogClientEventToBNet_f(uint32_t eventType, EventManager_1425b0fa0* manager, const char* label);

// src: PC_PDB_2019 0x1425b0fa0
void BSPlatform_BSBizIntEventManager_HandleBNetLogin(EventManager_1425b0fa0* manager, const char* accountId)
{
    if (manager->session.length == 0)
        GenerateUuid_f(manager, 0);

    if (manager->persistent.length == 0)
        GetPersistentUuid_f(&manager->persistent);

    char* raw = manager->accountId.data;
    const char* current = DAT_142c4bb83;
    if (raw)
        current = raw;

    if (accountId) {
        if (((int (__stdcall *)(const char*, const char*))imp_stricmp)(current, accountId) == 0)
            goto skipReset;
    } else if (raw == nullptr) {
        goto skipReset;
    }

    BSStringT_Set(&manager->accountId, DAT_142c4bb83, 0);

skipReset:
    uint32_t eventType;
    const char* label;
    if (manager->accountId.length == 0) {
        BSStringT_Set(&manager->accountId, accountId, 0);
        label = DAT_143043410;
        eventType = 2;
    } else {
        label = DAT_143043430;
        eventType = 3;
    }
    return LogClientEventToBNet_f(eventType, manager, label);
}
}   // namespace f4m_1425b0fa0

// @f4 0x1425b1050
// BSPlatform::BSBizIntEventManager::HandleBNetLogout   bsbizinthelpers.cpp:398
namespace f4m_1425b1060 {
// Does nothing (an empty override or callback).
void BSPlatform_BSBizIntEventManager_HandleBNetLogout()
{
}
}   // namespace f4m_1425b1060

// @f4 0x1425b1060
// BSPlatform::BSBizIntEventManager::HandleClientTrackingEvent   bsbizinthelpers.cpp:407
namespace f4m_1425b1070 {
// src: reasoned name
struct Object {
    char unknown000[0x80];
    uint32_t mode;

    void BSPlatform_BSBizIntEventManager_HandleClientTrackingEvent(uint32_t index);
};

// Sets the mode from a three-entry table.
void Object::BSPlatform_BSBizIntEventManager_HandleClientTrackingEvent(uint32_t index)
{
    uint32_t modes[3] = { 1, 2, 3 };
    mode = modes[index];
}
}   // namespace f4m_1425b1070

// @f4 0x1425b10a0
// BSPlatform::BSBizIntEventManager::HandleFirstPartyUserSignedIn   bsbizinthelpers.cpp:416
namespace f4m_1425b10b0 {
uint64_t GenerateUuid_f(uint64_t, uint32_t);
uint64_t GetPersistentUuid_f(uint64_t);
uint64_t LogClientEventToBNet_f(uint32_t, uint64_t, uint64_t);
uint64_t BSStringT_Set_2(uint64_t, uint64_t, uint32_t);
uint64_t BSStringT_Set(uint64_t, uint64_t, uint32_t);

extern unsigned char DAT_143043450[];
extern unsigned char DAT_142c4bb83[];

uint64_t BSPlatform_BSBizIntEventManager_HandleFirstPartyUserSignedIn(uint64_t arg1)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(arg1 + 0x84);
    if (!(value61 == 0)) {
        *reinterpret_cast<uint8_t*>(arg1 + 0x84) = 0;
        BSStringT_Set_2(arg1, reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
        BSStringT_Set_2(arg1 + 0x38, reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
        BSStringT_Set(arg1 + 0x70, reinterpret_cast<uintptr_t>(DAT_142c4bb83), 0);
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x84) = 1;
    GenerateUuid_f(arg1, 0);
    GetPersistentUuid_f(arg1 + 0x38);
    return LogClientEventToBNet_f(0, arg1, reinterpret_cast<uintptr_t>(DAT_143043450));
}
}   // namespace f4m_1425b10b0

// @f4 0x1425b1130
// BSPlatform::BSBizIntEventManager::HandleFirstPartyUserSignedOut   bsbizinthelpers.cpp:437
namespace f4m_1425b1140 {
extern "C" void BSStringT_Set_2(void* self, void* str, uint32_t flags);
extern "C" void BSStringT_Set(void* self, void* str, uint32_t flags);
extern "C" char DAT_142c4bb83;

struct Cls_1425b1140 {
    uint8_t unk00[0x38];
    uint8_t unk38[0x38];
    uint8_t unk70[0x14];
    uint8_t unk84;
};

extern "C" void BSPlatform_BSBizIntEventManager_HandleFirstPartyUserSignedOut(Cls_1425b1140* self)
{
    self->unk84 = 0;
    BSStringT_Set_2(self, &DAT_142c4bb83, 0);
    BSStringT_Set_2(self->unk38, &DAT_142c4bb83, 0);
    BSStringT_Set(self->unk70, &DAT_142c4bb83, 0);
}
}   // namespace f4m_1425b1140

// @f4 0x1425b1180
// BSPlatform::BSBizIntEventManager::HandleAppConstrained   bsbizinthelpers.cpp:452
namespace f4m_1425b1190 {
extern "C" void GenerateUuid_f(void* self, uint32_t val);
extern "C" void GetPersistentUuid_f(void* self);
extern "C" void LogClientEventToBNet_f(uint32_t a, void* b, const char* c);
extern "C" const char DAT_143043478[];

struct Cls_1425b1190 {
    uint8_t unk00[0x30];
    uint16_t f30;
    uint8_t unk32[0x36];
    uint16_t f68;
    uint8_t unk6a[0x1a];
    uint8_t f84;
};

extern "C" void BSPlatform_BSBizIntEventManager_HandleAppConstrained(Cls_1425b1190* self, uint8_t flag)
{
    if (self->f84 == 0 || flag != 0) {
        return;
    }
    if (self->f30 == 0) {
        GenerateUuid_f(self, 0);
    }
    if (self->f68 == 0) {
        GetPersistentUuid_f(&self->unk32[6]);
    }
    LogClientEventToBNet_f(1, self, DAT_143043478);
}
}   // namespace f4m_1425b1190

// @f4 0x1425b11e0
// `anonymous namespace'::ToBiEventTypeString   bsbizinthelpers.cpp:99
namespace f4m_1425b11f0 {
const char* ToBiEventTypeString_f(uint32_t index)
{
    const char* names[4] = { "legacy_login", "legacy_login", "legacy_login", "legacy_login" };
    return names[index];
}
}   // namespace f4m_1425b11f0

// @f4 0x1425b1210
// `anonymous namespace'::ToBiEcosystemString   bsbizinthelpers.cpp:114
namespace f4m_1425b1220 {
extern const char DAT_142db9548[];
extern const char DAT_143043360[];
extern const char DAT_143043370[];

const char* ToBiEcosystemString_f(uint32_t index)
{
    const char* names[3];
    names[0] = DAT_142db9548;
    names[1] = DAT_143043360;
    names[2] = DAT_143043370;
    return names[index];
}
}   // namespace f4m_1425b1220

// @f4 0x1425b1250
// `anonymous namespace'::ToBiActionType   bsbizinthelpers.cpp:127
namespace f4m_1425b1260 {
uint32_t ToBiActionType_f(uint32_t index)
{
    uint32_t values[4] = { 2, 3, 1, 1 };
    return values[index];
}
}   // namespace f4m_1425b1260

// @f4 0x1425b1290
// `anonymous namespace'::ToBiReasonType   bsbizinthelpers.cpp:141
namespace f4m_1425b12a0 {
uint32_t ToBiReasonType_f(uint32_t index)
{
    uint32_t values[4];
    values[0] = 3;
    values[1] = 3;
    values[2] = 1;
    values[3] = 2;
    return values[index];
}
}   // namespace f4m_1425b12a0

// @f4 0x1425b12d0
// `anonymous namespace'::ToTrackedMenuType   bsbizinthelpers.cpp:155
namespace f4m_1425b12e0 {
// Reasoned: maps an index 0-2 to the values 1-3.
int32_t ToTrackedMenuType_f(uint32_t index)
{
    int32_t values[3] = { 1, 2, 3 };
    return values[index];
}
}   // namespace f4m_1425b12e0

// @f4 0x1425b1300
// `anonymous namespace'::ToInternalEcossystemType   bsbizinthelpers.cpp:168
namespace f4m_1425b1310 {
// Maps a kind (0-3) to its group.
int32_t ToInternalEcossystemType_f(uint32_t kind)
{
    int32_t groups[4] = { 0, 0, 1, 2 };
    return groups[kind];
}
}   // namespace f4m_1425b1310

// @f4 0x1425b1330
// `anonymous namespace'::GenerateUuid   bsbizinthelpers.cpp:187
namespace f4m_1425b1340 {
typedef void (*Callback)(__int64);
typedef __int64 (*Callback2)(__int64, unsigned char);
typedef __int64 (*Callback3)(__int64);
extern __int64 imp_CoCreateGuid;
extern unsigned char DAT_143043380[];
extern unsigned char uPersistentUuidData0_f[];
extern int DAT_1438b0b90;
extern unsigned char uPersistentUuidData1_f[];
extern int DAT_1438b0ba8;
extern unsigned char uPersistentUuidData2_f[];
extern int DAT_1438b0bc0;
extern unsigned char uPersistentUuidData3_f[];
extern int DAT_1438b0bd8;
extern __int64 SettingT_pCollection;
void SettingT_InitCollection();
void SettingHandlerMap_SettingUpdated(__int64);
__int64 BSStringT_SPrintF(__int64, __int64, int, int, int, int, int, int);

__int64 GenerateUuid_f(__int64 value, unsigned char flag)
{
    struct Locals {
        int first;
        unsigned short second;
        unsigned short third;
        unsigned char fourth;
        unsigned char fifth;
        unsigned char sixth;
        unsigned char seventh;
        unsigned char eighth;
        unsigned char ninth;
        unsigned char tenth;
        unsigned char eleventh;
        int twelfth;
        int item13;
        int item14;
        int item15;
    } locals;
    __int64 ptr;
    ((Callback)imp_CoCreateGuid)((__int64)&locals);
    unsigned int value2 = locals.third;
    unsigned int value3 = locals.second;
    unsigned int value4 = locals.fourth;
    unsigned int value5 = locals.eighth;
    unsigned int value6 = locals.first;
    unsigned int value7 = value4 << 8;
    unsigned int value8 = value5 << 8;
    unsigned int value9 = (value3 << 16) | value2;
    unsigned int value10 = locals.fifth;
    unsigned int value11 = value6;
    unsigned int value12 = value7 | value10;
    unsigned int value13 = locals.sixth;
    unsigned int value14 = value9;
    unsigned int value15 = value12 << 8;
    unsigned int value16 = value14 >> 16;
    locals.item13 = value9;
    unsigned int value17 = ((value15 | value13) << 8) | (unsigned int)locals.seventh;
    unsigned int value18 = value8 | (unsigned int)locals.ninth;
    unsigned int value19 = locals.tenth;
    unsigned int value20 = value17;
    unsigned int value21 = value18 << 8;
    unsigned int value22 = value20 >> 16;
    unsigned int value23 = (unsigned short)value17;
    unsigned int value24 = value21 | value19;
    unsigned int value25 = locals.eleventh;
    locals.item14 = value17;
    unsigned int value26 = (value24 << 8) | value25;
    __int64 result = BSStringT_SPrintF(value, (__int64)DAT_143043380, value11, value16, (unsigned int)(unsigned short)value9, value22, value23, value26);
    if ((unsigned char)(unsigned int)flag != 0) {
        DAT_1438b0b90 = value6;
        SettingHandlerMap_SettingUpdated((__int64)uPersistentUuidData0_f);
        DAT_1438b0ba8 = value9;
        SettingHandlerMap_SettingUpdated((__int64)uPersistentUuidData1_f);
        DAT_1438b0bc0 = value17;
        SettingHandlerMap_SettingUpdated((__int64)uPersistentUuidData2_f);
        DAT_1438b0bd8 = value26;
        SettingHandlerMap_SettingUpdated((__int64)uPersistentUuidData3_f);
        SettingT_InitCollection();
        ptr = SettingT_pCollection;
        result = ptr + 8;
        if (result != 0) {
            result = ((Callback2)*(__int64*)((char*)*(__int64*)ptr + 0x28))(ptr, 1);
            if ((unsigned char)result != 0) {
                ((Callback)*(__int64*)((char*)*(__int64*)ptr + 0x40))(ptr);
                result = ((Callback3)*(__int64*)((char*)*(__int64*)ptr + 0x30))(ptr);
            }
        }
    }
    return result;
}
}   // namespace f4m_1425b1340

// @f4 0x1425b14a0
// `anonymous namespace'::ClearPersistentUuid   bsbizinthelpers.cpp:239
namespace f4m_1425b14b0 {
extern int DAT_1438b0b90;
extern int DAT_1438b0ba8;
extern int DAT_1438b0bc0;
extern int DAT_1438b0bd8;
extern unsigned char uPersistentUuidData0_f[];
extern unsigned char uPersistentUuidData1_f[];
extern unsigned char uPersistentUuidData2_f[];
extern unsigned char uPersistentUuidData3_f[];
void SettingHandlerMap_SettingUpdated(void*);

void ClearPersistentUuid_f()
{
    DAT_1438b0b90 = 0;
    SettingHandlerMap_SettingUpdated(uPersistentUuidData0_f);
    DAT_1438b0ba8 = 0;
    SettingHandlerMap_SettingUpdated(uPersistentUuidData1_f);
    DAT_1438b0bc0 = 0;
    SettingHandlerMap_SettingUpdated(uPersistentUuidData2_f);
    DAT_1438b0bd8 = 0;
    SettingHandlerMap_SettingUpdated(uPersistentUuidData3_f);
}
}   // namespace f4m_1425b14b0

// @f4 0x1425b1500
// `anonymous namespace'::GetPersistentUuid   bsbizinthelpers.cpp:254
namespace f4m_1425b1510 {
extern char DAT_142c4bb83[];
extern "C" {
extern uint8_t uPersistentUuidData0_f;
extern uint32_t DAT_1438b0b90;
extern uint8_t uPersistentUuidData1_f;
extern uint32_t DAT_1438b0ba8;
extern uint16_t DAT_1438b0baa;
extern uint8_t uPersistentUuidData2_f;
extern uint32_t DAT_1438b0bc0;
extern uint16_t DAT_1438b0bc2;
extern uint8_t uPersistentUuidData3_f;
extern uint32_t DAT_1438b0bd8;
extern const char DAT_143043380;

void* BSSystemUtility_QInstance(void* obj);
bool BSSystemUtility_GetUserSignedIn(void* value);
void SettingHandlerMap_SettingUpdated(void* cache);
void BSStringT_Set_2(void* obj, const char* text, uint32_t arg);
void GenerateUuid_f(void* obj, bool value);
void BSStringT_SPrintF(void* obj, const char* format, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f);
}

void GetPersistentUuid_f(void* obj)
{
    if (!BSSystemUtility_GetUserSignedIn(BSSystemUtility_QInstance(obj)))
    {
        DAT_1438b0b90 = 0;
        SettingHandlerMap_SettingUpdated(&uPersistentUuidData0_f);
        DAT_1438b0ba8 = 0;
        SettingHandlerMap_SettingUpdated(&uPersistentUuidData1_f);
        DAT_1438b0bc0 = 0;
        SettingHandlerMap_SettingUpdated(&uPersistentUuidData2_f);
        DAT_1438b0bd8 = 0;
        SettingHandlerMap_SettingUpdated(&uPersistentUuidData3_f);
        return BSStringT_Set_2(obj, reinterpret_cast<const char*>(DAT_142c4bb83), 0);
    }

    uint32_t formattedId = DAT_1438b0b90;
    if (formattedId == 0)
        return GenerateUuid_f(obj, true);

    uint32_t part7 = (uint16_t)DAT_1438b0bc0;
    uint32_t part6 = (uint16_t)DAT_1438b0bc2;
    uint32_t part8 = DAT_1438b0bd8;
    uint32_t part5 = (uint16_t)DAT_1438b0ba8;
    uint32_t part4 = (uint16_t)DAT_1438b0baa;
    return BSStringT_SPrintF(obj, &DAT_143043380, formattedId, part4, part5, part6, part7, part8);
}
}   // namespace f4m_1425b1510

// @f4 0x1425b15f0
// `anonymous namespace'::LogClientEventToBNet   bsbizinthelpers.cpp:290
namespace f4m_1425b1600 {
class BSString {
public:
  char *pData;
  unsigned short usDataLen, usBufferLen;
  BSString() : pData(0), usDataLen(0), usBufferLen(0) {}
};
extern bool BSStringT_Set(void *, const char *, size_t);
extern int BSsprintf(char *, size_t, const char *, ...);
extern int BSStringT_SPrintF_2(void *, const char *, ...);
namespace BSPlatform {
struct BSEventLogInfo {
  int eEventType;
  __int64 iTimestamp;
  BSString sSessionId, sBizIntEventType, sPayload;
  BSEventLogInfo() : eEventType(99), iTimestamp(0) {}
  ~BSEventLogInfo();
};
struct BSStaticString40 {
  char storage[40];
  BSString string;
};
class BSBizIntEventManager {
public:
  BSStaticString40 sSessionUuid, sPersistentUuid;
  BSString sAccountId;
  unsigned eMenuTypeOn;
};
void LogEventToBNet(BSEventLogInfo const &, const char *);
} // namespace BSPlatform
namespace {
enum InternalEventType : unsigned {
  EventLogin,
  EventLogout,
  EventStart,
  EventStop
};
inline const char *EventName(InternalEventType type) {
  const char *names[] = {"legacy_login", "legacy_login", "legacy_login",
                         "legacy_login"};
  return names[type];
}
inline unsigned EcosystemIndex(unsigned menu) {
  unsigned indices[] = {0, 0, 1, 2};
  return indices[menu];
}
inline const char *Ecosystem(unsigned menu) {
  unsigned index = EcosystemIndex(menu);
  const char *names[] = {"null", "\"creators club\"", "\"mods menu\""};
  return names[index];
}
inline unsigned Reason(InternalEventType type) {
  unsigned reasons[] = {3, 3, 1, 2};
  return reasons[type];
}
inline unsigned Action(InternalEventType type) {
  unsigned actions[] = {2, 3, 1, 1};
  return actions[type];
}
// src: PC_PDB_2019 0x1425b1600
void LogClientEventToBNet(
    InternalEventType aeInternalEventType,
    const BSPlatform::BSBizIntEventManager &aBizIntEventManager,
    const char *apFormat, ...) {
  char szBuffer[1024] = "";
  va_list args;
  va_start(args, apFormat);
  vsprintf_s(szBuffer, sizeof(szBuffer), apFormat, args);
  va_end(args);
  BSPlatform::BSEventLogInfo logEventInfo;
  BSStringT_Set(&logEventInfo.sBizIntEventType, EventName(aeInternalEventType),
                0);
  const char *session = aBizIntEventManager.sSessionUuid.string.pData;
  BSStringT_Set(&logEventInfo.sSessionId, session ? session : "", 0);
  char szPersistentUuid[260] = "null";
  const char *uuid = aBizIntEventManager.sPersistentUuid.string.pData;
  if (uuid && *uuid)
    BSsprintf(szPersistentUuid, sizeof(szPersistentUuid), "\"%s\"", uuid);
  char szAccountId[260] = "null";
  const char *account = aBizIntEventManager.sAccountId.pData;
  if (account && *account)
    BSsprintf(szAccountId, sizeof(szAccountId), "\"%s\"", account);
  BSStringT_SPrintF_2(&logEventInfo.sPayload,
                "{ \"account_id\": %s, \"action_type\": %u, \"reason\": %u, "
                "\"ecosystem\": %s, \"persistent_uuid\": %s }",
                szAccountId, Action(aeInternalEventType),
                Reason(aeInternalEventType),
                Ecosystem(aBizIntEventManager.eMenuTypeOn), szPersistentUuid);
  BSPlatform::LogEventToBNet(logEventInfo, szBuffer);
}

} // namespace
}   // namespace f4m_1425b1600

// @f4 0x1425b1860
// BSPlatform::QBizIntPlatformId   bsbizinthelpers.cpp:335
namespace f4m_1425b1870 {
// BSPlatform_QBizIntPlatformId: returns the constant 10.
// src: reasoned â€” immediate-return shape.
int BSPlatform_QBizIntPlatformId(void* self) { return 10; }
}   // namespace f4m_1425b1870

// @f4 0x1425b1870
// BSPlatform::BSEventLogInfo::BSEventLogInfo   bsbnetlogger.h:132
namespace f4m_1425b1880 {
struct Object;

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
	unsigned int u38;
};



Object* BSPlatform_BSEventLogInfo_ctor(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = (unsigned int)auiArg1;
	apThis->u8 = auiArg2;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace f4m_1425b1880

// @f4 0x1425b18a0
// BSPlatform::BSEventLogInfo::~BSEventLogInfo
namespace f4m_1425b18b0 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_UpdateInitState(unsigned char* manager, unsigned* state);
void MemoryManager_Deallocate(unsigned char* manager, void* block, bool aligned);

namespace BSPlatform
{

struct BSEventLogInfo
{
    int eEventType;
    __int64 iTimestamp;
    struct String
    {
        char* data;
        unsigned short length;
        unsigned short capacity;
        ~String()
        {
            char* block = data;
            if (block) {
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(DAT_1438cc980, block, false);
                data = nullptr;
            }
        }
    } sSessionId, sBizIntEventType, sPayload;

    ~BSEventLogInfo();
};

} // namespace BSPlatform

// src: PC_PDB_2019 0x1425b18b0
BSPlatform::BSEventLogInfo::~BSEventLogInfo()
{
}
}   // namespace f4m_1425b18b0

// @f4 0x1425b1990
// BSStringT<char,-1,DynamicMemoryManagementPol>::operator!=   bsstring.h:566
namespace f4m_1425b19a0 {
// src: PC_PDB_2019 0x1425b19a0
// Case-insensitive string comparison; a null argument equals only an empty string.
struct BSStringT
{
    char* data;
    uint16_t length;
    uint16_t capacity;

    const char* Text() const { return data ? data : ""; }

    int Compare(const char* other) const
    {
        const char* text = Text();
        if (other)
            return _stricmp(text, other);
        return data != 0;
    }

    bool BSStringT_op_differs(const char* other) const;
};

bool BSStringT::BSStringT_op_differs(const char* other) const
{
    return Compare(other) != 0;
}
}   // namespace f4m_1425b19a0

// @f4 0x1425b1a90
// BSStringT<char,40,FixedLengthMemoryManagementPol>::SPrintF   bsstring.h:813
namespace f4m_1425b1aa0 {
void BSStringT_VSPrintF(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of BSStringT_VSPrintF: it packs its arguments into a va_list and forwards them).
void BSStringT_SPrintF(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    BSStringT_VSPrintF(target, format, args);
    va_end(args);
}
}   // namespace f4m_1425b1aa0

// @f4 0x1425b1ac0
// BSStringT<char,40,FixedLengthMemoryManagementPol>::Set   bsstring.h:717
namespace f4m_1425b1ad0 {
struct _1425b1ad0_StaticString {
    char buf[0x28];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set_1425b1ad0(const char* src, size_t maxLen);
};


bool _1425b1ad0_StaticString::Set_1425b1ad0(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x28;
        if (maxLen > 0x28) {
            maxLen = 0x28;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace f4m_1425b1ad0

// @f4 0x1425b1bc0
// BSStringT<char,40,FixedLengthMemoryManagementPol>::VSPrintF   bsstring.h:779
namespace f4m_1425b1bd0 {
struct FixedString_1425b1bd0 {
    uint64_t b000;
    uint64_t b008;
    uint64_t b010;
    uint64_t b018;
    uint64_t b020;
    char* data;
    uint16_t size;
    uint16_t capacity;

    int BSStringT_VSPrintF(char* fmt, va_list args);
};

// Formats a va_list string into a 4KB stack buffer and assigns it to the fixed-capacity string.
// src: reasoned name
int FixedString_1425b1bd0::BSStringT_VSPrintF(char* fmt, va_list args) {
    char buf[4096];
    if (strlen(fmt) > 4096) {
        fmt[4095] = '\0';
    }
    int res = vsprintf_s(buf, sizeof(buf), fmt, args);
    size_t len = strlen(buf);
    size_t needed = len + 1;
    size_t curCap = capacity;
    if (needed > curCap) {
        data = reinterpret_cast<char*>(this);
        capacity = 40;
        if (needed > 40) {
            needed = 40;
        }
    }
    if (needed <= len) {
        len = needed - 1;
    }
    if (data) {
        uint16_t cap16 = capacity;
        if (cap16 >= 1) {
            size_t capSz = cap16;
            size_t copyLen = (capSz < len) ? capSz : len;
            if (buf + len > data && data + copyLen > buf) {
                memmove_s(data, copyLen, buf, len);
            } else {
                memcpy_s(data, copyLen, buf, len);
            }
            data[len] = '\0';
            size = static_cast<uint16_t>(len <= 0xffff ? len : 0xffff);
        } else {
            size = 0;
        }
    }
    return res;
}
}   // namespace f4m_1425b1bd0

// @f4 0x142c045e0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142c045a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Iostream_object;

void destroy_Iostream_object()
{
    std_Error_objects_Iostream_object = &DAT_142c67040;
}
}   // namespace f4m_142c045a0

// @f4 0x142c045f0
// `dynamic atexit destructor for 'uPersistentUuidData0''
namespace f4m_142c04600 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> uPersistentUuidData0_f;

void destroy_uPersistentUuidData0()
{
    uPersistentUuidData0_f.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142c04600

// @f4 0x142c04640
// `dynamic atexit destructor for 'uPersistentUuidData1''
namespace f4m_142c04650 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> uPersistentUuidData1_f;

void destroy_uPersistentUuidData1()
{
    uPersistentUuidData1_f.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142c04650

// @f4 0x142c04690
// `dynamic atexit destructor for 'uPersistentUuidData2''
namespace f4m_142c046a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> uPersistentUuidData2_f;

void destroy_uPersistentUuidData2()
{
    uPersistentUuidData2_f.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142c046a0

// @f4 0x142c046e0
// `dynamic atexit destructor for 'uPersistentUuidData3''
namespace f4m_142c046f0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> uPersistentUuidData3_f;

void destroy_uPersistentUuidData3()
{
    uPersistentUuidData3_f.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142c046f0
