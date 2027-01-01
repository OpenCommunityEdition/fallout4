#pragma once
#include <memory>
#include "bscore/bsstring.h"

template <class T, int U> class DynamicMemoryManagementPol;
namespace BSPlatform { class BSLegalDocument; }
namespace bnet { class LegalDocument; }

namespace BSPlatform {

class BSLegalDocument {
public:
    enum DocumentType {
        LEGAL_TERMS_OF_SERVICE,
        LEGAL_CODE_OF_CONDUCT,
        LEGAL_PRIVACY_POLICY,
        LEGAL_EULA,
        LEGAL_BETA,
        LEGAL_OTHER,
    };
    BSLegalDocument(BSPlatform::BSLegalDocument && rhs);
    BSLegalDocument(const BSPlatform::BSLegalDocument & rhs);
    BSLegalDocument(const bnet::LegalDocument & rhs);
    BSLegalDocument();
    BSPlatform::BSLegalDocument & operator=(BSPlatform::BSLegalDocument && rhs);
    BSPlatform::BSLegalDocument & operator=(const BSPlatform::BSLegalDocument & rhs);
    int QDocumentId() const { return iDocumentId; }
    BSPlatform::BSLegalDocument::DocumentType QType() const { return eType; }
    const char * QName() const { return sInternalName.QString(); }
    const char * QBody() const { return &upBody[0] ? &upBody[0] : ""; }
    void SetDocument(const bnet::LegalDocument & arLegalDocument);
    void Clear();
private:
    BSPlatform::BSLegalDocument::DocumentType GetDocumentType(const char * apTypeString) const;
public:
    static const int INVALID_DOCUMENT_ID;
private:
    int iDocumentId;  // 0x0
    BSPlatform::BSLegalDocument::DocumentType eType;  // 0x4
    BSStringT<char, -1, DynamicMemoryManagementPol> sInternalName;  // 0x8
    BSStringT<char, -1, DynamicMemoryManagementPol> sInternalType;  // 0x18
    BSStringT<char, -1, DynamicMemoryManagementPol> sInternalURL;  // 0x28
    std::unique_ptr<char[0], std::default_delete<char[0]> > upBody;  // 0x38
};

}  // namespace BSPlatform
