#include "bscore/bstevent.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/misc/bsgamecomment.h"

namespace { extern SettingT<INISettingCollection> sBetaCommentFile; }
int BSsprintf(char *, unsigned __int64, const char *, ...);
#undef BS_FILE
#define BS_FILE "Misc\\BSGameComment.cpp"
namespace BSGameComment { extern SettingT<INISettingCollection> sCommentWebEndpoint; }
namespace BCEvents { BSTEventSource<BetaCommentEvent> &QEventSource(); }
namespace BSGameComment { extern BetaCommentToWebMsgr BC2WebMsgr; }
namespace BSGameComment { extern SettingT<INISettingCollection> bBetaCommentsLogToFile; }
namespace BSGameComment { extern BetaCommentToFileMsgr BC2FMsgr; }

namespace {

SettingT<INISettingCollection> sBetaCommentFile("sBetaCommentFileName:General", "");

void GetBetaCommentFilepath(char *apDest, unsigned int auiBufSize) {
    BSsprintf(apDest, auiBufSize, "%s", sBetaCommentFile.String());
}

void SendNotificationString(const char *apBuffer) {}

}  // namespace

namespace BSGameComment {

SettingT<INISettingCollection> bBetaCommentsLogToFile("bBetaCommentsLogToFile:General", true);

SettingT<INISettingCollection> sCommentWebEndpoint("sCommentWebEndpoint:General", "http://comments.bgs.local/api/create");

void InitSDM() {
    if (sCommentWebEndpoint.String() && *sCommentWebEndpoint.String() != 0) {
        AutoMemContext memContext(MC_DEBUG_SYSTEM, true, BS_FILE, 170);
        BCEvents::QEventSource().RegisterSink(&BC2WebMsgr);
    }
    if (bBetaCommentsLogToFile.Bool()) {
        AutoMemContext memContext(MC_DEBUG_SYSTEM, true, BS_FILE, 170);
        BCEvents::QEventSource().RegisterSink(&BC2FMsgr);
    }
}

void KillSDM() {
    if (sCommentWebEndpoint.String() && *sCommentWebEndpoint.String() != 0)
        BCEvents::QEventSource().UnregisterSink(&BC2WebMsgr);
    if (bBetaCommentsLogToFile.Bool())
        BCEvents::QEventSource().UnregisterSink(&BC2FMsgr);
}

}  // namespace BSGameComment

namespace BCEvents {

void RegisterForEvent(BSTEventSink<BetaCommentEvent> *apSink) {
    AutoMemContext memContext(MC_DEBUG_SYSTEM, true, BS_FILE, 170);
    QEventSource().RegisterSink(apSink);
}

void UnregisterForEvent(BSTEventSink<BetaCommentEvent> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace BCEvents
