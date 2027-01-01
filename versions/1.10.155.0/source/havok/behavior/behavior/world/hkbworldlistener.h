#pragma once

class hkbBehaviorGraph;
class hkbCharacter;
class hkbEvent;
class hkbWorld;

class hkbWorldListener {
public:
    virtual ~hkbWorldListener() {}
    virtual void characterAddedCallback(hkbCharacter *) {}
    virtual void characterRemovedCallback(hkbCharacter *) {}
    virtual void characterBehaviorChangedCallback(hkbCharacter *, hkbBehaviorGraph *) {}
    virtual void activeNodesChangedCallback(hkbCharacter *) {}
    virtual void characterActivatedCallback(hkbCharacter *) {}
    virtual void characterDeactivatedCallback(hkbCharacter *) {}
    virtual void eventRaisedCallback(hkbCharacter *, const hkbEvent &, bool) {}
    virtual void postGenerateCallback(hkbCharacter *, float) {}
    virtual void postLinkCallback(hkbCharacter *, hkbBehaviorGraph *) {}
    virtual void worldDeletedCallback(hkbWorld *) {}
};
