#pragma once

class BSIFootIkRaycastInterfaceDB;
class hkbCharacter;
class hkbSpatialQueryInterface;

class BSIFootIkRaycastInterfaceDB {
protected:
    virtual ~BSIFootIkRaycastInterfaceDB();
private:
    virtual hkbSpatialQueryInterface * RequestImpl(const hkbCharacter *) = 0;
    virtual float GetPhysicsToAnimConversionImpl() const = 0;
public:
    static hkbSpatialQueryInterface * Request(const hkbCharacter *);
    static float GetPhysicsToAnimConversion();
private:
    BSIFootIkRaycastInterfaceDB(const BSIFootIkRaycastInterfaceDB &);
protected:
    BSIFootIkRaycastInterfaceDB() {}
    static void SetInstance(BSIFootIkRaycastInterfaceDB * apInstance);
private:
    BSIFootIkRaycastInterfaceDB & operator=(const BSIFootIkRaycastInterfaceDB &);
    static BSIFootIkRaycastInterfaceDB * pInstanceS;
};
