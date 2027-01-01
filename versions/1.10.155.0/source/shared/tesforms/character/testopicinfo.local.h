#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "shared/tesforms/world/tesobjectrefr_events.h"

class BSFixedString;
class BSFixedStringCS;

namespace `anonymous-namespace' {

struct OLD_TOPIC_INFO_COMPAT {
    char type;  // 0x0
    char nextSpeaker;  // 0x1
    unsigned short usFlags;  // 0x2
    float fTimeUntilReset;  // 0x4
};

class TopicResultCallBack : public REFREventCallbacks::IEventCallback {
protected:
    TopicResultCallBack(const `anonymous-namespace'::TopicResultCallBack &);
public:
    TopicResultCallBack();
    virtual void operator()();
protected:
    `anonymous-namespace'::TopicResultCallBack & operator=(const `anonymous-namespace'::TopicResultCallBack &);
    virtual const BSFixedString & GetType() const;
public:
    static const BSFixedString sCallbackTypeC;
};

class PADataVisitor {
    virtual BSContainer::ForEachResult VisitStringsImpl(const BSFixedString &, const BSFixedStringCS &, const BSFixedString &) = 0;
public:
    PADataVisitor();
    void VisitEachPlayerAddress();
};

class PAFinder : public `anonymous-namespace'::PADataVisitor {
    PAFinder(const `anonymous-namespace'::PAFinder &);
public:
    PAFinder(const BSFixedString &, BSFixedStringCS &, BSFixedString &);
    bool QFound() const;
private:
    `anonymous-namespace'::PAFinder & operator=(const `anonymous-namespace'::PAFinder &);
    virtual BSContainer::ForEachResult VisitStringsImpl(const BSFixedString &, const BSFixedStringCS &, const BSFixedString &);
    BSScrapArray<BSFixedString> SearchNamesA;  // 0x8
    BSFixedStringCS & rOutDisplayName;  // 0x28
    BSFixedString & rOutFileName;  // 0x30
    int BestMatch;  // 0x38
    bool bFound;  // 0x3c
};

}  // namespace `anonymous-namespace'
