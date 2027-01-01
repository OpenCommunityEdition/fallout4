#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "Setting.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140254bc0
// GameSettingCollection::Open   xgamesetting.cpp:145
namespace f4m_140254bd0 {
struct Obj {
    char m_pad_0x0[0x110];
    void* m_value;
};

bool GameSettingCollection_Open(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_140254bd0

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
