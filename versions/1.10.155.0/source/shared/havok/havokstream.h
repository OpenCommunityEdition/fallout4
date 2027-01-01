#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "havok/common/base/system/io/reader/hkstreamreader.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"

class BSFile;
class hkBool;
struct hkResult;

struct HavokBodySaveLoad {
    enum COMPONENTS {
        TRANSF,
        VEL,
        FLAG,
    };
    NiPoint3 Pos;
    NiQuaternion Rot;
    NiPoint3 LinVel;
    NiPoint3 AngVel;
    unsigned char cFlags;
    bool bComponentWritten[3];
};

class HavokFileStreambufReader : public hkStreamReader {
public:
    virtual hkResult seek(int aiOffset, hkSeekableStreamReader::SeekWhence aeWhence);
    virtual int tell() const;
    virtual int sysGetFileSize();
    HavokFileStreambufReader(const char *apName);
    virtual ~HavokFileStreambufReader();
    virtual int read(void *apBuf, int aiBytes);
    virtual hkBool isOk() const;
protected:
    BSFile *pFile;
    bool bOwned;
};

class HavokFileStreambufWriter : public hkStreamWriter {
public:
    HavokFileStreambufWriter(const char *apName);
    virtual ~HavokFileStreambufWriter();
    virtual int write(const void *apBuf, int aiBytes);
    virtual void flush();
    virtual hkResult seek(int aiOffset, hkStreamWriter::SeekWhence aeWhence);
    virtual int tell() const;
    virtual hkBool isOk() const;
protected:
    BSFile *pFile;
    bool bOwned;
};
