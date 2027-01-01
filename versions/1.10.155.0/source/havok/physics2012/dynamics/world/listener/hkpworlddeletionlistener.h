#pragma once

class hkpWorld;

class hkpWorldDeletionListener {
public:
    virtual ~hkpWorldDeletionListener() {}
    virtual void worldDeletedCallback(hkpWorld *) = 0;
    virtual void worldRemoveAllCallback(hkpWorld *) {}
};
