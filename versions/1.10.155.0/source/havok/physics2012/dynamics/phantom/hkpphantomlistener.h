#pragma once

class hkpPhantom;

class hkpPhantomListener {
public:
    virtual ~hkpPhantomListener();
    virtual void phantomAddedCallback(hkpPhantom *);
    virtual void phantomRemovedCallback(hkpPhantom *);
    virtual void phantomShapeSetCallback(hkpPhantom *);
    virtual void phantomDeletedCallback(hkpPhantom *);
};
