#pragma once

namespace StackTrace {

class StackFrameInfo {
public:
    StackFrameInfo();
    unsigned __int64 offset;
    char name[1024];
    char undName[1024];
    char undFullName[1024];
    unsigned __int64 offsetFromSmybol;
    unsigned long offsetFromLine;
    unsigned long lineNumber;
    char lineFileName[1024];
    unsigned long symType;
    char moduleName[1024];
    unsigned __int64 baseOfImage;
    char loadedImageName[1024];
};

}  // namespace StackTrace
