#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

class BSFile;
class hkBool;
struct hkResult;

struct HavokBodySaveLoad {
    enum COMPONENTS {
        TRANSF,
        VEL,
        FLAG,
    };
    NiPoint3 Pos;  // 0x0
    NiQuaternion Rot;  // 0xc
    NiPoint3 LinVel;  // 0x1c
    NiPoint3 AngVel;  // 0x28
    unsigned char cFlags;  // 0x34
    bool bComponentWritten[3];  // 0x35
};

class HavokFileStreambufReader : public hkStreamReader {
public:
    virtual hkResult seek(int aiOffset, hkSeekableStreamReader::SeekWhence aeWhence);
    virtual int tell() const;
    virtual int sysGetFileSize();
    HavokFileStreambufReader(const char * apName);
    virtual ~HavokFileStreambufReader();
    virtual int read(void * apBuf, int aiBytes);
    virtual hkBool isOk() const;
protected:
    BSFile * pFile;  // 0x10
    bool bOwned;  // 0x18
};

class HavokFileStreambufWriter : public hkStreamWriter {
public:
    HavokFileStreambufWriter(const char * apName);
    virtual ~HavokFileStreambufWriter();
    virtual int write(const void * apBuf, int aiBytes);
    virtual void flush();
    virtual hkResult seek(int aiOffset, hkStreamWriter::SeekWhence aeWhence);
    virtual int tell() const;
    virtual hkBool isOk() const;
protected:
    BSFile * pFile;  // 0x10
    bool bOwned;  // 0x18
};
