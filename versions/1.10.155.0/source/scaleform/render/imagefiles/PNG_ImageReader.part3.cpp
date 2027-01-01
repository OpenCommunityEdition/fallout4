#include "f4_common.h"


// @f4 0x1424210a0
// Scaleform::Render::PNG::LibPNGInput::LibPNGInput   png_imagereader.cpp:183
namespace f4m_1424210b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x8b];
    unsigned char m94; // +0x94
    uint8_t pad95[0x103];
    void* m198; // +0x198
    unsigned char m1a0; // +0x1a0
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    virtual unsigned char vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual int vf10(void*, int);
};

extern unsigned char DAT_142f1aa90[];
void* Scaleform_RefCountImpl_AddRef(void*);
void* PNG_LibPNGInput_StartImage(void*);
int png_sig_cmp_f(void*, int, int);
void* strcpy_s(void*, int, void*);
void* memset(void*, int, int);

void* PNG_LibPNGInput_ctor(Object* apArg1, Object2* apArg2)
{
    // /GS: the game's function checks a stack cookie at [rsp + 0x28]: a local array sits below it
    unsigned char tmp[8];
    apArg1->m0 = DAT_142f1aa90;
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2);
    }
    apArg1->m198 = apArg2;
    apArg1->m1a0 = 0;
    if (apArg2 != 0)
    {
        unsigned char result2 = apArg2->vf2();
        if (result2 != 0)
        {
            memset(&apArg1->m8, 0, 0x190);
            void* result4 = apArg2->vf1();
            strcpy_s(&apArg1->m94, 0x100, result4);
            int result6 = apArg2->vf10(tmp, 8);
            if (result6 == 8)
            {
                int result7 = png_sig_cmp_f(tmp, 0, result6);
                if (result7 == 0)
                {
                    PNG_LibPNGInput_StartImage(apArg1);
                }
            }
        }
    }
    return apArg1;
}
}   // namespace f4m_1424210b0

// @f4 0x1424220e0
// Scaleform::Render::PNG::FileReader::MatchFormat   png_imagereader.cpp:491
namespace f4m_1424220f0 {
namespace Scaleform {

class File;

namespace Render {

class FileHeaderReaderImpl
{
public:
    FileHeaderReaderImpl(File* file, unsigned char* headerArg, unsigned __int64 headerArgSize, unsigned char* buffer, unsigned char size);
    unsigned char* pHeader;
};

int png_sig_cmp_f(unsigned char* sig, unsigned __int64 start, unsigned __int64 num);    // png_sig_cmp

namespace PNG {

class FileReader
{
public:
    virtual bool MatchFormat(File* file, unsigned char* headerArg, unsigned __int64 headerArgSize) const;
};

// src: PC_PDB_2019 0x1424220f0
bool FileReader::MatchFormat(File* file, unsigned char* headerArg, unsigned __int64 headerArgSize) const
{
    unsigned char buffer[8];
    FileHeaderReaderImpl header(file, headerArg, headerArgSize, buffer, 8);
    if (!header.pHeader)
        return false;
    return png_sig_cmp_f(header.pHeader, 0, 8) == 0;
}

}
}
}
}   // namespace f4m_1424220f0
