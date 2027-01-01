#pragma once

// The assertions of the game. Only Fallout4Beta.exe has them: it is compiled with BETAVERSION. They name the original's file, which each
// header gives in BS_FILE, and line:
//
//     #define BS_FILE "g:\\_F4\\Code\\GameSln\\BSCore\\BSTSingleton.h"
//     BSASSERT(139, pInstance, "BSTSingletonSDMBase isn't initialized");
//
// BSWARNING(WARN_COMBAT, "...", ...) is a message of the beta, too. What the condition around it calls is called in both.

namespace BSCoreMessage {
void Assert(const char *pFile, unsigned int uiLine, const char *pFormat, ...);
void Warning(const char *pFormat, ...);
}

#ifdef BETAVERSION
// No do { } while (0) around it: the compiler inlines functions with a loop differently, and the original has none.
#define BSASSERT(line, condition, ...) \
    { \
        bool b = (condition) ? true : false; \
        if (!b) \
            BSCoreMessage::Assert(BS_FILE, line, __VA_ARGS__); \
    }
#define BSWARNING(...) BSCoreMessage::Warning(__VA_ARGS__)
#else
#define BSASSERT(line, condition, ...) ((void)0)
#define BSWARNING(...) ((void)0)
#endif
