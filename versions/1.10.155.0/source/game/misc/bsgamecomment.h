#pragma once
#include "bscore/bsstring.h"
#include "bscore/bstevent.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class TESObjectREFR;
namespace BCEvents { struct BetaCommentEvent; }
namespace Json { class Value; }

namespace BCEvents {

struct BetaCommentEvent {
private:
    BetaCommentEvent(const BCEvents::BetaCommentEvent &);
public:
    BetaCommentEvent(const TESObjectREFR &arRef, const NiPoint3 &arCameraPosition, const NiPoint3 &arCameraOrientation, const BSStringT<char, -1, DynamicMemoryManagementPol> &arComment, const char *apDB, const char *apTable, unsigned int auiEventID) :
        rRef(arRef),
        CameraPosition(arCameraPosition),
        CameraOrientation(arCameraOrientation),
        rComment(arComment),
        pDB(apDB),
        pTable(apTable),
        uiEventID(auiEventID) {
    }
private:
    BCEvents::BetaCommentEvent &operator=(const BCEvents::BetaCommentEvent &);
public:
    const TESObjectREFR &rRef;
    NiPoint3 CameraPosition;
    NiPoint3 CameraOrientation;
    const BSStringT<char, -1, DynamicMemoryManagementPol> &rComment;
    const char *pDB;
    const char *pTable;
    unsigned int uiEventID;
};

}  // namespace BCEvents

namespace BSGameComment {

struct BetaCommentToFileMsgr : public BSTEventSink<BCEvents::BetaCommentEvent> {
    virtual BSEventNotifyControl ProcessEvent(const BCEvents::BetaCommentEvent &, BSTEventSource<BCEvents::BetaCommentEvent> *);
};

struct BetaCommentToWebMsgr : public BSTEventSink<BCEvents::BetaCommentEvent> {
    virtual BSEventNotifyControl ProcessEvent(const BCEvents::BetaCommentEvent &, BSTEventSource<BCEvents::BetaCommentEvent> *);
};

struct BetaCommentToNotificationMsgr : public BSTEventSink<BCEvents::BetaCommentEvent> {
    virtual BSEventNotifyControl ProcessEvent(const BCEvents::BetaCommentEvent &, BSTEventSource<BCEvents::BetaCommentEvent> *);
};

struct BetaCommentToDBCommanderMsgr : public BSTEventSink<BCEvents::BetaCommentEvent> {
    virtual BSEventNotifyControl ProcessEvent(const BCEvents::BetaCommentEvent &, BSTEventSource<BCEvents::BetaCommentEvent> *);
};

struct BSComment {
    BSComment();
    Json::Value &Serialize(Json::Value &arRoot);
    void Deserialize(Json::Value &);
    char sPlatform[260];
    char sConfig[260];
    char sVersion[260];
    char sEXEName[260];
    char sMasterfileFilename[260];
    unsigned int uiMasterfileModifiedAt;
    char sMachineName[260];
    char sRefID[260];
    char sObjectID[260];
    char sCellID[260];
    char sCellFormID[260];
    float fPosX;
    float fPosY;
    float fPosZ;
    float fRotX;
    float fRotY;
    float fRotZ;
    float fCameraPosX;
    float fCameraPosY;
    float fCameraPosZ;
    float fCameraRotX;
    float fCameraRotY;
    float fCameraRotZ;
    char sComment[1300];
};

}  // namespace BSGameComment
