#pragma once
#include "bscore/bsspinlock.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssystemfile.h"

class BSLog;

class BSLog {
    BSLog(const BSLog &);
public:
    BSLog(const char * asLogName, const char * asLogSubdir, bool abAddTimestamps, unsigned int auiLogsToKeep, unsigned int auiBufferSize);
    ~BSLog();
    void CycleLog();
    bool WriteEntry(const char * asEntry, bool abFlush);
    bool FlushBuffer(unsigned int auiBytes, bool abFlushFile);
    unsigned int QBufferSize() const { return uiBufferSizeC; }
    static void MakeLogPath(const char * apLogSubdir, BSFixedString & arOutPath);
    static void MakeLogFilename(const char * apLogPath, const char * apLogName, unsigned int aLogIndex, BSFixedString & arOutFilename);
private:
    BSLog & operator=(const BSLog &);
    bool WriteData(char * apBuffer, unsigned int auiBytes, bool abFlush);
    bool FlushBufferToFile(unsigned int auiBytes, bool abFlushFile);
    unsigned int GetBufferFreeSpace() const;
    BSFixedString sLogName;  // 0x0
    BSFixedString sLogPath;  // 0x8
    bool bAddTimestamps;  // 0x10
    unsigned int uiLogsToKeep;  // 0x14
    BSSpinLock kBufferLock;  // 0x18
    char * pBuffer;  // 0x20
    const unsigned int uiBufferSizeC;  // 0x28
    char * pWritePos;  // 0x30
    char * pReadPos;  // 0x38
    bool bFolderExists;  // 0x40
    bool bFileOpen;  // 0x41
    BSSystemFile kLog;  // 0x48
};
