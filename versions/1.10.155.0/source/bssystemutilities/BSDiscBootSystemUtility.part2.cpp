#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d8d0
// BSDiscBootSystemUtility::Initialize   bsdiscbootsystemutility.cpp:38
namespace f4m_14292d8e0 {
// Disc-boot settings holder for BSDiscBootSystemUtility.obj
// (this function is BSDiscBootSystemUtility::Initialize, src: PDB 1.10.155).
class BSDiscBootSystemUtility {
public:
    virtual void Unk00();
    virtual void BSDiscBootSystemUtility_Initialize(const char* apcDefaultTitleID, int auiDefaultParentalLevel,
                               bool abAllowDiscEjectChange);
    virtual void Destroy();

    char cTitleID[64];            // src: PDB 1.10.155
    char cLeadTitleID[64];        // src: PDB 1.10.155
    bool bMultilingual;           // src: PDB 1.10.155
    int iParentalLevel;           // src: PDB 1.10.155
    bool bAllowDiscEjectChange;   // src: PDB 1.10.155
    void (*pNotificationCallback)(int);  // src: PDB 1.10.155
    bool bDiscBooted;             // src: PDB 1.10.155
};

// Resets the utility and stores the supplied title id, parental level and eject policy.
void BSDiscBootSystemUtility::BSDiscBootSystemUtility_Initialize(const char* apcDefaultTitleID,
                                            int auiDefaultParentalLevel,
                                            bool abAllowDiscEjectChange) {
    Destroy();
    if (apcDefaultTitleID != nullptr) {
        if (cTitleID[0] == 0) {
            strcpy_s(cTitleID, sizeof(cTitleID), apcDefaultTitleID);
        }
        strcpy_s(cLeadTitleID, sizeof(cLeadTitleID), apcDefaultTitleID);
    }
    if (iParentalLevel == -1) {
        iParentalLevel = auiDefaultParentalLevel;
    }
    bAllowDiscEjectChange = abAllowDiscEjectChange;
}
}   // namespace f4m_14292d8e0

// @f4 0x14292d9b0
// BSDiscBootSystemUtility::`scalar deleting destructor'
namespace f4m_14292d9c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSDiscBootSystemUtility, vtable slot 0 is its scalar deleting destructor)
class BSDiscBootSystemUtility
{
public:
	virtual ~BSDiscBootSystemUtility() {}

	void* BSDiscBootSystemUtility_scalar_deleting_destructor(unsigned int flags);
};

void* BSDiscBootSystemUtility::BSDiscBootSystemUtility_scalar_deleting_destructor(unsigned int flags)
{
	this->BSDiscBootSystemUtility::~BSDiscBootSystemUtility();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14292d9c0
