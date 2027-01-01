#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "bsdiag/bsexceptionhandler.h"

int BSsprintf(char *, unsigned __int64, const char *, ...);
namespace nsExceptionHandler { extern float PausedOrVanityTimeSeconds; }
namespace BSDiagUtilities { void ConvertToFormattedTime(char *, float, unsigned int); }
namespace nsExceptionHandler { extern const char *BS_EXCEPTION_HANDLER_DEFAULT_STRING; }

namespace BSDiagUtilities {

void ConvertToFormattedTime(char *apFormattedTime, float aTime, unsigned int aSize) {
    BSsprintf(apFormattedTime, aSize, "%i:%02i:%02i",
        static_cast<char>(static_cast<unsigned char>(static_cast<int>(aTime * 0.00027777778f))),
        static_cast<char>(static_cast<unsigned char>(static_cast<int>(fmodf(aTime * 0.016666668f, 60.0f)))),
        static_cast<char>(static_cast<unsigned char>(static_cast<int>(fmodf(aTime, 60.0f)))));
}

void GetFormattedIdleTime(char *apIdleTime, unsigned int aSize) {
    ConvertToFormattedTime(apIdleTime, nsExceptionHandler::PausedOrVanityTimeSeconds, aSize);
}

}  // namespace BSDiagUtilities

BSExceptionHandler::BSExceptionHandler() : PostMortemBufferFillCallback(0), bInitialized(false), bExceptionForced(false),
                                       bShuttingDown(false), bHandlingAssert(false), bCrashReported(false) {
    strcpy_s(cVersionString, 32, nsExceptionHandler::BS_EXCEPTION_HANDLER_DEFAULT_STRING);
}

BSExceptionHandler::~BSExceptionHandler() {}

void BSExceptionHandler::HandleAssert(const char *apString, unsigned int auiValue, const char *apString2, bool abValue) {}

void BSExceptionHandler::HandleUnknownMemoryContext(const char *apString) {}

void BSExceptionHandler::TriggerUnknownMemoryContextEmail(const char *apString) {}

void BSExceptionHandler::DeleteOldTempUnknownMemoryContextFiles() {}
