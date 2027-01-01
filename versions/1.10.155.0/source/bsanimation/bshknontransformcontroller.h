#pragma once
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BShkNonTransformController;
class NiAVObject;
class NiRefObject;
class hkStringPtr;
class hkbGeneratorOutput;

class BShkNonTransformController {
public:
    class ConstructionInfo {
    public:
        ConstructionInfo(const hkStringPtr &arName) : rName(arName) {}
        void ClearStrings() {
            cTargetA[0] = 0;
            cParamA[0] = 0;
            cTypeA[0] = 0;
        }
    protected:
        void ParseName();
        static bool SetString(char * apDest, const char * apSource, unsigned int auiCount, unsigned int auiSize);
    private:
        void operator=(const BShkNonTransformController::ConstructionInfo &);
    public:
        const hkStringPtr & rName;  // 0x0
        NiAVObject * pRoot;  // 0x8
        unsigned int uiSource;  // 0x10
        char cTypeA[32];  // 0x14
        char cParamA[32];  // 0x34
        char cTargetA[64];  // 0x54
    };
    virtual ~BShkNonTransformController() {}
    virtual bool Init(BShkNonTransformController::ConstructionInfo & arCInfo) {
        uiSource = arCInfo.uiSource;
        FindTarget(arCInfo.cTargetA, arCInfo.pRoot);
        return true;
    }
    virtual void Sync(const hkbGeneratorOutput &) = 0;
    virtual bool FindTarget(const char * apName, NiAVObject * apRoot);
    BShkNonTransformController() : uiSource(0) {}
    const NiPointer<NiRefObject> & QTarget() const { return spTarget; }
    const unsigned int QSource() const { return uiSource; }
    static BShkNonTransformController * Create(BShkNonTransformController::ConstructionInfo & arInfo);
    static BShkNonTransformController * Create(const hkStringPtr & arName, unsigned int auiSource, NiAVObject * apRoot);
    static bool GetParamString(const hkStringPtr &, char *, unsigned int);
    bool FindTarget(const BShkNonTransformController::ConstructionInfo & arCInfo) { return FindTarget(arCInfo.cTargetA, arCInfo.pRoot); }
protected:
    unsigned int uiSource;  // 0x8
    NiPointer<NiRefObject> spTarget;  // 0x10
};
