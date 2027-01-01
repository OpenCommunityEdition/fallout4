#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <utility>
#include <windows.h>
#include <winhttp.h>
#include <memory>


// 1.10.163: 0x142620100
namespace f4m_142620100 {
struct Object {
    uint8_t pad0[0x3c0];
    long value;
};

long FUN_142620100(Object* obj)
{
    return _InterlockedOr(&obj->value, 0);
}
}   // namespace f4m_142620100

// 1.10.163: 0x142620120
namespace f4m_142620120 {
struct Obj {
    char m_pad_0x0[0x3a0];
    void* m_value;
};

void* FUN_142620120(Obj* self) { return self->m_value; }
}   // namespace f4m_142620120

// 1.10.163: 0x142620130
namespace f4m_142620130 {
struct Owner_142620130
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint64_t unk40; 
    uint64_t unk48; 
    uint64_t unk50; 
    uint64_t unk58; 
    uint64_t unk60; 
    uint64_t unk68; 
    uint64_t unk70; 
    uint64_t unk78; 
    uint64_t unk80; 
    uint64_t unk88; 
    uint64_t unk90; 
    uint64_t unk98; 
    uint64_t unkA0; 
    uint64_t unkA8; 
    uint64_t unkB0; 
    uint64_t unkB8; 
    uint64_t unkC0; 
    uint64_t unkC8; 
    uint64_t unkD0; 
    uint64_t unkD8; 
    uint64_t unkE0; 
    uint64_t unkE8; 
    uint64_t unkF0; 
    uint64_t unkF8; 
    uint64_t unk100; 
    uint64_t unk108; 
    uint64_t unk110; 
    uint64_t unk118; 
    uint64_t unk120; 
    uint64_t unk128; 
    uint64_t unk130; 
    uint64_t unk138; 
    uint64_t unk140; 
    uint64_t unk148; 
    uint64_t unk150; 
    uint64_t unk158; 
    uint64_t unk160; 
    uint16_t* begin; 
    uint64_t unk170; 
    uint16_t* end; 
    uint64_t unk180; 
    uint16_t fallback; 
};

uint16_t* FUN_142620130(Owner_142620130* self)
{
    uint16_t* begin = self->begin;
    uint16_t* end = self->end;
    if ((uint64_t)(end - begin) > 0)
        return begin;
    return &self->fallback;
}
}   // namespace f4m_142620130

// 1.10.163: 0x142620150
namespace f4m_142620150 {
void* FUN_142620150(void* value)
{
    return value;
}
}   // namespace f4m_142620150

// 1.10.163: 0x142620160
namespace f4m_142620160 {
// Always true (a trivial override).
bool FUN_142620160()
{
    return true;
}
}   // namespace f4m_142620160

// 1.10.163: 0x142620170
namespace f4m_142620170 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int FUN_142620170(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_142620170

// 1.10.163: 0x142620180
namespace f4m_142620180 {
uint32_t FUN_142620180(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x242);
}
}   // namespace f4m_142620180

// 1.10.163: 0x142620900
namespace f4m_142620900 {
namespace bnet {

class FileDownloader
{
public:
    static void CALLBACK FUN_142620900(HINTERNET internet, DWORD_PTR context, DWORD status, LPVOID information, DWORD informationLength);

private:
    void OnSendRequestComplete();
    void FUN_1426202a0(uint32_t bytesAvailable);
    void FUN_142620460();
    void FUN_1426204b0(uint32_t bytesRead);
    void FUN_14261f5a0();

    void Fail(uint32_t newError)
    {
        if (!error && newError)
        {
            error = newError;
            FUN_14261f5a0();
        }
    }

    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380;
    uint8_t* buffer;                // 0x388
    uint32_t bufferSize;            // 0x390
    uint32_t unk394;
    uint64_t unk398, unk3a0, unk3a8, unk3b0, unk3b8, unk3c0, unk3c8;
    HINTERNET connection;           // 0x3d0
    uint64_t unk3d8;
    HINTERNET request;              // 0x3e0
    uint32_t bytesReceived;         // 0x3e8
    uint32_t error;                 // 0x3ec
    uint32_t unk3f0;
    volatile long closing;          // 0x3f4
    volatile long busy;             // 0x3f8
};

// Status callback of the download's HTTP request (set with WinHttpSetStatusCallback).
void CALLBACK FileDownloader::FUN_142620900(HINTERNET, DWORD_PTR context, DWORD status, LPVOID information, DWORD informationLength)
{
    FileDownloader* downloader = reinterpret_cast<FileDownloader*>(context);
    switch (status)
    {
    case WINHTTP_CALLBACK_STATUS_SENDREQUEST_COMPLETE:
        downloader->OnSendRequestComplete();
        break;
    case WINHTTP_CALLBACK_STATUS_HEADERS_AVAILABLE:
        downloader->FUN_142620460();
        break;
    case WINHTTP_CALLBACK_STATUS_DATA_AVAILABLE:
        downloader->FUN_1426202a0(*static_cast<DWORD*>(information));
        break;
    case WINHTTP_CALLBACK_STATUS_READ_COMPLETE:
        downloader->FUN_1426204b0(informationLength);
        break;
    case WINHTTP_CALLBACK_STATUS_REQUEST_ERROR:
        downloader->Fail(static_cast<WINHTTP_ASYNC_RESULT*>(information)->dwError);
        break;
    case WINHTTP_CALLBACK_STATUS_HANDLE_CLOSING:
        if (*static_cast<HINTERNET*>(information) == downloader->request)
        {
            _InterlockedExchange(&downloader->busy, 0);
            downloader->request = NULL;
        }
        break;
    }
}

}
}   // namespace f4m_142620900

// 1.10.163: 0x142620e60
namespace f4m_142620e60 {
extern uint64_t (*DAT_1465a34c0)(uint64_t);

void FUN_142620e60(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0xf0);
        if (!(value131 == 0)) {
            DAT_1465a34c0(value131);
            *reinterpret_cast<uint64_t*>(arg1 + 0xf0) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0xf8) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x100) = static_cast<uint64_t>(0);
        }
        const uint64_t value591 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        if (!(value591 == 0)) {
            DAT_1465a34c0(value591);
            *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
        }
    }
}
}   // namespace f4m_142620e60

// 1.10.163: 0x142620f10
namespace f4m_142620f10 {
extern "C" void* DAT_1465a34c0;

struct Cls_142620f10 {
    void* ptr00;
    void* ptr08;
    void* ptr10;
    uint8_t unk18[0x58];
    void* ptr70;
    void* ptr78;
    void* ptr80;
};

extern "C" void FUN_142620f10(Cls_142620f10* self)
{
    if (self == nullptr) {
        return;
    }
    void* p70 = self->ptr70;
    if (p70 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p70);
        self->ptr70 = nullptr;
        self->ptr78 = nullptr;
        self->ptr80 = nullptr;
    }
    void* p00 = self->ptr00;
    if (p00 != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p00);
        self->ptr00 = nullptr;
        self->ptr08 = nullptr;
        self->ptr10 = nullptr;
    }
}
}   // namespace f4m_142620f10
