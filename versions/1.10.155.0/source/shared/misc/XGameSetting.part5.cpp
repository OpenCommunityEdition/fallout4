#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "Setting.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140254ba0
// GameSettingCollection::ReadSetting   xgamesetting.cpp:135
namespace f4m_140254bb0 {
extern void (*GameSettingCollection_RWPolicy)(void* handle); // an imported function, called through its pointer

// Reasoned: passes the handle at 0x110 to the import.
struct FUN_140254bb0_Owner
{
    void GameSettingCollection_ReadSetting();

    uint8_t unk000[0x110];
    void*   handle; // 0x110
};

void FUN_140254bb0_Owner::GameSettingCollection_ReadSetting()
{
    GameSettingCollection_RWPolicy(handle);
}
}   // namespace f4m_140254bb0

// @f4 0x140254bc0
// GameSettingCollection::Open   xgamesetting.cpp:145
namespace f4m_140254bd0 {
struct Obj {
    char m_pad_0x0[0x110];
    void* m_value;
};

bool GameSettingCollection_Open(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_140254bd0

// @f4 0x140254be0
// GameSettingCollection::Close   xgamesetting.cpp:154
namespace f4m_140254bf0 {
// Stand-in for INISettingCollection.
struct SettingCollection140254bf0 {
    char pad000[0x110];
    void* handle;  // 110

    bool GameSettingCollection_Close();
};

// src: RTTI - INISettingCollection, virtual function slot 6: close (forget the file handle); always succeeds.
bool SettingCollection140254bf0::GameSettingCollection_Close()
{
    handle = NULL;
    return true;
}
}   // namespace f4m_140254bf0

// @f4 0x140254d40
// `anonymous namespace'::DefaultWriteSetting   xgamesetting.cpp:35
namespace f4m_140254d50 {
// Always false (a trivial override).
bool DefaultWriteSetting_f()
{
    return false;
}
}   // namespace f4m_140254d50

// @f4 0x140254d50
// `anonymous namespace'::DefaultReadSetting   xgamesetting.cpp:40
namespace f4m_140254d60 {
// src: PC_PDB_2019 0x140254d60
extern "C" bool TESFile_NextChunk(void* file);            // TESFile::NextChunk
extern "C" int  TESFile_GetTESChunk(void* file);            // TESFile::GetTESChunk
extern "C" bool TESFile_GetChunkData(void* file, void* dst, unsigned int size); // GetChunkData
extern "C" void BGSLocalizedString_ctor(void* local);           // BGSLocalizedString ctor
extern "C" void BGSLocalizedString_LoadChunk(void* local, void* file); // LoadChunk
extern "C" const char* BGSLocalizedString_QString(const void* local); // GetTextAfterLocalizationId
extern "C" void Setting_op_assign(void* setting, const char* text); // Setting::operator=
extern "C" void BSFixedStringCS_dtor(void* local);           // BSFixedStringCS destructor
extern "C" void SettingHandlerMap_SettingUpdated(const void* setting);   // SettingUpdated
extern "C" int  Setting_DataType(const char* key);       // Setting::DataType

bool DefaultReadSetting(TESFile* apFile, Setting& arSetting)
{
    bool result = false;
    if (apFile) {
        TESFile_NextChunk(apFile);
        if (TESFile_GetTESChunk(apFile) == 0x41544144) {
            unsigned char raw[8];
            switch (Setting_DataType(arSetting.pKey)) {
            case 6: {
                BGSLocalizedString_ctor(raw);
                BGSLocalizedString_LoadChunk(raw, apFile);
                Setting_op_assign(&arSetting, BGSLocalizedString_QString(raw));
                result = true;
                BSFixedStringCS_dtor(raw);
                break;
            }
            case 5:
                result = TESFile_GetChunkData(apFile, raw, 4);
                if (result) {
                    arSetting.uValue.f = *(float*)raw;
                    SettingHandlerMap_SettingUpdated(&arSetting);
                }
                break;
            case 0:
            case 3:
            case 4:
                result = TESFile_GetChunkData(apFile, raw, 4);
                if (result) {
                    arSetting.uValue.i = *(int*)raw;
                    SettingHandlerMap_SettingUpdated(&arSetting);
                }
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_140254d60

// @f4 0x140254e90
// <lambda_d778b04561a3b766ebd2c87faba4919d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140254ea0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_d778b045_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140254ea0

// @f4 0x140254f20
// <lambda_4a016c364d95f25a2f7801f2a5161cd0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140254f30 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_4a016c36_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140254f30

// @f4 0x140254f40
// <lambda_4a016c364d95f25a2f7801f2a5161cd0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140254f50 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_4a016c36(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140254f50

// @f4 0x1429bd140
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429bd150 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429bd150

// @f4 0x142b60b70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b60b80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b60b80
