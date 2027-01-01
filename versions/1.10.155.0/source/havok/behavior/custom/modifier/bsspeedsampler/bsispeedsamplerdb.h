#pragma once

class BSISpeedSamplerDB;
class hkbContext;

class BSISpeedSamplerDB {
protected:
    virtual ~BSISpeedSamplerDB();
private:
    virtual float QuerySpeedImpl(const hkbContext &, int, float, float) const = 0;
public:
    static float QuerySpeed(const hkbContext &arHkbContext, int aiValue, float afValue, float afValue2) {
        if (pInstanceS)
            return pInstanceS->QuerySpeedImpl(arHkbContext, aiValue, afValue, afValue2);
        return afValue2;
    }
private:
    BSISpeedSamplerDB(const BSISpeedSamplerDB &);
protected:
    BSISpeedSamplerDB();
    static void SetInstance(BSISpeedSamplerDB *);
private:
    BSISpeedSamplerDB & operator=(const BSISpeedSamplerDB &);
    static BSISpeedSamplerDB * pInstanceS;
};
