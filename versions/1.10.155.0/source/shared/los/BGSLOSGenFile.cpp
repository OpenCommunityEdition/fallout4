#include "bscore/bstpoint2.h"
#include "bscore/bstpoint3.h"
#include "bssystem/bsfile.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/los/bgslosgenfile.h"

BGSLOSGenFile::BGSLOSGenFile(const char *apFileName, bool abWrite) {
    pFile = new BSFile(apFileName, abWrite ? NiFile::WRITE_ONLY : NiFile::READ_ONLY, 0x40000, false);
    if (!pFile->Open(false, false)) {
        delete pFile;
        pFile = nullptr;
    }
}

BGSLOSGenFile::~BGSLOSGenFile() {
    delete pFile;
}

void BGSLOSGenFile::Write(const bool &arbData) { pFile->Write(&arbData, sizeof(arbData)); }

void BGSLOSGenFile::Write(const unsigned char &arucData) { pFile->Write(&arucData, sizeof(arucData)); }

void BGSLOSGenFile::Write(const unsigned short &arusData) { pFile->Write(&arusData, sizeof(arusData)); }

void BGSLOSGenFile::Write(const int &ariData) { pFile->Write(&ariData, sizeof(ariData)); }

void BGSLOSGenFile::Write(const unsigned int &aruiData) { pFile->Write(&aruiData, sizeof(aruiData)); }

void BGSLOSGenFile::Write(const BSTPoint2<int> &arData) { pFile->Write(&arData, sizeof(arData)); }

void BGSLOSGenFile::Write(const BSTPoint3<int> &arData) { pFile->Write(&arData, sizeof(arData)); }

void BGSLOSGenFile::Write(const NiPoint3 &arData) { pFile->Write(&arData, sizeof(arData)); }

void BGSLOSGenFile::Read(bool &arbData) { pFile->Read(&arbData, sizeof(arbData)); }

void BGSLOSGenFile::Read(unsigned char &arucData) { pFile->Read(&arucData, sizeof(arucData)); }

void BGSLOSGenFile::Read(unsigned short &arusData) { pFile->Read(&arusData, sizeof(arusData)); }

void BGSLOSGenFile::Read(int &ariData) { pFile->Read(&ariData, sizeof(ariData)); }

void BGSLOSGenFile::Read(unsigned int &aruiData) { pFile->Read(&aruiData, sizeof(aruiData)); }

void BGSLOSGenFile::Read(BSTPoint2<int> &arData) { pFile->Read(&arData, sizeof(arData)); }

void BGSLOSGenFile::Read(BSTPoint3<int> &arData) { pFile->Read(&arData, sizeof(arData)); }

void BGSLOSGenFile::Read(NiPoint3 &arData) { pFile->Read(&arData, sizeof(arData)); }
