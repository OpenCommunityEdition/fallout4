#pragma once
#include "bscore/bsspinlock.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssystemfile.h"

class BSLog;

class BSLog {
    BSLog(const BSLog &);
public:
    BSLog(const char *asLogName, const char *asLogSubdir, bool abAddTimestamps, unsigned int auiLogsToKeep, unsigned int auiBufferSize);
    ~BSLog();
    void CycleLog();
    bool WriteEntry(const char *asEntry, bool abFlush);
    bool FlushBuffer(unsigned int auiBytes, bool abFlushFile);
    unsigned int QBufferSize() const { return uiBufferSizeC; }
    static void MakeLogPath(const char *apLogSubdir, BSFixedString &arOutPath);
    static void MakeLogFilename(const char *apLogPath, const char *apLogName, unsigned int aLogIndex, BSFixedString &arOutFilename);
private:
    BSLog & operator=(const BSLog &);
    bool WriteData(char *apBuffer, unsigned int auiBytes, bool abFlush);
    bool FlushBufferToFile(unsigned int auiBytes, bool abFlushFile);
    unsigned int GetBufferFreeSpace() const;
    BSFixedString sLogName;
    BSFixedString sLogPath;
    bool bAddTimestamps;
    unsigned int uiLogsToKeep;
    BSSpinLock kBufferLock;
    char *pBuffer;
    const unsigned int uiBufferSizeC;
    char *pWritePos;
    char *pReadPos;
    bool bFolderExists;
    bool bFileOpen;
    BSSystemFile kLog;
};
