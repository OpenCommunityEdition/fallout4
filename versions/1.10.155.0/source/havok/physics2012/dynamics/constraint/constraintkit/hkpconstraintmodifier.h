#pragma once

class hkpGenericConstraintDataParameters;

class hkpConstraintModifier {
public:
    virtual ~hkpConstraintModifier();
    virtual void modify(hkpGenericConstraintDataParameters &, int);
};
