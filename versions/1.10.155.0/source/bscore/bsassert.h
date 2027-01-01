#pragma once

// The assertions of the game. Only Fallout4Beta.exe has them: it is compiled with F4_BETA. They name the original's file, which each
// header gives in BS_FILE, and line:
//
//     #define BS_FILE "g:\\_F4\\Code\\GameSln\\BSCore\\BSTSingleton.h"
//     BSASSERT(139, pInstance, "BSTSingletonSDMBase isn't initialized");

namespace BSCoreMessage {
void Assert(const char *pFile, unsigned int uiLine, const char *pFormat, ...);
void Warning(const char *pFormat, ...);
}

#ifdef F4_BETA
#define BSASSERT(line, condition, ...) \
    do { \
        bool bCondition = (condition); \
        if (!bCondition) \
            BSCoreMessage::Assert(BS_FILE, line, __VA_ARGS__); \
    } while (0)
#else
#define BSASSERT(line, condition, ...) ((void)0)
#endif
