#pragma once
#include "scaleform/kernel/sf_file.h"

namespace Scaleform { class String; class SysFile; struct FileStat; }

namespace Scaleform {

struct FileStat {
    bool operator==(const Scaleform::FileStat &) const;
    __int64 ModifyTime;  // 0x0
    __int64 AccessTime;  // 0x8
    __int64 FileSize;  // 0x10
};

class SysFile : public Scaleform::DelegatedFile {
public:
    SysFile(const Scaleform::String &, int, int);
    SysFile();
protected:
    SysFile(const Scaleform::SysFile &);
public:
    bool Open(const Scaleform::String &, int, int);
    bool Create(const Scaleform::String &arString, int aiValue) { return Open(arString, 11, aiValue); }
    static bool GetFileStat(Scaleform::FileStat *, const Scaleform::String &);
    virtual int GetErrorCode();
    virtual bool IsValid();
    virtual bool Close();
};

}  // namespace Scaleform
