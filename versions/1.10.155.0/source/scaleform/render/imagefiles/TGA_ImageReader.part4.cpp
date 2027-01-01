#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "BSTArray.h"

// @f4 0x14241fac0
// Scaleform::Render::FileHeaderReader<18>::FileHeaderReader<18>   render_imagefileutil.h:142
namespace f4m_14241fad0 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

void Render_FileHeaderReaderImpl_ctor(Object*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned char);

Object* Render_FileHeaderReader_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Render_FileHeaderReaderImpl_ctor(apThis, auiArg1, auiArg2, auiArg3, &apThis->k8, 0x12);
	return apThis;
}
}   // namespace f4m_14241fad0

// @f4 0x14241ffa0
// Scaleform::Render::ImageScanlineBufferImpl::IsValid   render_imagefileutil.h:173
namespace f4m_14241ffb0 {
struct UnknownData
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
    void* unknown010;
};

bool Render_ImageScanlineBufferImpl_IsValid(const UnknownData* object)
{
    if (object->unknown000 != 0 && object->unknown008 != 0 && object->unknown010 != NULL)
        return true;
    return false;
}
}   // namespace f4m_14241ffb0

// @f4 0x142420400
// Scaleform::Render::TGA::FileReader::ReadImageSource   tga_imagereader.cpp:232
namespace f4m_142420410 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual __int64 s10(int, int);
};

extern unsigned char DAT_142f1a810[];
extern unsigned char Scaleform_Memory_pGlobalHeap[];
unsigned char TGA_TGAFileImageSource_ReadHeader(__int64, __int64);
void Render_FileImageSource_ctor(__int64, __int64, int, int);

__int64 TGA_FileReader_ReadImageSource(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned char v1012;
    __int64 v1021;
    unsigned int v1022;
    __int64 v1023;
    unsigned int v1024;
    __int64 v1029;
    __int64 v1038;
    unsigned int v1039;
    unsigned int v1040;
    __int64 v1041;
    __int64 v1042;
    __int64 v1056;
    __int64 v1057;
    __int64 v1058;
    __int64 v1059;
    __int64 v1060;
    unsigned char v1065;
    __int64 v1074;
    __int64 v1075;
    __int64 v1089;
    unsigned int v1093;
    v1004 = (__int64)((__int64)(a2));
    v1005 = (__int64)((__int64)(a1));
    if ((__int64)(a1) != (__int64)0) {
        v1006 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
        v1007 = (__int64)((__int64)(a1));
        v1012 = (unsigned char)((unsigned char (*)(__int64))(*(__int64*)((char*)(v1006) + 16)))((__int64)(v1007));
        if (v1012 != (unsigned char)0) {
            v1021 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
            v1022 = (unsigned int)((unsigned int)0);
            v1023 = (__int64)(*(__int64*)((char*)(v1021)));
            v1024 = (unsigned int)(v1022 + (unsigned int)72);
            v1029 = (__int64)((vc0*)(v1021))->s10((int)((int)(v1024)), (int)((int)(v1022)));
            v1038 = (__int64)(v1029);
            if (v1029 != (__int64)0) {
                v1039 = (unsigned int)(*(int*)((char*)(v1004) + 32));
                v1040 = (unsigned int)((unsigned int)0);
                v1041 = (__int64)(v1005);
                v1042 = (__int64)(v1029);
                Render_FileImageSource_ctor((__int64)(v1042), (__int64)(v1041), (int)((int)(v1039)), (int)((int)(v1040)));
                *(int*)((char*)(v1038) + 56) = (int)((int)0);
                *(unsigned char*)((char*)(v1038) + 60) = (unsigned char)((unsigned char)0);
                v1056 = (__int64)((__int64)DAT_142f1a810);
                v1057 = (__int64)(v1038);
                *(__int64*)((char*)(v1038)) = (__int64)(v1056);
                (&(*(__int64*)((char*)(v1038) + 64)))[0] = (__int64)((__int64)0);
                v1058 = (__int64)(*(__int64*)((char*)(v1004) + 8));
                v1059 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
                v1060 = (__int64)((v1058 != (__int64)0) ? v1058 : v1059);
                v1065 = (unsigned char)TGA_TGAFileImageSource_ReadHeader((__int64)(v1057), (__int64)(v1060));
                if (v1065 != (unsigned char)0) goto L1424204b3;
                v1074 = (__int64)(*(__int64*)((char*)(v1038)));
                v1075 = (__int64)(v1038);
                ((void (*)(__int64))(*(__int64*)((char*)(v1074) + 16)))((__int64)(v1075));
            }
            v1038 = (unsigned int)((unsigned int)0);
            L1424204b3:;
            v1089 = (__int64)(v1038);
            return (__int64)(v1089);
        }
    }
    v1093 = (unsigned int)((unsigned int)0);
    return (__int64)((int)(v1093));
}
}   // namespace f4m_142420410

// @f4 0x142b37df0
// `dynamic initializer for 'Scaleform::Render::TGA::FileReader::Instance''   tga_imagereader.cpp:245
namespace f4m_142b37e00 {
void destroy_Instance();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Instance()
{
    atexit_f(destroy_Instance);
}
}   // namespace f4m_142b37e00

// @f4 0x142c01b80
// `dynamic atexit destructor for 'Scaleform::Render::TGA::FileReader::Instance''
namespace f4m_142c01b90 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142f1a740;
extern void* TGA_FileReader_Instance;

void destroy_Instance()
{
    TGA_FileReader_Instance = &DAT_142f1a740;
}
}   // namespace f4m_142c01b90
