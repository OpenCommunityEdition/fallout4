#pragma once
#include "bscore/bstsingleton.h"
#ifdef BETAVERSION
#include "bscore/bstarray.h"
class BSTArrayHeapAllocator;
#endif

class BGSAIOperationsMeter;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class BGSAIOperationsMeter : public BSTSingletonSDM<BGSAIOperationsMeter, BSTSingletonSDMOpStaticBuffer> {
public:
    BGSAIOperationsMeter();
    void NewFrame();
    bool CheckPermissionForPathing();
    void LogPathing();
    bool CheckAndLogPermissionForPathing();
    bool CheckPermissionForEnumRefs();
    void LogEnumRefs();
    bool CheckAndLogPermissionForEnumRefs();
    void LogUpdateDetection();
    bool CheckPermissionForUpdateDetection();
    void LogWanderPointsTried(unsigned int auiPointsTried);
private:
    unsigned int uiPathRequestsAllowedThisFrame;  // 0x4
    unsigned int uiPathRequestsAllowedPerFrame;  // 0x8
    unsigned int uiPathRequestsDeniedThisFrame;  // 0xc
    unsigned int uiPathRequestsUnskippableThisFrame;  // 0x10
    unsigned int uiPathRequestsDeniedTotal;  // 0x14
    unsigned int uiMaxPathRequestsAllowed;  // 0x18
    unsigned int uiEnumRefsAllowedThisFrame;  // 0x1c
    unsigned int uiEnumRefsAllowedPerFrame;  // 0x20
    unsigned int uiEnumRefsDeniedThisFrame;  // 0x24
    unsigned int uiEnumRefsDeniedTotal;  // 0x28
    unsigned int uiUpdateDetectionsAllowedThisFrame;  // 0x2c
    unsigned int uiUpdateDetectionsAllowedPerFrame;  // 0x30
    unsigned int uiWanderRequestsMade;  // 0x34
    unsigned int uiWanderExpensiveRequestsMade;  // 0x38
    unsigned int uiWanderPointsTried;  // 0x3c
    unsigned int uiWanderWorstNumberOfPointsTried;  // 0x40
#ifdef BETAVERSION
    BSTArray<unsigned int, BSTArrayHeapAllocator> ucFramesWithNPathRequestsAllowed;  // 0x48
    BSTArray<unsigned int, BSTArrayHeapAllocator> ucFramesWithNPathRequestsDenied;  // 0x60
#endif
};
