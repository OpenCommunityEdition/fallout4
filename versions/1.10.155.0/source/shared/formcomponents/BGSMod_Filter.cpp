#include <stdio.h>
#include "bscore/bsstring.h"
#include "bscore/bststaticprimitivearray.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsmod_filter.h"
#include "shared/formcomponents/bgsmod_filter.local.h"

namespace BGSMod { namespace Filter {

Data *Data::CreateAndLoad(TESFile *apFile) {
    unsigned int uisize = apFile->GetChunkSize();
    Data *parray = Create(uisize, nullptr);
    apFile->GetChunkData(parray->QBuffer());
    return parray;
}

Data *Data::Create(unsigned int auiSize, const char *apSource) {
    return static_cast<Data *>(BSTStaticPrimitiveArray<char>::Create(auiSize, apSource));
}

template <class T, int U>
Stack<T, U>::Stack() : uiCount(0) {}

template <class T, int U>
unsigned int Stack<T, U>::QCount() const {
    return uiCount;
}

template <class T, int U>
void Stack<T, U>::Push(T aValue) {
    StackA[uiCount++] = aValue;
}

template <class T, int U>
T Stack<T, U>::Pop() {
    return uiCount ? StackA[--uiCount] : T(0);
}

template <int iBufferSize>
Compiler<iBufferSize>::Compiler() : uiLength(0) {}

template <int iBufferSize>
const Data *Compiler<iBufferSize>::Run(const char *apString) {
    Stack<OP, 64> logicStack;
    TOK_RESULTS eres = TR_DONE;
    char operand0A[128];
    char operand1A[128];
    char opA[128];
    char tmpA[128];
    Reset();
    auto popLogic = [this, &logicStack]() {
        while (logicStack.QCount()) {
            OP eop = logicStack.Pop();
            if (eop != OP_SPAREN && eop != OP_EPAREN && eop != OP_NONE)
                Push(eop);
            if (eop != OP_NOT && eop != OP_EPAREN)
                break;
        }
    };

    for (const char *pstring = GetToken(apString, operand0A, eres); eres == TR_NEXT; pstring = GetToken(pstring, operand0A, eres)) {
        OP eop = GetLogic(operand0A);
        if (eop != OP_NONE) {
            logicStack.Push(eop);
        } else {
            OP eoperand0Type;
            ScanAndType(operand0A, tmpA, eoperand0Type);
            if (eoperand0Type == OP_STRING) {
                pstring = GetToken(pstring, opA, eres);
                if (eres == TR_NEXT) {
                    pstring = GetToken(pstring, operand1A, eres);
                    if (eres == TR_NEXT) {
                        eop = GetOp(opA);
                        if (eop == OP_NONE)
                            continue;
                        Push(operand0A);
                        OP eoperand1Type;
                        const char *pnext = ScanAndType(operand1A, tmpA, eoperand1Type);
                        if (eoperand1Type != OP_NONE) {
                            Push(eoperand1Type, tmpA);
                            if (eop == OP_WITHIN) {
                                if (pnext) {
                                    OP eoperand2Type;
                                    ScanAndType(pstring, tmpA, eoperand2Type);
                                    if (eoperand1Type == eoperand2Type)
                                        Push(eoperand2Type, tmpA);
                                    else
                                        eres = TR_ERROR;
                                } else {
                                    eres = TR_ERROR;
                                }
                            }
                        } else {
                            eres = TR_ERROR;
                        }
                        Push(eop);
                    }
                    if (eres != TR_ERROR)
                        popLogic();
                }
            }
        }
    }
    if (eres != TR_ERROR)
        popLogic();
    return uiLength ? Data::Create(uiLength, pBuffer) : nullptr;
}

template <int iBufferSize>
void Compiler<iBufferSize>::Reset() {
    uiLength = 0;
}

template <int iBufferSize>
bool Compiler<iBufferSize>::Push(OP aeType, const char *apValue) {
    bool bres = false;
    switch (aeType) {
    case OP_STRING:
        Push(apValue);
        bres = true;
        break;
    case OP_INT: {
        int ivalue;
        int ires = sscanf_s(apValue, "%d", &ivalue);
        if (ires == 1) {
            Push(ivalue);
            bres = true;
        }
        break;
    }
    case OP_FLOAT: {
        float fvalue;
        int ires = sscanf_s(apValue, "%f", &fvalue);
        if (ires == 1) {
            Push(fvalue);
            bres = true;
        }
        break;
    }
    }
    return bres;
}

template <int iBufferSize>
void Compiler<iBufferSize>::Push(OP aeValue) {
    _Push(static_cast<short>(aeValue));
}

template <int iBufferSize>
bool Compiler<iBufferSize>::Push(const char *apValue) {
    bool bres = true;
    _Push(OP_STRING);
    // The length is even, and includes the end of the string.
    unsigned int uilen = (BSstrlen(apValue) + 2) & ~1;
    if (uilen > 0xFFFF)
        bres = false;
    _Push(static_cast<short>(uilen));
    char *pdest = _Alloc(uilen);
    if (pdest)
        BSstrcpy(pdest, uilen, apValue);
    else
        bres = false;
    return bres;
}

template <int iBufferSize>
bool Compiler<iBufferSize>::Push(float afValue) {
    bool bres = true;
    afValue *= 100.0f;
    if (afValue > 65535.0f || afValue < -65535.0f)
        bres = false;
    _Push(OP_FLOAT);
    _Push(static_cast<short>(afValue));
    return bres;
}

template <int iBufferSize>
bool Compiler<iBufferSize>::Push(int aiValue) {
    bool bres = true;
    if (aiValue > 65535 || aiValue < -65535)
        bres = false;
    _Push(OP_INT);
    _Push(static_cast<short>(aiValue));
    return bres;
}

template <int iBufferSize>
bool Compiler<iBufferSize>::_Push(short asValue) {
    bool bres = uiLength < iBufferSize;
    if (bres) {
        *reinterpret_cast<short *>(pBuffer + uiLength) = asValue;
        uiLength += sizeof(short);
    }
    return bres;
}

template <int iBufferSize>
char *Compiler<iBufferSize>::_Alloc(unsigned int auiSize) {
    char *pcurrent = pBuffer + uiLength;
    if (uiLength < iBufferSize) {
        unsigned int uinewLen = uiLength + auiSize;
        if (uinewLen > iBufferSize)
            return nullptr;
        uiLength = uinewLen;
        return pcurrent;
    }
    return nullptr;
}

template <int iBufferSize>
const char *Compiler<iBufferSize>::ScanAndType(const char *apString, char *apDest, OP &arType) {
    bool bdone = false;
    bool bquote = false;
    arType = OP_NONE;
    while (!bdone) {
        char c = *apString++;
        switch (arType) {
        case OP_NONE:
            if (c == 0) {
                apString = nullptr;
                bdone = true;
            } else if (c == ',') {
                c = 0;
                bdone = true;
            } else if (c == '-') {
                arType = OP_INT;
            } else if (c >= '0' && c <= '9') {
                arType = OP_INT;
            } else if (c == '"') {
                arType = OP_STRING;
                bquote = true;
                continue;
            } else if ((c == 't' || c == 'T') && BSstrnicmp(apString, "rue", 3) == 0) {
                c = '1';
                arType = OP_INT;
                apString += 3;
            } else if ((c == 'f' || c == 'F') && BSstrnicmp(apString, "alse", 4) == 0) {
                c = '0';
                arType = OP_INT;
                apString += 4;
            } else {
                arType = OP_STRING;
            }
            break;
        case OP_INT:
            if (c == 0) {
                apString = nullptr;
                bdone = true;
            } else if (c == ',') {
                c = 0;
                bdone = true;
            } else if (c == '.') {
                arType = OP_FLOAT;
            } else if (c < '0' || c > '9') {
                arType = OP_NONE;
                c = 0;
                bdone = true;
            }
            break;
        case OP_FLOAT:
            if (c == 0) {
                apString = nullptr;
                bdone = true;
            } else if (c == ',') {
                c = 0;
                bdone = true;
            } else if (c < '0' || c > '9') {
                arType = OP_NONE;
                c = 0;
                bdone = true;
            }
            break;
        case OP_STRING:
            if (bquote) {
                if (c == 0) {
                    arType = OP_NONE;
                    bdone = true;
                } else if (c == '"') {
                    bquote = false;
                    c = 0;
                    bdone = true;
                }
            } else if (c == 0) {
                apString = nullptr;
                bdone = true;
            }
            break;
        }
        *apDest++ = c;
    }
    if (arType == OP_NONE)
        apString = nullptr;
    return apString;
}

template <int iBufferSize>
const char *Compiler<iBufferSize>::GetToken(const char *apString, char *apToken, TOK_RESULTS &arResult) {
    BSASSERT(601, apToken, "No token buffer");
    arResult = TR_DONE;
    unsigned int uisize = 0;
    if (apString) {
        for (; *apString; ++apString) {
            if (*apString != ' ' && *apString != '\t')
                break;
        }
        for (char c = *apString++; c; c = *apString++) {
            if (c == ' ' || c == '\t')
                break;
            if ((c == '(' || c == ')') && uisize) {
                --apString;
                break;
            }
            arResult = TR_NEXT;
            apToken[uisize++] = c;
            if (c == '(' || c == ')')
                break;
        }
    }
    apToken[uisize] = 0;
    return arResult == TR_NEXT ? apString : nullptr;
}

template <int iBufferSize>
OP Compiler<iBufferSize>::GetLogic(const char *apString) {
    OP eres = OP_NONE;
    if (apString[1] == 0) {
        switch (apString[0]) {
        case '&':
            eres = OP_AND;
            break;
        case '|':
            eres = OP_OR;
            break;
        case '!':
            eres = OP_NOT;
            break;
        case '(':
            eres = OP_SPAREN;
            break;
        case ')':
            eres = OP_EPAREN;
            break;
        }
    }
    return eres;
}

template <int iBufferSize>
OP Compiler<iBufferSize>::GetOp(const char *apString) {
    OP eres = OP_NONE;
    switch (apString[1]) {
    case 0:
        switch (apString[0]) {
        case '<':
            eres = OP_LT;
            break;
        case '=':
            eres = OP_EQ;
            break;
        case '>':
            eres = OP_GT;
            break;
        }
        break;
    case '=':
        switch (apString[0]) {
        case '<':
            eres = OP_LE;
            break;
        case '>':
            eres = OP_GE;
            break;
        }
        break;
    case '<':
        if (apString[0] == '>')
            eres = OP_WITHIN;
        break;
    case '>':
        if (apString[0] == '<')
            eres = OP_NE;
        break;
    }
    return eres;
}

Reader::Reader() : pData(0), uiDataPos(0) {}

}}  // namespace BGSMod::Filter

bool BGSMod::Filter::Reader::HasData() const {
    return pData ? uiDataPos < pData->QSize() : false;
}

namespace BGSMod { namespace Filter {

void Reader::Init(const Data *apData) {
    pData = apData;
    uiDataPos = 0;
}

void Reader::Pop(float &arDest) {
    arDest = _Pop() * 0.01f;
}

void Reader::Pop(int &arDest) {
    arDest = _Pop();
}

void Reader::Pop(OP &arDest) {
    arDest = static_cast<OP>(_Pop());
}

const char *Reader::PopString() {
    unsigned int uisize = _Pop();
    return _Get(uisize);
}

unsigned int Reader::PopPropertyI() {
    unsigned int uires = 0xFFFFFFFF;
    const char *pproperty = PopString();
    if (pproperty)
        uires = *reinterpret_cast<const unsigned short *>(pproperty);
    return uires;
}

const char *Reader::_Get(unsigned int auiSize) {
    const char *pres = pData->QBuffer() + uiDataPos;
    uiDataPos += auiSize;
    return pres;
}

short Reader::_Pop() {
    short sres = 0;
    if (uiDataPos < pData->QSize())
        sres = *reinterpret_cast<const short *>(_Get(sizeof(short)));
    return sres;
}

Tester::Tester(const TestInput &arInput) : rInput(arInput) {}

const Data *Compile(const char *apSource) {
    const Data *pdata = nullptr;
    if (apSource) {
        Compiler<2048> comp;
        pdata = comp.Run(apSource);
    }
    return pdata;
}

void Source::InitializeDataComponent() {
    cBuffer.Set("", 0);
}

void Source::ClearDataComponent() {
    cBuffer.Set("", 0);
}

void Source::CopyComponent(BaseFormComponent *apCompareFC) {
    cBuffer.Set(static_cast<Source *>(apCompareFC)->cBuffer.QString(), 0);
}

}}  // namespace BGSMod::Filter
