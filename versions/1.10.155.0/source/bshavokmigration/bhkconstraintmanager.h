#pragma once

class NiCloningProcess;
class NiStream;
class hkTransformf;
class hkpConstraintData;
struct hkConstraintCinfo;
struct hkGenericConstraintCinfo;

class bhkConstraintManager {
public:
    static hkpConstraintData *Create(unsigned int aiType);
    static hkpConstraintData *Clone(hkpConstraintData *apData, NiCloningProcess &arCloneData);
    static hkpConstraintData *LoadBinary(NiStream &arStream);
    static void SaveBinary(NiStream &arStream, hkpConstraintData *apData);
    static void FixConstraint(hkGenericConstraintCinfo &arInfo, hkTransformf &arPoint);
    static const char *GetTypeName(unsigned int aiType);
    static hkConstraintCinfo *GetInfo(unsigned int aiType);
};
