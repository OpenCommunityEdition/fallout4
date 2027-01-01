#pragma once
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"

class BSTArrayHeapAllocator;
template <class T, int U> class DynamicMemoryManagementPol;

namespace BSPlatform {

class BSBNetAccountInfo {
public:
    BSBNetAccountInfo();
    const char * QEmailAddress() const { return sEmailAddress.QString(); }
    void SetEmailAddress(const char * apEmailAddress) { sEmailAddress.Set(apEmailAddress, 0); }
    const char * QUsername() const { return sUsername.QString(); }
    void SetUsername(const char * apUsername) { sUsername.Set(apUsername, 0); }
    bool QNewsOptIn() const { return bNewsOptIn; }
    void SetNewsOptIn(bool abNewsOptIn) { bNewsOptIn = abNewsOptIn; }
    bool QCoppaCompliant() const { return bCoppaCompliant; }
    void SetCoppaCompliant(bool abCoppaCompliant) { bCoppaCompliant = abCoppaCompliant; }
    void AcceptLegalDocument(int aiDocumentId);
    void GetAcceptedLegalDocuments(BSTArray<int, BSTArrayHeapAllocator> & arAcceptedDocuments) const;
    void Clear();
    bool ValidForQuickCreate() const;
private:
    BSStringT<char, -1, DynamicMemoryManagementPol> sEmailAddress;  // 0x0
    BSStringT<char, -1, DynamicMemoryManagementPol> sUsername;  // 0x10
    bool bNewsOptIn;  // 0x20
    bool bCoppaCompliant;  // 0x21
    BSTArray<int, BSTArrayHeapAllocator> AcceptedLegalDocuments;  // 0x28
};

}  // namespace BSPlatform
