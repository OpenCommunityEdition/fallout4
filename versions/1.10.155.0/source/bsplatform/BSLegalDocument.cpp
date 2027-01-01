#include <string.h>
#include "bscore/bsstring.h"
#include "bsplatform/bslegaldocument.h"

BSPlatform::BSLegalDocument::DocumentType BSPlatform::BSLegalDocument::GetDocumentType(const char *apTypeString) const {
    DocumentType edocumentType = LEGAL_OTHER;
    if (apTypeString && *apTypeString) {
        if (!BSstricmp(apTypeString, "ToS"))
            return LEGAL_TERMS_OF_SERVICE;
        if (!BSstricmp(apTypeString, "CoC"))
            return LEGAL_CODE_OF_CONDUCT;
        if (!BSstricmp(apTypeString, "PP"))
            return LEGAL_PRIVACY_POLICY;
        if (!BSstricmp(apTypeString, "EULA"))
            return LEGAL_EULA;
        if (!BSstricmp(apTypeString, "BETA"))
            edocumentType = LEGAL_BETA;
    }
    return edocumentType;
}
