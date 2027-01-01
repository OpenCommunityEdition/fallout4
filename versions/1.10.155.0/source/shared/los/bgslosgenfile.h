#pragma once
#include "bscore/bstpoint2.h"
#include "bscore/bstpoint3.h"
#include "bscore/bstpointbase.h"

class BGSLOSGenFile;
class BSFile;
class NiPoint3;

class BGSLOSGenFile {
public:
    BGSLOSGenFile(const char *apFileName, bool abWrite);
    ~BGSLOSGenFile();
    bool QValid() { return pFile ? true : false; }
    void Write(const NiPoint3 &arData);
    void Write(const BSTPoint3<int, BSTPointDefaultOps<int> > &arData);
    void Write(const BSTPoint2<int, BSTPointDefaultOps<int> > &arData);
    void Write(const unsigned int &arData);
    void Write(const int &arData);
    void Write(const unsigned short &arData);
    void Write(const unsigned char &arData);
    void Write(const bool &arData);
    void Read(NiPoint3 &arData);
    void Read(BSTPoint3<int, BSTPointDefaultOps<int> > &arData);
    void Read(BSTPoint2<int, BSTPointDefaultOps<int> > &arData);
    void Read(unsigned int &arData);
    void Read(int &arData);
    void Read(unsigned short &arData);
    void Read(unsigned char &arData);
    void Read(bool &arData);
protected:
    BSFile *pFile;
};
