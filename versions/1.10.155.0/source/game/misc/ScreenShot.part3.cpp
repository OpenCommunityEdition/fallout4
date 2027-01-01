#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140d56700
// ScreenShot::TakeScreenShot   screenshot.cpp:46
namespace f4m_140d56710 {
extern "C" __declspec(dllimport) int strcpy_s(char* dst, size_t size, const char* src);

int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...);

namespace SendHUDMessage {
void ShowHUDMessage(const char* apMessage, const char* apSound, bool abThrottle, bool abWarning);
}

namespace BSGraphics {
enum TextureFileFormat : int;
class RenderTargetManager {
public:
    void SaveRenderTargetToFile(int aiTarget, const char* apFilename, TextureFileFormat aeFormat, bool abMips);
};
}
void BSGraphics_RenderTargetManager_CopyRenderTargetToClipboard(BSGraphics::RenderTargetManager* apManager, unsigned int auiTarget);   // GenerateMipsForRenderTarget

extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;   // BSGraphics::RenderTargetManager singleton

extern bool DAT_143790530;          // INI: screenshots enabled
extern const char* DAT_143790500;   // INI: screenshot base name
extern int DAT_143790518;           // INI: screenshot index
extern bool DAT_143790548;          // INI: copy screenshot to clipboard

// Accessors for the protected parts of the INI preference collection.
struct INIPrefAccess : SettingT<INIPrefSettingCollection>
{
    static INIPrefSettingCollection* Get()
    {
        InitCollection();
        return pCollection;
    }
};

// SettingCollection::WriteSettingsToFile() (0x140d56b20), inlined here.
struct INIPrefWriter : INIPrefSettingCollection
{
    bool WriteToFile()
    {
        bool bResult = false;
        if (pSettingFile && Open(true)) {
            bResult = WriteSettings();
            Close();
        }
        return bResult;
    }
};

namespace ScreenShot {

// src: PC_PDB_2019 0x140d56710
void TakeScreenShot(const char* apFilename, unsigned int aeFormat, unsigned int auiRenderTarget)
{
    if (DAT_143790530 || apFilename) {
        char filename[260];
        if (apFilename)
            strcpy_s(filename, 260, apFilename);
        else if (aeFormat == 2)
            BSsprintf(filename, 260, "%s%d.tga", DAT_143790500, DAT_143790518);
        else
            BSsprintf(filename, 260, "%s%d.png", DAT_143790500, DAT_143790518);
        BSGraphics_gRenderTargetManager.SaveRenderTargetToFile(auiRenderTarget, filename, (BSGraphics::TextureFileFormat)aeFormat, false);
        if (!apFilename) {
            char message2[260];
            BSsprintf(message2, 260, "ScreenShot: File '%s' created.", filename);
            SendHUDMessage::ShowHUDMessage(message2, 0, true, true);
            ++DAT_143790518;
            static_cast<INIPrefWriter*>(INIPrefAccess::Get())->WriteToFile();
        }
    }
    if (DAT_143790548 && !apFilename) {
        BSGraphics_RenderTargetManager_CopyRenderTargetToClipboard(&BSGraphics_gRenderTargetManager, auiRenderTarget);
        SendHUDMessage::ShowHUDMessage("Screenshot copied to clipboard.", 0, true, true);
    }
}

}
}   // namespace f4m_140d56710

// @f4 0x140d56860
// ScreenShot::BufferScreenShot   screenshot.cpp:92
namespace f4m_140d56870 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
    uint8_t padc[0x2c];
    void* m38; // +0x38
};


extern unsigned char BSGraphics_gRenderTargetManager[];
extern unsigned char BSGraphics_gRenderer[];
void* BSFixedString_ctor(void*, const char*);
void* BSFixedString_dtor(void*);
Object2* NiTexture_CreateEmpty(void*, int, int);
void* BSGraphics_Renderer_Lock(void*);
void* BSGraphics_Renderer_Unlock(void*);
void* BSGraphics_RenderTargetManager_SaveRenderTargetToTexture(void*, int, int, int, int);
void* BSGraphics_RenderTargetManager_AcquireRenderTarget(void*, int, int, int);
void BSGraphics_RenderTargetManager_ReleaseRenderTarget(void*, int);
void* ImageSpaceManager_Gamma(int, int, unsigned char);

void ScreenShot_BufferScreenShot(Object* apArg1, int apArg2, int apArg3, int apArg4)
{
    BSGraphics_RenderTargetManager_AcquireRenderTarget(BSGraphics_gRenderTargetManager, apArg3, apArg3, apArg4);
    BSGraphics_Renderer_Lock(BSGraphics_gRenderer);
    ImageSpaceManager_Gamma(apArg2, apArg3, 1);
    {
        unsigned char tmp[16];
        void* result4 = BSFixedString_ctor(tmp, "BufferedScreenshot");
        Object2* result5 = (Object2*)(NiTexture_CreateEmpty(result4, 0, 0));
        if ((void*)apArg1->m0 != (void*)result5)
        {
            Object3* value7 = apArg1->m0;
            if (result5 != 0)
            {
                void* value6 = apArg1->m0;
                _InterlockedIncrement((long*)&result5->m8);
                value7 = (Object3*)value6;
            }
            apArg1->m0 = (Object3*)result5;
            if (value7 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value7->m8);
                if (count0 == 0)
                {
                    value7->vf1();
                }
            }
        }
        BSFixedString_dtor(tmp);
    }
    Object3* value10 = apArg1->m0;
    void* result8 = BSGraphics_RenderTargetManager_SaveRenderTargetToTexture(BSGraphics_gRenderTargetManager, apArg3, 0, 0, apArg4);
    value10->m38 = result8;
    BSGraphics_Renderer_Unlock(BSGraphics_gRenderer);
    BSGraphics_RenderTargetManager_ReleaseRenderTarget(BSGraphics_gRenderTargetManager, apArg3);
}
}   // namespace f4m_140d56870

// @f4 0x140d56950
// ScreenShot::SaveScreenShot   screenshot.cpp:109
namespace f4m_140d56960 {
void BSGraphics_Renderer_Lock(char*);
void BSGraphics_Renderer_MapTexture(char*, char*, uint32_t, void*);
void BGSSaveLoadFile_Write(char*, char*, uint32_t);
void BSGraphics_Renderer_UnmapTexture(char*, char*);
void BSGraphics_Renderer_Unlock(char*);
extern char BSGraphics_gRenderer[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ScreenShot_SaveScreenShot(char* arg0, char* arg1)
{
    struct Local20 {
        char* f0;
        uint32_t unused8;
        uint32_t fC;
    };
    Local20 out1;
    BSGraphics_Renderer_Lock(BSGraphics_gRenderer);
    char* value2 = *reinterpret_cast<char**>(arg1);
    char* value3 = *reinterpret_cast<char**>((value2 + 0x38));
    BSGraphics_Renderer_MapTexture(BSGraphics_gRenderer, value3, 1, &out1);
    uint32_t value5 = out1.fC;
    char* value6 = out1.f0;
    BGSSaveLoadFile_Write(arg0, value6, value5);
    char* value8 = *reinterpret_cast<char**>(arg1);
    char* value9 = *reinterpret_cast<char**>((value8 + 0x38));
    BSGraphics_Renderer_UnmapTexture(BSGraphics_gRenderer, value9);
    BSGraphics_Renderer_Unlock(BSGraphics_gRenderer);
    char* value12 = *reinterpret_cast<char**>(arg1);
    if (value12 != 0) {
        long value13 = _InterlockedDecrement(reinterpret_cast<long*>((value12 + 0x8)));
        if (value13 == 0) {
            char* value14 = *reinterpret_cast<char**>(value12);
            (*reinterpret_cast<void (***)(char*)>(value12))[1](value12);
        }
    }
}
}   // namespace f4m_140d56960

// @f4 0x140d569e0
// ScreenShot::GetScreenShotData   screenshot.cpp:132
namespace f4m_140d569f0 {
typedef uint64_t code_t(...);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern uint64_t BSGraphics_gRenderer;
extern int (__stdcall *imp_memcpy_s)(void*, uint64_t, const void*, uint64_t);

void ScreenShot_BufferScreenShot(int64_t *a1, uint32_t a2, uint32_t a3, uint32_t a4);
void* MemoryManager_Allocate(uint64_t, uint64_t, int, int);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void BSGraphics_Renderer_Lock(uint64_t);
void BSGraphics_Renderer_Unlock(uint64_t);
bool BSGraphics_Renderer_MapTexture(uint64_t a1, int64_t a2, uint32_t a3, int64_t a4);
void BSGraphics_Renderer_UnmapTexture(uint64_t a1, int64_t a2);

void * ScreenShot_GetScreenShotData(uint32_t auiSourceRenderTarget, uint32_t auiDestinationRenderTarget, uint32_t & arWidth, uint32_t & arHeight)
{
    int64_t *pl1;
    int64_t *ptextureScreenshot;
    uint64_t _DstSize;
    void * __restrict _Dst;
    struct { void * m0; uint32_t m8; unsigned int mc; } textureAccess;

    ptextureScreenshot = (int64_t *)0x0;
    ScreenShot_BufferScreenShot((int64_t *)(&ptextureScreenshot), auiSourceRenderTarget, auiDestinationRenderTarget, 3);
    pl1 = ptextureScreenshot;
    if (ptextureScreenshot != (int64_t *)0x0) {
        BSGraphics_Renderer_Lock((uint64_t)(&BSGraphics_gRenderer));
        BSGraphics_Renderer_MapTexture((uint64_t)(&BSGraphics_gRenderer), pl1[7], 1, (int64_t)(&textureAccess));
        arWidth = (textureAccess.m8) >> 2;
        arHeight = (textureAccess.mc) / (textureAccess.m8);
        _DstSize = (uint64_t)(textureAccess.mc);
        if (2 != DAT_1438cce00) {
            MemoryManager_UpdateInitState((uint64_t)(&DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
        }
        _Dst = (void *)MemoryManager_Allocate((uint64_t)(&DAT_1438cc980), (uint64_t)(_DstSize), (int)(0), (int)(0));
        auto t1 = textureAccess.m0;
        imp_memcpy_s(_Dst, _DstSize, t1, _DstSize);
        BSGraphics_Renderer_UnmapTexture((uint64_t)(&BSGraphics_gRenderer), *(pl1 + 7));
        BSGraphics_Renderer_Unlock((uint64_t)(&BSGraphics_gRenderer));
        pl1 = pl1 + 0x1;
        long callRes1 = _InterlockedDecrement((long *)pl1);
        if (callRes1 == 0) {
            (**(code_t **)(*ptextureScreenshot + 8))(ptextureScreenshot);
        }
        return _Dst;
    }
    arWidth = 0;
    arHeight = 0;
    return (void *)0x0;
}
}   // namespace f4m_140d569f0
