#pragma once
#include "bscore/bsassert.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentrydb.h"

namespace BSResource {

// Whether the data of an entry can be used.
template <class T, class DB>
bool QAvailable(const RHandleType<T, DB> &arHandle) {
    bool bresult = false;
    if (arHandle) {
        unsigned int uicurrstate = arHandle->QCtrl() & RS_MASK;
        bresult = uicurrstate == RS_AVAILABLE || uicurrstate == RS_RELEASING;
    }
    return bresult;
}

// Whether an entry is still on its way.
template <class T, class DB>
bool QBusy(const RHandleType<T, DB> &arHandle) {
    bool bresult = false;
    if (arHandle) {
        unsigned int uicurrstate = arHandle->QCtrl() & RS_MASK;
        bresult = uicurrstate == RS_SEARCHING || uicurrstate == RS_LOADING;
    }
    return bresult;
}

template <class T, class DB>
bool QFailed(const RHandleType<T, DB> &arHandle) {
    if (arHandle) {
        unsigned int uicurrstate = arHandle->QCtrl() & RS_MASK;
        if (uicurrstate == RS_FAILED || uicurrstate == RS_NON_EXISTENT)
            return true;
    }
    return false;
}

// Makes another handle of the same entry.
template <class T, class DB>
void Replicate(RHandleType<T, DB> &arDest, const RHandleType<T, DB> &arSource) {
    arDest = arSource ? RHandleType<T, DB>(arSource->Replicate()) : RHandleType<T, DB>();
}

// Writes the name of a file with its folder to the buffer, and returns where it starts.
const char *PrepareName(char *apBuffer, unsigned int auiSize, const char *apNameText, const char *apPrefix);

class NameContext {
public:
    NameContext(const char *apNameText, const char *apPrefix) : pName(PrepareName(cBuff, sizeof(cBuff), apNameText, apPrefix)) {}

    const char *QName() const { return pName; }

protected:
    ~NameContext() {}

private:
    NameContext();
    NameContext(const NameContext &);
    NameContext &operator=(const NameContext &);

    char cBuff[260];
    const char *pName;
};

// Calls the functor with each of the names in a list with commas.
template <class FunctorType>
void TraverseNameTextList(const char *apNameTextList, const FunctorType &arFunctor) {
    const char *pcurr = apNameTextList;
    char *pdest = 0;
    int c = 0;
    enum { SKIP_SPACE, COPY_NAME, DONE } emode = SKIP_SPACE;
    BSASSERT(162, pcurr, "Must pass a non-null string");
    char name[260];
    while (emode != DONE) {
        switch (emode) {
        case SKIP_SPACE:
            c = *pcurr++;
            if (!c) {
                emode = DONE;
            } else if (c != '\t' && c != ' ') {
                emode = COPY_NAME;
                pdest = name;
            }
            break;
        case COPY_NAME:
            switch (c) {
            case 0:
                *pdest = 0;
                arFunctor(name);
                emode = DONE;
                break;
            case ',':
                *pdest = 0;
                arFunctor(name);
                emode = SKIP_SPACE;
                break;
            default:
                *pdest++ = static_cast<char>(c);
                c = *pcurr++;
                break;
            }
            break;
        default:
            BSASSERT(202, false, "Illegal mode");
            break;
        }
    }
}

}  // namespace BSResource
