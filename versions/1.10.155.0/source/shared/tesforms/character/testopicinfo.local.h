#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

class BSFixedString;
class BSFixedStringCS;

namespace {

struct OLD_TOPIC_INFO_COMPAT {
    char type;
    char nextSpeaker;
    unsigned short usFlags;
    float fTimeUntilReset;
};

class TopicResultCallBack : public REFREventCallbacks::IEventCallback {
protected:
    TopicResultCallBack(const TopicResultCallBack &);
public:
    TopicResultCallBack();
    virtual void operator()();
protected:
    TopicResultCallBack &operator=(const TopicResultCallBack &);
    virtual const BSFixedString &GetType() const;
public:
    static const BSFixedString sCallbackTypeC;
};

class PADataVisitor {
    virtual BSContainer::ForEachResult VisitStringsImpl(const BSFixedString &, const BSFixedStringCS &, const BSFixedString &) = 0;
public:
    PADataVisitor();
    void VisitEachPlayerAddress();
};

class PAFinder : public PADataVisitor {
    PAFinder(const PAFinder &);
public:
    PAFinder(const BSFixedString &, BSFixedStringCS &, BSFixedString &);
    bool QFound() const;
private:
    PAFinder &operator=(const PAFinder &);
    virtual BSContainer::ForEachResult VisitStringsImpl(const BSFixedString &, const BSFixedStringCS &, const BSFixedString &);
    BSScrapArray<BSFixedString> SearchNamesA;
    BSFixedStringCS &rOutDisplayName;
    BSFixedString &rOutFileName;
    int BestMatch;
    bool bFound;
};

}
