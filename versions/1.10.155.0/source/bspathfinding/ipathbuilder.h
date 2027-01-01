#pragma once
#include "bscore/bstsingleton.h"

class BSPathingLocation;
class NullPathBuilderTracker;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriLocation;
template <class T> class BSScrapArray;

class IPathBuilder {
public:
    virtual ~IPathBuilder();
    virtual bool BuildPath() = 0;
    virtual bool CheckSearchFinished() const = 0;
    IPathBuilder() {}
};

class IPathBuilderTracker {
public:
    virtual ~IPathBuilderTracker();
private:
    virtual void TrackMessageWithPathingLocation(const BSPathingLocation &, unsigned int, const char *, char *) = 0;
    virtual void TrackMessage(unsigned int, const char *, char *) = 0;
    virtual void TrackNavmeshSearchResult(const BSScrapArray<BSFastNavmeshTriLocation> &, const BSScrapArray<BSFastNavmeshEdgeHandle> &) = 0;
public:
    IPathBuilderTracker() {}
    void Message(const char * apFormatString, ...);
    void Warning(const char * apFormatString, ...);
    void Error(const char * apFormatString, ...);
    void MessageWithPathingLocation(const BSPathingLocation & arLocation, const char * apFormatString, ...);
    void NavmeshSearchResult(const BSScrapArray<BSFastNavmeshTriLocation> & arNodeArray, const BSScrapArray<BSFastNavmeshEdgeHandle> & arLinkArray);
};

class NullPathBuilderTracker : public IPathBuilderTracker, public BSTSingletonImplicit<NullPathBuilderTracker> {
public:
    NullPathBuilderTracker() {}
    virtual ~NullPathBuilderTracker();
    virtual void TrackMessageWithPathingLocation(const BSPathingLocation &, unsigned int, const char *, char *);
    virtual void TrackMessage(unsigned int, const char *, char *);
    virtual void TrackNavmeshSearchResult(const BSScrapArray<BSFastNavmeshTriLocation> &, const BSScrapArray<BSFastNavmeshEdgeHandle> &);
};
