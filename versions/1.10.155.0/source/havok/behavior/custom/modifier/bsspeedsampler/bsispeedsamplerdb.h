#pragma once

class BSISpeedSamplerDB;
class hkbContext;

class BSISpeedSamplerDB {
protected:
    virtual ~BSISpeedSamplerDB();
private:
    virtual float QuerySpeedImpl(const hkbContext &, int, float, float) const = 0;
public:
    static float QuerySpeed(const hkbContext &, int, float, float);
private:
    BSISpeedSamplerDB(const BSISpeedSamplerDB &);
protected:
    BSISpeedSamplerDB();
    static void SetInstance(BSISpeedSamplerDB *);
private:
    BSISpeedSamplerDB & operator=(const BSISpeedSamplerDB &);
    static BSISpeedSamplerDB * pInstanceS;
};
