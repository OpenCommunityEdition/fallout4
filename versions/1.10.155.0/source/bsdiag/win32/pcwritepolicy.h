#pragma once

class IMemoryManagerFile;

namespace StackTrace {

struct Win32WritePolicy {
    static int QWriteThreadPriority();
    static void AppendFileHeader(IMemoryManagerFile *apFile);
    static void PathExtensionCat(char *cReturn, const char *cInput);
private:
    static const unsigned int uiPCHeader;
};

}  // namespace StackTrace
