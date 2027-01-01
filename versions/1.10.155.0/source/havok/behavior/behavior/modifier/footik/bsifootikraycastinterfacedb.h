#pragma once

class BSIFootIkRaycastInterfaceDB;
class hkbCharacter;
class hkbSpatialQueryInterface;

class BSIFootIkRaycastInterfaceDB {
protected:
    virtual ~BSIFootIkRaycastInterfaceDB() {}
private:
    virtual hkbSpatialQueryInterface * RequestImpl(const hkbCharacter *) = 0;
    virtual float GetPhysicsToAnimConversionImpl() const = 0;
public:
    static hkbSpatialQueryInterface *Request(const hkbCharacter *apHkbCharacter) {
        if (pInstanceS)
            return pInstanceS->RequestImpl(apHkbCharacter);
        return 0;
    }
    static float GetPhysicsToAnimConversion() {
        if (pInstanceS)
            return pInstanceS->GetPhysicsToAnimConversionImpl();
        return 1.0f;
    }
private:
    BSIFootIkRaycastInterfaceDB(const BSIFootIkRaycastInterfaceDB &);
protected:
    BSIFootIkRaycastInterfaceDB() {}
    static void SetInstance(BSIFootIkRaycastInterfaceDB * apInstance) { pInstanceS = apInstance; }
private:
    BSIFootIkRaycastInterfaceDB & operator=(const BSIFootIkRaycastInterfaceDB &);
    static BSIFootIkRaycastInterfaceDB * pInstanceS;
};
