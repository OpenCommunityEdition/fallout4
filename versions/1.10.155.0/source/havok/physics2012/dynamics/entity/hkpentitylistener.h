#pragma once

class hkpEntity;

class hkpEntityListener {
public:
    virtual ~hkpEntityListener();
    virtual void entityAddedCallback(hkpEntity *);
    virtual void entityRemovedCallback(hkpEntity *);
    virtual void entityShapeSetCallback(hkpEntity *);
    virtual void entitySetMotionTypeCallback(hkpEntity *);
    virtual void entityDeletedCallback(hkpEntity *);
};
