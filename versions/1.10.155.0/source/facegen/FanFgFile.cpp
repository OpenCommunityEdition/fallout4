#include "f4_common.h"
#include <vector>
#include <new>
#include "MemoryManager.h"
#include <string>
#include <intrin.h>
#include <stdexcept>
#include <xmemory>
#include <string.h>
#include <stdint.h>
#include <xutility>
#include <algorithm>
#include <cstring>
#include "BSTArray.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include "Setting.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x14292ecd0
// FanFgFileDataS::setResiduals   fanfgfile.cpp:40
namespace f4m_14292ece0 {
void operator delete(void* p)
{
    MemoryManager::Instance().Deallocate(p, false);
}

void fr2Assert_f(const char* file, unsigned int line); // fr2Assert

template <class T> class FR2MatrixVTC {
public:
    std::vector<T> data;
    unsigned int nrows;
    unsigned int ncols;

    unsigned int numRows() const { return nrows; }
    unsigned int numCols() const { return ncols; }
    unsigned int numElems() const { return nrows * ncols; }
    void resize(unsigned int r, unsigned int c)
    {
        nrows = r;
        ncols = c;
        data.resize(r * c);
    }
    T& rc(size_t row, size_t col) { return data[row * ncols + col]; }
    const T& rc(size_t row, size_t col) const { return data[row * ncols + col]; }

    FR2MatrixVTC subMatrix(unsigned int r, unsigned int c, unsigned int nr, unsigned int nc) const;
    FR2MatrixVTC operator*(const FR2MatrixVTC& rhs) const;
    FR2MatrixVTC& operator=(const FR2MatrixVTC& rhs)
    {
        if (this != &rhs) {
            const FR2MatrixVTC* __restrict src = &rhs; // Q14: restrict source pointer
            nrows = src->nrows;
            ncols = src->ncols;
            data.resize(nrows * ncols);
            memcpy(&data.front(), &src->data.front(), numElems() * sizeof(T));
        }
        return *this;
    }
};

template <class T> FR2MatrixVTC<T> concatCols(const FR2MatrixVTC<T>& a, const FR2MatrixVTC<T>& b);

struct FanFgResidualS {
    float resOffset;
    float resScale;
    FR2MatrixVTC<float> resMode[2][2];
};

class FanFgFileDataS {
public:
    unsigned int egmKey;
    unsigned int egtKey;
    FR2MatrixVTC<float> coord[2][2];
    std::vector<FanFgResidualS> residualCtrls;
    std::vector<unsigned char> detailTexJpeg;

    void setResiduals(const FR2MatrixVTC<float>& mat);
};

// src: PC_PDB_2019 0x14292ece0
void FanFgFileDataS::setResiduals(const FR2MatrixVTC<float>& mat)
{
    unsigned int numCtrls = mat.numRows();
    if (!(mat.numCols() > 0))
        fr2Assert_f("FanFgFile.cpp", 0x2c);
    if (!(numCtrls > 0))
        fr2Assert_f("FanFgFile.cpp", 0x2d);

    FR2MatrixVTC<float> posCV = concatCols(concatCols(coord[0][0], coord[0][1]), concatCols(coord[1][0], coord[1][1]));
    if (posCV.numRows() != mat.numCols())
        fr2Assert_f("FanFgFile.cpp", 0x35);

    FR2MatrixVTC<float> offsetCV = mat * posCV;

    unsigned int w0 = coord[0][0].numRows();
    unsigned int w1 = coord[0][1].numRows();
    unsigned int w2 = coord[1][0].numRows();
    unsigned int w3 = coord[1][1].numRows();

    residualCtrls.resize(numCtrls);
    unsigned int r = 0;
    for (unsigned int i = 0; i < numCtrls; ++i, ++r) {
        residualCtrls[i].resMode[0][0] = mat.subMatrix(i, 0, 1, w0);
        residualCtrls[i].resMode[0][1] = mat.subMatrix(i, w0, 1, w1);
        residualCtrls[i].resMode[1][0] = mat.subMatrix(i, w0 + w1, 1, w2);
        residualCtrls[i].resMode[1][1] = mat.subMatrix(i, w0 + w1 + w2, 1, w3);
        const float& v = offsetCV.rc(r, 0);
        residualCtrls[i].resOffset = v;
    }
}
}   // namespace f4m_14292ece0

// @f4 0x14292f1b0
// fanIsFgFile   fanfgfile.cpp:84
namespace f4m_14292f1c0 {
class MemoryManager;
void operator delete(void* apMemory);

// The engine's memory manager singleton lives in a static buffer that is set up on first use.
extern char DAT_1438cc980[];           // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;     // MemoryManager uiinitFence

class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// The game replaces the global operator delete with the memory manager's.
inline void operator delete(void* apMemory)
{
    MemoryManager::GetSingleton().Deallocate(apMemory, false);
}


// FaceGen binary file reader (only what this function needs).
class FutBinaryFileC {
public:
    FutBinaryFileC(const std::string& aFileName);
    virtual ~FutBinaryFileC();

    bool isCorrectFileId(const std::string& aFileName);

    std::string m_fileName;
    std::string m_fileId;
};

// src: PC_PDB_2019 0x14292f1c0
bool fanIsFgFile(const std::string& fname)
{
    FutBinaryFileC bfile(std::string("FRFG0001"));
    return bfile.isCorrectFileId(fname);
}
}   // namespace f4m_14292f1c0

// @f4 0x14292f290
// fanReadFgFile   fanfgfile.cpp:187
namespace f4m_14292f2a0 {
extern "C" {
extern const char DAT_142cea648[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void* std_basic_string_assign(void* str, const char* src, unsigned __int64 count);
void MemoryManager_UpdateInitState(void* cbuffer, void* fence);
void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool freeIt);
bool readCoordData_f(void* bfile, unsigned int* egmKey, unsigned int* egtKey,
                   unsigned int* dum1, unsigned int* dum2,
                   void* coordGs, void* coordGa, void* coordTs, void* coordTa);
}

union StringStorage {
    char buf[0x10];
    char* ptr;
};

struct LocalString {
    StringStorage storage;
    size_t len;
    size_t cap;
};

struct FutBinaryFileC {
    char data[0x48];
    FutBinaryFileC(const std::string& fileName);
    virtual bool openForRead(const std::string& fname);
    virtual ~FutBinaryFileC();
};

// src: PDB 1.10.155
template<class T> struct FR2MatrixVTC {
    std::vector<T> data;
    unsigned int nrows;
    unsigned int ncols;
};

// src: PC_PDB_2019 0x14292f2a0
bool fanReadFgFile(std::string const& fname, unsigned int& egmKey, unsigned int& egtKey,
                   FR2MatrixVTC<float>& coordGs, FR2MatrixVTC<float>& coordGa,
                   FR2MatrixVTC<float>& coordTs, FR2MatrixVTC<float>& coordTa)
{
    LocalString fileId;
    fileId.cap = 15;
    fileId.len = 0;
    fileId.storage.buf[0] = 0;

    unsigned int dum1;
    unsigned int dum2;

    std_basic_string_assign(&fileId, DAT_142cea648, 8);
    __nop();
    FutBinaryFileC bfile(reinterpret_cast<const std::string&>(fileId));

    if (fileId.cap >= 0x10) {
        char* oldPtr = fileId.storage.ptr;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldPtr, false);
    }
    fileId.cap = 15;
    fileId.len = 0;
    fileId.storage.buf[0] = 0;

    bool ok;
    if (!bfile.openForRead(fname))
        ok = false;
    else
        ok = readCoordData_f(&bfile, &egmKey, &egtKey, &dum1, &dum2,
                           &coordGs, &coordGa, &coordTs, &coordTa);
    return ok;
}
}   // namespace f4m_14292f2a0

// @f4 0x14292f3f0
// fanReadFgFile   fanfgfile.cpp:211
namespace f4m_14292f400 {
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > Str;

template <class T> class FR2MatrixVTC { char storage[32]; };

class FutBinaryFileC {
public:
    FutBinaryFileC(const Str&);
    virtual ~FutBinaryFileC();
    virtual bool openForRead(const Str&);
private:
    char m_data[72];
};

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];

class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    void Deallocate(void*, bool);
    friend void operator delete(void*) throw();
};

inline void operator delete(void* p) throw()
{
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
}

extern "C" void MemoryManager_UpdateInitState(char*, unsigned int*);
extern "C" void MemoryManager_Deallocate(char*, void*, bool);
extern "C" bool readCoordData_f(void*, unsigned int&, unsigned int&, unsigned int&, unsigned int&,
    FR2MatrixVTC<float>&, FR2MatrixVTC<float>&, FR2MatrixVTC<float>&, FR2MatrixVTC<float>&);

// src: PC_PDB_2019 0x14292f400
bool fanReadFgFile(const Str& fname, unsigned int& egmKey, unsigned int& egtKey, FR2MatrixVTC<float> (* const coord)[2])
{
    FutBinaryFileC bfile(Str("FRFG0001"));
    bool result;
    if (!bfile.openForRead(fname)) {
        result = false;
    } else {
        unsigned int dum1;
        unsigned int dum2;
        result = readCoordData_f(&bfile, egmKey, egtKey, dum1, dum2,
            coord[0][0], coord[0][1], coord[1][0], coord[1][1]);
    }
    return result;
}
}   // namespace f4m_14292f400

// @f4 0x14292f550
// fanReadFgFile   fanfgfile.cpp:235
namespace f4m_14292f560 {
void operator delete(void* p)
{
    MemoryManager::Instance().Deallocate(p, false);
}

class BinaryFile {
public:
    virtual ~BinaryFile();
    virtual bool openForRead(const std::string& name);
    virtual bool openForOverwrite(const std::string& name);
    virtual bool openForUpdate(const std::string& name);
    virtual bool openForAppend(const std::string& name);
    virtual bool writeHeader(const void* header, unsigned int size, unsigned int count);
    virtual bool readHeader(void* header, unsigned int size, unsigned int count);
    virtual bool write(const void* data, unsigned int size, unsigned int count);
    virtual bool read(void* data, unsigned int size, unsigned int count);
    virtual bool seek(long offset);
    virtual void close();
    virtual bool valid() const;
};

class FutBinaryFileC : public BinaryFile {
public:
    std::string m_fname;
    std::string fileId;
    void* fptr;
};

template <class T> class FR2MatrixVTC {
public:
    std::vector<T> data;
    unsigned int nrows;
    unsigned int ncols;

    void resize(int rows, int cols)
    {
        nrows = rows;
        ncols = cols;
        data.resize(rows * cols);
    }
    float lengthSqr() const;
    FR2MatrixVTC& operator=(const FR2MatrixVTC& o)
    {
        if (this != &o) {
            nrows = o.nrows;
            ncols = o.ncols;
            data.resize(nrows * ncols);
            memcpy(&data[0], &o.data[0], (nrows * ncols) * sizeof(T));
        }
        return *this;
    }
};

struct CoordMatrix : public FR2MatrixVTC<float>
{
};

bool readCoordData(BinaryFile& file, unsigned int& egmKey, unsigned int& egtKey, unsigned int& numResiduals, unsigned int& detailTexture, CoordMatrix& coord00, CoordMatrix& coord01, CoordMatrix& coord10, CoordMatrix& coord11);

struct FanFgResidualS {
    float resOffset;
    float resScale;
    FR2MatrixVTC<float> resMode[2][2];
};

struct FanFgFileDataS {
    unsigned int egmKey;
    unsigned int egtKey;
    CoordMatrix coord[2][2];
    std::vector<FanFgResidualS> residualCtrls;
    std::vector<unsigned char> detailTexJpeg;
};


// src: PC_PDB_2019 0x14292f560
bool fanReadFgFile(FutBinaryFileC& file, FanFgFileDataS& fgData)
{
    unsigned int detailTexture;
    unsigned int numResiduals;

    if (!readCoordData(file, fgData.egmKey, fgData.egtKey, numResiduals, detailTexture, fgData.coord[0][0], fgData.coord[0][1], fgData.coord[1][0], fgData.coord[1][1]))
        return false;

    std::vector<short> tmpVect;

    fgData.residualCtrls.clear();
    if (numResiduals != 0) {
        fgData.residualCtrls.resize(numResiduals);
        for (unsigned int i = 0; i < numResiduals; ++i) {
            float total = 0.0f;
            for (int row = 0; row < 2; ++row) {
                for (int col = 0; col < 2; ++col) {
                    unsigned int count = fgData.coord[row][col].nrows;
                    fgData.residualCtrls[i].resMode[row][col].resize(1, count);
                    tmpVect.resize(count);
                    if (!file.read(&tmpVect[0], sizeof(short), count))
                        return false;
                    for (unsigned int k = 0; k < count; ++k)
                    {
                        short s = tmpVect[k];
                        FanFgResidualS& r = fgData.residualCtrls[i];
                        float& dst = r.resMode[row][col].data[k];
                        dst = (float)(s * 0.001);
                    }
                    const FR2MatrixVTC<float>& m = fgData.residualCtrls[i].resMode[row][col];
                    total += m.lengthSqr();
                }
            }
            fgData.residualCtrls[i].resScale = 1.0f / total;
            if (!file.read(&fgData.residualCtrls[i].resOffset, sizeof(float), 1))
                return false;
        }
    }

    fgData.detailTexJpeg.clear();
    if (detailTexture == 1) {
        unsigned int bufferSize;
        if (!file.read(&bufferSize, sizeof(float), 1))
            return false;
        fgData.detailTexJpeg.resize(bufferSize);
        if (!file.read(&fgData.detailTexJpeg[0], sizeof(unsigned char), bufferSize))
            return false;
    }
    return true;
}
}   // namespace f4m_14292f560

// @f4 0x14292f980
// fanReadFgFile   fanfgfile.cpp:314
namespace f4m_14292f990 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// FaceGen units route the global heap to the game's memory manager.
inline void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
inline void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }


// src: PC_PDB_2019 (class and member names)
class FutBinaryFileC {
public:
    explicit FutBinaryFileC(const std::string& fileType);
    virtual ~FutBinaryFileC();
    virtual bool openForRead(const std::string& fname);

    uint8_t pad08[0x50 - 0x08];
};

// src: PC_PDB_2019 (struct name)
struct FanFgFileDataS;

bool fanReadFgFile(FutBinaryFileC& ff, FanFgFileDataS& fgData);

// src: PC_PDB_2019 0x14292f990
bool fanReadFgFile(const std::string& fname, FanFgFileDataS& fgData)
{
    FutBinaryFileC ff(std::string("FRFG0001"));
    const bool bOpened = ff.openForRead(fname);
    if (bOpened)
        fanReadFgFile(ff, fgData);
    return bOpened;
}
}   // namespace f4m_14292f990

// @f4 0x14292fa80
// fanReadFgFromBuffer   fanfgfile.cpp:361
namespace f4m_14292fa90 {
inline void operator delete(void* memory) throw() {
    MemoryManager::Instance().Deallocate(memory, false);
}

template<class T> class FR2MatrixVTC {
public:
    std::vector<T> data;
    unsigned nrows, ncols;
    void resize(int rows, int cols) {
        nrows = rows;
        ncols = cols;
        data.resize(rows * cols);
    }
    T& operator()(size_t row, size_t col) {
        const size_t index = row * ncols + col;
        return (&data.begin()[0])[index];
    }
    float lengthSqr() const;
};
struct FanFgResidualS {
    float resOffset, resScale;
    FR2MatrixVTC<float> resMode[2][2];
};
struct FanFgFileDataS {
    unsigned egmKey, egtKey;
    FR2MatrixVTC<float> coord[2][2];
    std::vector<FanFgResidualS> residualCtrls;
    std::vector<unsigned char> detailTexJpeg;
};

enum FutErrorCodeE { FutReadError = 1, FutInvalidId = 2 };
extern void futSetLastError(FutErrorCodeE err, std::string txt);
typedef std::vector<char>::const_iterator BufferIterator;
// @f4-second-body 0x142931af0
bool readBuffer_f(void* out, unsigned unitSize, unsigned numUnits,
                   BufferIterator& itr, BufferIterator eof) {
    if (static_cast<unsigned>(eof - itr) < unitSize * numUnits) {
        futSetLastError(FutReadError, "string buffer");
        return false;
    }
    char* dst = static_cast<char*>(out);
    for (unsigned i = 0; i < numUnits; ++i)
        for (unsigned j = 0; j < unitSize; ++j)
        {
            *dst++ = *itr;
            ++itr;
        }
    return true;
}

// src: PC_PDB_2019 0x14292fa90
bool fanReadFgFromBuffer(const std::vector<char>& buffer, FanFgFileDataS& fgData) {
    BufferIterator itr = buffer.begin();
    BufferIterator eof = buffer.end();
    std::vector<char> fid;
    fid.resize(9);
    memset(fid.data(), 0, 9);
    if (!readBuffer_f(fid.data(), 1, 8, itr, eof))
        return false;
    if (strcmp(fid.data(), "FRFG0001") != 0) {
        futSetLastError(FutInvalidId, "string buffer");
        return false;
    }

    unsigned numGs, numGa, numTs, numTa, numResiduals, detailTexture;
    if (!readBuffer_f(&fgData.egmKey, 4, 1, itr, eof))
        return false;
    if (!readBuffer_f(&fgData.egtKey, 4, 1, itr, eof))
        return false;
    if (!readBuffer_f(&numGs, 4, 1, itr, eof))
        return false;
    if (!readBuffer_f(&numGa, 4, 1, itr, eof))
        return false;
    if (!readBuffer_f(&numTs, 4, 1, itr, eof))
        return false;
    if (!readBuffer_f(&numTa, 4, 1, itr, eof))
        return false;
    if (!readBuffer_f(&numResiduals, 4, 1, itr, eof))
        return false;
    if (!readBuffer_f(&detailTexture, 4, 1, itr, eof))
        return false;
    fgData.coord[0][0].resize(numGs, 1);
    fgData.coord[0][1].resize(numGa, 1);
    fgData.coord[1][0].resize(numTs, 1);
    fgData.coord[1][1].resize(numTa, 1);

    std::vector<short> tmpVect;
    if (numGs) {
        tmpVect.resize(numGs);
        if (!readBuffer_f(tmpVect.data(), 2, numGs, itr, eof))
            return false;
        for (unsigned j = 0; j < numGs; ++j)
            fgData.coord[0][0](j, 0) = static_cast<float>(tmpVect.begin()[j] * 0.001);
    }
    if (numGa) {
        tmpVect.resize(numGa);
        if (!readBuffer_f(tmpVect.data(), 2, numGa, itr, eof))
            return false;
        for (unsigned j = 0; j < numGa; ++j)
            fgData.coord[0][1](j, 0) = static_cast<float>(tmpVect.begin()[j] * 0.001);
    }
    if (numTs) {
        tmpVect.resize(numTs);
        if (!readBuffer_f(tmpVect.data(), 2, numTs, itr, eof))
            return false;
        for (unsigned j = 0; j < numTs; ++j)
            fgData.coord[1][0](j, 0) = static_cast<float>(tmpVect.begin()[j] * 0.001);
    }
    if (numTa) {
        tmpVect.resize(numTa);
        if (!readBuffer_f(tmpVect.data(), 2, numTa, itr, eof))
            return false;
        for (unsigned j = 0; j < numTa; ++j)
            fgData.coord[1][1](j, 0) = static_cast<float>(tmpVect.begin()[j] * 0.001);
    }

    fgData.residualCtrls.clear();
    if (numResiduals) {
        fgData.residualCtrls.resize(numResiduals);
        for (unsigned i = 0; i < numResiduals; ++i) {
            float sum = 0;
            for (int row = 0; row < 2; ++row) {
                for (int col = 0; col < 2; ++col) {
                    unsigned count = fgData.coord[row][col].nrows;
                    FR2MatrixVTC<float>& mode = fgData.residualCtrls[i].resMode[row][col];
                    mode.resize(1, count);
                    tmpVect.resize(count);
                    if (!readBuffer_f(tmpVect.data(), 2, count, itr, eof))
                        return false;
                    for (unsigned j = 0; j < count; ++j)
                        (&fgData.residualCtrls[i].resMode[row][col].data.begin()[0])[j] = static_cast<float>(tmpVect[j] * 0.001);
                    sum += fgData.residualCtrls.data()[i].resMode[row][col].lengthSqr();
                }
            }
            fgData.residualCtrls[i].resScale = 1.0f / sum;
            if (!readBuffer_f(&fgData.residualCtrls[i].resOffset, 4, 1, itr, eof))
                return false;
        }
    }
    fgData.detailTexJpeg.clear();
    if (detailTexture == 1) {
        unsigned bufSz;
        if (!readBuffer_f(&bufSz, 4, 1, itr, eof))
            return false;
        fgData.detailTexJpeg.resize(bufSz);
        if (!readBuffer_f(fgData.detailTexJpeg.data(), 1, bufSz, itr, eof))
            return false;
    }
    return true;
}
}   // namespace f4m_14292fa90

// @f4 0x142930470
// fanWriteFgFile   fanfgfile.cpp:601
namespace f4m_142930480 {
extern char DAT_1438cc980[];      // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// The engine's global operator delete (header inline, routes every free through the MemoryManager).
inline void operator delete(void* apMemory)
{
    MemoryManager::GetSingleton().Deallocate(apMemory, false);
}


template <class T>
class FR2MatrixVTC {
public:
    std::vector<T> data;
    unsigned int nrows;
    unsigned int ncols;
};

class FutBinaryFileC {
public:
    FutBinaryFileC(const std::string& magic);
    virtual ~FutBinaryFileC();
    virtual bool openForOverwrite(const std::string& fname);

    char pad08[0x50 - 0x08];
};

bool writeCoordData_f(FutBinaryFileC& bfile, unsigned int egmKey, unsigned int egtKey, unsigned int a4, unsigned int a5,
                   const FR2MatrixVTC<float>& coordGs, const FR2MatrixVTC<float>& coordGa,
                   const FR2MatrixVTC<float>& coordTs, const FR2MatrixVTC<float>& coordTa);   // writeCoordData

// src: PC_PDB_2019 0x142930480
bool fanWriteFgFile(const std::string& fname, unsigned int egmKey, unsigned int egtKey,
                    const FR2MatrixVTC<float>& coordGs, const FR2MatrixVTC<float>& coordGa,
                    const FR2MatrixVTC<float>& coordTs, const FR2MatrixVTC<float>& coordTa)
{
    FutBinaryFileC bfile(std::string("FRFG0001"));
    if (!bfile.openForOverwrite(fname))
        return false;
    return writeCoordData_f(bfile, egmKey, egtKey, 0, 0, coordGs, coordGa, coordTs, coordTa);
}
}   // namespace f4m_142930480

// @f4 0x1429305d0
// fanWriteFgFile   fanfgfile.cpp:623
namespace f4m_1429305e0 {
template<class T> class FR2MatrixVTC { unsigned char matrixStorage[32]; };
class FutBinaryFileC {
    unsigned char fileState[72];
public:
    explicit FutBinaryFileC(const std::string&);
    virtual ~FutBinaryFileC();
    virtual bool openForOverwrite(const std::string&);
};

extern "C" {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980;
extern void MemoryManager_UpdateInitState(void*, int*);
extern void MemoryManager_Deallocate(void*, void*, bool);
}
extern bool writeCoordData_f(FutBinaryFileC& file, unsigned int egmKey, unsigned int egtKey,
                          unsigned int a4, unsigned int a5,
                          const FR2MatrixVTC<float>& m00, const FR2MatrixVTC<float>& m01,
                          const FR2MatrixVTC<float>& m10, const FR2MatrixVTC<float>& m11);

// Game's global operator delete override: routes through MemoryManager.
__forceinline void operator delete(void* p) throw()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, p, false);
}

// src: PC_PDB_2019 0x1429305e0
bool fanWriteFgFile(const std::string& fname, unsigned int egmKey, unsigned int egtKey,
                    const FR2MatrixVTC<float> (*const coord)[2])
{
    FutBinaryFileC bfile(std::string("FRFG0001"));

    bool result;
    if (!bfile.openForOverwrite(fname))
        result = false;
    else
        result = writeCoordData_f(bfile, egmKey, egtKey, 0, 0,
                               coord[0][0], coord[0][1], coord[1][0], coord[1][1]);
    return result;
}
}   // namespace f4m_1429305e0

// @f4 0x142931710
// readCoordData   fanfgfile.cpp:105
namespace f4m_142931720 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
inline void operator delete(void *p) throw() {
  if (!p)
    return;
  if (DAT_1438cce00 != 2)
    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
  MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(DAT_1438cc980), p, false);
}
struct CoordMatrix {
  std::vector<float> data;
  unsigned rows, cols;
  void resize(int count) {
    rows = count;
    cols = 1;
    data.resize(count);
  }
};
class BinaryFile {
public:
  virtual ~BinaryFile();
  virtual void open();
  virtual void close();
  virtual void seek();
  virtual void tell();
  virtual void length();
  virtual void flush();
  virtual void write();
  virtual bool read(void *, unsigned, unsigned);
};
// src: PC_PDB_2019 0x142931720
bool readCoordData(BinaryFile &bfile, unsigned &egmKey, unsigned &egtKey,
                   unsigned &numResiduals, unsigned &detailTexture,
                   CoordMatrix &coordGs, CoordMatrix &coordGa,
                   CoordMatrix &coordTs, CoordMatrix &coordTa) {
  unsigned numGs, numGa, numTs, numTa;
  if (!bfile.read(&egmKey, 4, 1))
    return false;
  if (!bfile.read(&egtKey, 4, 1))
    return false;
  if (!bfile.read(&numGs, 4, 1))
    return false;
  if (!bfile.read(&numGa, 4, 1))
    return false;
  if (!bfile.read(&numTs, 4, 1))
    return false;
  if (!bfile.read(&numTa, 4, 1))
    return false;
  if (!bfile.read(&numResiduals, 4, 1))
    return false;
  if (!bfile.read(&detailTexture, 4, 1))
    return false;
  coordGs.resize(numGs);
  coordGa.resize(numGa);
  coordTs.resize(numTs);
  coordTa.resize(numTa);
  std::vector<short> tmpVect;
  if (numGs) {
    tmpVect.resize(numGs);
    short *samples = tmpVect.data();
    if (!bfile.read(samples, 2, numGs))
      return false;
    for (unsigned i = 0; i < numGs; ++i) {
      float &entry = coordGs.data[(size_t)i * coordGs.cols];
      entry = static_cast<float>(samples[i] * 0.001);
    }
  }
  if (numGa) {
    tmpVect.resize(numGa);
    short *samples = tmpVect.data();
    if (!bfile.read(samples, 2, numGa))
      return false;
    for (unsigned i = 0; i < numGa; ++i) {
      float &entry = coordGa.data[(size_t)i * coordGa.cols];
      entry = static_cast<float>(samples[i] * 0.001);
    }
  }
  if (numTs) {
    tmpVect.resize(numTs);
    short *samples = tmpVect.data();
    if (!bfile.read(samples, 2, numTs))
      return false;
    for (unsigned i = 0; i < numTs; ++i) {
      float &entry = coordTs.data[(size_t)i * coordTs.cols];
      entry = static_cast<float>(samples[i] * 0.001);
    }
  }
  if (numTa) {
    tmpVect.resize(numTa);
    short *samples = tmpVect.data();
    if (!bfile.read(samples, 2, numTa))
      return false;
    for (unsigned i = 0; i < numTa; ++i) {
      float &entry = coordTa.data[(size_t)i * coordTa.cols];
      entry = static_cast<float>(samples[i] * 0.001);
    }
  }
  return true;
}
}   // namespace f4m_142931720

// @f4 0x142931ae0
// readBuffer   fanfgfile.cpp:336
namespace f4m_142931af0 {
struct String_142931af0 {
    char buffer[16];
    uint64_t size;
    uint64_t capacity;
};

void std_basic_string_assign(String_142931af0* str, const char* text, uint32_t length);
void futSetLastError_f(int code, String_142931af0* str);

bool readBuffer_f(char* dest, uint32_t width, uint32_t height, uint64_t* source, uint32_t available)
{
    uint32_t remaining = available - (uint32_t)*source;
    uint32_t needed = width * height;

    if (remaining < needed)
    {
        String_142931af0 message;
        message.capacity = 0xf;
        message.size = 0;
        message.buffer[0] = 0;
        std_basic_string_assign(&message, "string buffer", 0xd);
        futSetLastError_f(1, &message);
        return false;
    }

    for (uint32_t row = 0; row < height; row++)
    {
        for (uint32_t col = 0; col < width; col++)
        {
            char* src = (char*)*source;
            *dest++ = *src;
            ++*source;
        }
    }

    return true;
}
}   // namespace f4m_142931af0

// @f4 0x142931fb0
// appendToBuffer   fanfgfile.cpp:732
namespace f4m_142931fc0 {
struct ByteVector;
void std_vector_Reallocate(ByteVector* bytes, size_t newCapacity);

struct ByteVector
{
    unsigned char* first;
    unsigned char* last;
    unsigned char* limit;

    __forceinline void ReserveForAppend()
    {
        if (static_cast<size_t>(limit - last) < 1)
        {
            const size_t maxSize = static_cast<size_t>(-1);
            if (maxSize - static_cast<size_t>(last - first) < 1)
                std::_Xlength_error("vector<T> too long");
            const size_t required = static_cast<size_t>(last - first) + 1;
            const size_t capacity = static_cast<size_t>(limit - first);
            const size_t growth = capacity / 2;
            const size_t expanded = maxSize - growth < capacity ? 0 : capacity + growth;
            std_vector_Reallocate(this, expanded < required ? required : expanded);
        }
    }

    __forceinline void Append(const unsigned char& value)
    {
        if (&value < last && first <= &value)
        {
            const size_t index = static_cast<size_t>(&value - first);
            if (last == limit)
                ReserveForAppend();
            new (last) unsigned char(first[index]);
            ++last;
        }
        else
        {
            if (last == limit)
                ReserveForAppend();
            new (last) unsigned char(value);
            ++last;
        }
    }
};

void appendToBuffer_f(ByteVector* destination, const unsigned char* data,
                   uint32_t bytesPerGroup, uint32_t groupCount)
{
    for (uint32_t group = 0; group < groupCount; ++group)
    {
        for (uint32_t index = 0; index < bytesPerGroup; ++index)
            destination->Append(data[index]);
        data += bytesPerGroup;
    }
}
}   // namespace f4m_142931fc0

// @f4 0x142932140
// std::_Allocate<unsigned char>   xmemory0:22
namespace f4m_142932150 {
class MemoryManager;

extern "C" MemoryManager DAT_1438cc980;
extern "C" unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool zeroFill);

    friend unsigned char* AllocateCharArray(unsigned __int64 count);

protected:
    static void UpdateInitState(char* pState, unsigned int* pInitState);
};

// src: reasoned equivalent of std::_Allocate<unsigned char> (no PDB name in the pack)
unsigned char* AllocateCharArray(unsigned __int64 count)
{
    unsigned char* pResult = 0;
    if (count != 0)
    {
        void* pObject = 0;
        if (count <= static_cast<unsigned __int64>(-1))
        {
            if (DAT_1438cce00 != 2)
                MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
            pObject = DAT_1438cc980.Allocate(count, 0, false);
        }

        if (pObject)
            pResult = static_cast<unsigned char*>(pObject);
        else
            std::_Xbad_alloc();
    }
    return pResult;
}
}   // namespace f4m_142932150

// @f4 0x1429321a0
// std::_Allocate<short>   xmemory0:22
namespace f4m_1429321b0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

namespace std {
    __declspec(dllimport, noreturn) void _Xbad_alloc();
}

void* std_Allocate(uint64_t size)
{
    void* result = 0;
    if (size != 0 && size <= 0x7fffffffffffffffULL)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        result = DAT_1438cc980.Allocate(size * 2, 0, false);
    }
    if (result == 0 && size != 0)
        std::_Xbad_alloc();
    return result;
}
}   // namespace f4m_1429321b0

// @f4 0x142932210
// std::_Allocate<FanFgResidualS>   xmemory0:22
namespace f4m_142932220 {
// std_Allocate_2: allocates room for a_count 136-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142932220 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142932220(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_142932220* std_Allocate_2(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142932220) < a_count ||
               (block = HeapAllocate_142932220(a_count * sizeof(Item_142932220))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142932220*>(block);
}
}   // namespace f4m_142932220

// @f4 0x1429322d0
// std::_Move<short *,short *>   xutility:2485
namespace f4m_1429322e0 {
uint16_t* std_Move(uint16_t* sourceBegin, uint16_t* sourceEnd, uint16_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    memmove(destination, sourceBegin, count * sizeof(uint16_t));
    return destination + count;
}
}   // namespace f4m_1429322e0

// @f4 0x142932310
// std::_Move<short *,short *>   xutility:2474
namespace f4m_142932320 {
uint16_t* std_Move_2(uint16_t* sourceBegin, uint16_t* sourceEnd, uint16_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    memmove(destination, sourceBegin, count * sizeof(uint16_t));
    return destination + count;
}
}   // namespace f4m_142932320

// @f4 0x142932360
// std::_Move<FanFgResidualS *,FanFgResidualS *>   xutility:2464
#pragma push_macro("_HAS_EXCEPTIONS")
namespace f4m_142932370 {
#define _HAS_EXCEPTIONS 0

extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// The engine routes global new/delete to its MemoryManager in this unit.
inline void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
inline void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

// A dense matrix over a vector of values.  src: PC_PDB_2019 (class name).  Reasoned members.
template <class T>
class FR2MatrixVTC {
public:
    FR2MatrixVTC(const FR2MatrixVTC& arOther);
    ~FR2MatrixVTC();

    FR2MatrixVTC& operator=(const FR2MatrixVTC& arOther)
    {
        if (this != &arOther) {
            uiRows = arOther.uiRows;
            uiCols = arOther.uiCols;
            kData.resize(uiRows * uiCols);
            memcpy(&kData[0], &arOther.kData[0], uiCols * uiRows * sizeof(T));
        }
        return *this;
    }

    std::vector<T> kData;
    unsigned int uiRows;
    unsigned int uiCols;
};

// src: PC_PDB_2019 (class name).  Reasoned fields: two header values, then four residual matrices.
struct FanFgResidualS {
    float fData00;
    float fData04;
    FR2MatrixVTC<float> kResiduals[4];
};

// src: PC_PDB_2019 0x142932370
template FanFgResidualS* std::_Move(FanFgResidualS* _First, FanFgResidualS* _Last, FanFgResidualS* _Dest, std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_142932370
#pragma pop_macro("_HAS_EXCEPTIONS")

// @f4 0x142932460
// std::vector<unsigned char,std::allocator<unsigned char> >::_Umove<unsigned char *>   vector:1557
namespace f4m_142932470 {
// Moves [first, last) to destination and returns the end of the moved range.
char* std_vector_Umove(void* unused, const char* first, const char* last, char* destination)
{
    size_t count = last - first;
    return static_cast<char*>(memmove(destination, first, count)) + count;
}
}   // namespace f4m_142932470

// @f4 0x142932580
// std::_Uninit_def_fill_n<short,unsigned __int64,short>   xmemory:659
namespace f4m_142932590 {
// Zero-fills count 16-bit elements.
void std_Uninit_def_fill_n(int16_t* dst, size_t count)
{
    for (size_t i = 0; i < count; ++i) {
        dst[i] = 0;
    }
}
}   // namespace f4m_142932590

// @f4 0x1429325b0
// std::_Uninit_def_fill_n<FanFgResidualS *,unsigned __int64,std::allocator<FanFgResidualS>,FanFgResidualS>   xmemory:623
namespace f4m_1429325c0 {
// src: PC_PDB_2019 0x1429325c0
// std::_Uninit_def_fill_n<FanFgResidualS *,unsigned __int64,std::allocator<FanFgResidualS>,FanFgResidualS>

template <class T>
class FR2MatrixVTC
{
public:
    float m[8];
    FR2MatrixVTC();
    FR2MatrixVTC(const FR2MatrixVTC& o);
    ~FR2MatrixVTC();
};

struct FanFgResidualS
{
    float resOffset;
    float resScale;
    FR2MatrixVTC<float> resMode[4];
};

// src: PC_PDB_2019 0x1429325c0
void std_Uninit_def_fill_n_2(FanFgResidualS* first, unsigned __int64 count)
{
    for (; 0 < count; --count, ++first)
        ::new ((void*)first) FanFgResidualS();
}
}   // namespace f4m_1429325c0

// @f4 0x142932630
// std::_Uninit_move<unsigned char,unsigned char,unsigned char>   xmemory:458
namespace f4m_142932640 {
char* std_Uninit_move(const char* begin, const char* end, char* destination) {
    size_t count = end - begin;
    return (char*)memmove(destination, begin, count) + count;
}
}   // namespace f4m_142932640

// @f4 0x142932660
// std::_Uninit_move<short,short,short>   xmemory:458
namespace f4m_142932670 {
extern void* (*imp_memmove)(void*, const void*, size_t);

uint16_t* std_Uninit_move_2(uint16_t* sourceBegin, uint16_t* sourceEnd, uint16_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    size_t byteCount = count + count;
    uint16_t* result = (uint16_t*)imp_memmove(destination, sourceBegin, byteCount);
    return result + count;
}
}   // namespace f4m_142932670

// @f4 0x142932750
// std::_Uninitialized_default_fill_n<short *,unsigned __int64,std::_Wrap_alloc<std::allocator<short> > >   xmemory:668
namespace f4m_142932760 {
// Zero-fills count 16-bit elements.
void std_Uninitialized_default_fill_n(int16_t* dst, size_t count)
{
    for (size_t i = 0; i < count; ++i) {
        dst[i] = 0;
    }
}
}   // namespace f4m_142932760

// @f4 0x142932780
// std::_Uninitialized_default_fill_n<FanFgResidualS *,unsigned __int64,std::_Wrap_alloc<std::allocator<FanFgResidualS> > >   xmemory:668
namespace f4m_142932790 {
struct Tag
{
};
void std_Uninit_def_fill_n_2(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_default_fill_n_2(void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_def_fill_n_2(apA, apB, apC, 0, kTag);
}
}   // namespace f4m_142932790

// @f4 0x1429327a0
// std::_Uninitialized_move<unsigned char *,unsigned char *,std::_Wrap_alloc<std::allocator<unsigned char> > >   xmemory:471
namespace f4m_1429327b0 {
char* std_Uninitialized_move(const char* begin, const char* end, char* destination) {
    size_t count = end - begin;
    return (char*)memmove(destination, begin, count) + count;
}
}   // namespace f4m_1429327b0

// @f4 0x1429327d0
// std::_Uninitialized_move<short *,short *,std::_Wrap_alloc<std::allocator<short> > >   xmemory:471
namespace f4m_1429327e0 {
extern void* (*imp_memmove)(void*, const void*, size_t);

uint16_t* std_Uninitialized_move_2(uint16_t* sourceBegin, uint16_t* sourceEnd, uint16_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    size_t byteCount = count + count;
    uint16_t* result = (uint16_t*)imp_memmove(destination, sourceBegin, byteCount);
    return result + count;
}
}   // namespace f4m_1429327e0

// @f4 0x142932800
// std::_Uninitialized_move<FanFgResidualS *,FanFgResidualS *,std::_Wrap_alloc<std::allocator<FanFgResidualS> > >   xmemory:471
namespace f4m_142932810 {
// std_Uninitialized_move_3: passes its four arguments on to std_Uninit_move_3 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_142932810 {
};

void std_Uninit_move_3(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_142932810 a_tag);

void std_Uninitialized_move_3(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_142932810 tag;
    std_Uninit_move_3(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_142932810

// @f4 0x142932850
// concatCols<float>   matrixvt.hpp:1277
namespace f4m_142932860 {
// The game's global delete: frees through the engine's memory manager.
inline void operator delete(void* memory)
{
    MemoryManager::Instance().Deallocate(memory, false);
}

void fr2Assert_f(const char* file, int line);

// FaceGen row-major matrix (layout from PC_PDB_2019).
template <class T>
class FR2MatrixVTC
{
public:
    FR2MatrixVTC(unsigned int rows = 0, unsigned int cols = 0)
        : nrows(rows), ncols(cols)
    {
        data.resize(numElems());
    }
    FR2MatrixVTC(const FR2MatrixVTC& other);
    ~FR2MatrixVTC() {}

    bool empty() const { return (nrows == 0) || (ncols == 0); }
    unsigned int numElems() const { return nrows * ncols; }
    unsigned int numRows() const { return nrows; }
    unsigned int numCols() const { return ncols; }

    std::vector<T> data;
    unsigned int nrows;
    unsigned int ncols;
};

// Stacks matL's rows below matU's rows.
// src: PC_PDB_2019 0x142932860
template <class T>
FR2MatrixVTC<T> concatCols(const FR2MatrixVTC<T>& matU, const FR2MatrixVTC<T>& matL)
{
    bool emptyU = matU.empty();
    bool emptyL = matL.empty();
    if (emptyU) {
        if (emptyL)
            return FR2MatrixVTC<T>();
        return matL;
    }
    if (emptyL)
        return matU;
    if (matU.numCols() != matL.numCols())
        fr2Assert_f("g:\\_f4\\code\\gamesln\\facegen\\matrixVT.hpp", 1284);

    FR2MatrixVTC<T> retval(matU.numRows() + matL.numRows(), matU.numCols());
    const size_t upperBytes = matU.numElems() * sizeof(T);
    const auto upper = reinterpret_cast<const char*>(matU.data.data());
    T* dst = retval.data.data();
    const auto upperEnd = upper + upperBytes;
    memcpy(dst, upper, upperEnd - upper);

    const unsigned int lowerRows = matL.nrows;
    T* lower = dst + size_t(matU.nrows) * retval.ncols;
    memcpy(lower, matL.data.data(), lowerRows * matL.ncols * sizeof(T));
    return retval;
}

template FR2MatrixVTC<float> concatCols<float>(const FR2MatrixVTC<float>&, const FR2MatrixVTC<float>&);
}   // namespace f4m_142932860

// @f4 0x142932a60
// std::_Wrap_alloc<std::allocator<FanFgResidualS> >::construct<FanFgResidualS,FanFgResidualS>   xmemory0:903
namespace f4m_142932a70 {
// src: PC_PDB_2019 0x140692d30
void FR2MatrixVTC_ctor(void* dst, const void* src);
// src: PC_PDB_2019 0x140670600
void FR2MatrixVTC_dtor(void* self);

// src: PC_PDB_2019 FanFgResidualS
struct FanFgResidualS
{
    float resOffset;
    float resScale;
    unsigned char resMode[128];

    FanFgResidualS(const FanFgResidualS& __that)
    {
        resOffset = __that.resOffset;
        resScale = __that.resScale;
        EhVecCopy(resMode, __that.resMode);
    }

    static void EhVecCopy(unsigned char* dst, const unsigned char* src);
};

typedef void (__cdecl* EhVecCopyCtor)(void*, const void*);
typedef void (__cdecl* EhVecDtor)(void*);

// src: PC_PDB_2019 0x142937b90
void eh_vector_copy_constructor_iterator(
    void* dst,
    void* src,
    unsigned int size,
    int count,
    EhVecCopyCtor copy,
    EhVecDtor dtor);

inline void FanFgResidualS::EhVecCopy(unsigned char* dst, const unsigned char* src)
{
    eh_vector_copy_constructor_iterator(
        dst,
        const_cast<unsigned char*>(src),
        0x20,
        4,
        reinterpret_cast<EhVecCopyCtor>(&FR2MatrixVTC_ctor),
        reinterpret_cast<EhVecDtor>(&FR2MatrixVTC_dtor));
}

namespace std {

template <class T>
class allocator
{
};

template <class Alloc>
class _Wrap_alloc : public Alloc
{
public:
    // src: PC_PDB_2019 0x142932a70
    template <class _Ty, class _TArg>
    void construct(_Ty* _Ptr, _TArg&& _V0)
    {
        ::new (static_cast<void*>(_Ptr)) _Ty(static_cast<_TArg&&>(_V0));
    }
};

}

// src: PC_PDB_2019 0x142932a70
template void std::_Wrap_alloc<std::allocator<FanFgResidualS> >::construct<FanFgResidualS, FanFgResidualS>(
    FanFgResidualS* _Ptr,
    FanFgResidualS&& _V0);
}   // namespace f4m_142932a70

// @f4 0x142932ac0
// std::allocator<FanFgResidualS>::construct<FanFgResidualS,FanFgResidualS>   xmemory0:617
namespace f4m_142932ad0 {
// src: PC_PDB_2019 0x140692d30
void FR2MatrixVTC_ctor(void* dst, const void* src);
// src: PC_PDB_2019 0x140670600
void FR2MatrixVTC_dtor(void* self);

// src: PC_PDB_2019 FanFgResidualS
struct FanFgResidualS
{
    float resOffset;
    float resScale;
    unsigned char resMode[128];

    FanFgResidualS(const FanFgResidualS& __that)
    {
        resOffset = __that.resOffset;
        resScale = __that.resScale;
        EhVecCopy(resMode, __that.resMode);
    }

    static void EhVecCopy(unsigned char* dst, const unsigned char* src);
};

typedef void (__cdecl* EhVecCopyCtor)(void*, const void*);
typedef void (__cdecl* EhVecDtor)(void*);

// src: PC_PDB_2019 0x142937b90
void eh_vector_copy_constructor_iterator(
    void* dst,
    void* src,
    unsigned int size,
    int count,
    EhVecCopyCtor copy,
    EhVecDtor dtor);

inline void FanFgResidualS::EhVecCopy(unsigned char* dst, const unsigned char* src)
{
    eh_vector_copy_constructor_iterator(
        dst,
        const_cast<unsigned char*>(src),
        0x20,
        4,
        reinterpret_cast<EhVecCopyCtor>(&FR2MatrixVTC_ctor),
        reinterpret_cast<EhVecDtor>(&FR2MatrixVTC_dtor));
}

namespace std {

template <class T>
class allocator
{
public:
    // src: PC_PDB_2019 0x142932ad0
    template <class _Ty, class _TArg>
    void construct(_Ty* _Ptr, _TArg&& _V0)
    {
        ::new (static_cast<void*>(_Ptr)) _Ty(static_cast<_TArg&&>(_V0));
    }
};

}

// src: PC_PDB_2019 0x142932ad0
template void std::allocator<FanFgResidualS>::construct<FanFgResidualS, FanFgResidualS>(
    FanFgResidualS* _Ptr,
    FanFgResidualS&& _V0);
}   // namespace f4m_142932ad0

// @f4 0x142932b20
// std::allocator_traits<std::allocator<FanFgResidualS> >::construct<FanFgResidualS,FanFgResidualS>   xmemory0:751
namespace f4m_142932b30 {
// src: PC_PDB_2019 0x140692d30
void FR2MatrixVTC_ctor(void* dst, const void* src);
// src: PC_PDB_2019 0x140670600
void FR2MatrixVTC_dtor(void* self);

// src: PC_PDB_2019 FanFgResidualS
struct FanFgResidualS
{
    float resOffset;
    float resScale;
    unsigned char resMode[128];

    FanFgResidualS(const FanFgResidualS& __that)
    {
        resOffset = __that.resOffset;
        resScale = __that.resScale;
        EhVecCopy(resMode, __that.resMode);
    }

    static void EhVecCopy(unsigned char* dst, const unsigned char* src);
};

typedef void (__cdecl* EhVecCopyCtor)(void*, const void*);
typedef void (__cdecl* EhVecDtor)(void*);

// src: PC_PDB_2019 0x142937b90
void eh_vector_copy_constructor_iterator(
    void* dst,
    void* src,
    unsigned int size,
    int count,
    EhVecCopyCtor copy,
    EhVecDtor dtor);

inline void FanFgResidualS::EhVecCopy(unsigned char* dst, const unsigned char* src)
{
    eh_vector_copy_constructor_iterator(
        dst,
        const_cast<unsigned char*>(src),
        0x20,
        4,
        reinterpret_cast<EhVecCopyCtor>(&FR2MatrixVTC_ctor),
        reinterpret_cast<EhVecDtor>(&FR2MatrixVTC_dtor));
}

namespace std {

template <class T>
class allocator
{
};

template <class _Alloc>
struct allocator_traits
{
    // src: PC_PDB_2019 0x142932b30
    template <class _Ty, class _TArg>
    static void construct(_Alloc& _Al, _Ty* _Ptr, _TArg&& _V0)
    {
        (void)_Al;
        ::new (static_cast<void*>(_Ptr)) _Ty(static_cast<_TArg&&>(_V0));
    }
};

}

// src: PC_PDB_2019 0x142932b30
template void std::allocator_traits<std::allocator<FanFgResidualS> >::construct<FanFgResidualS, FanFgResidualS>(
    std::allocator<FanFgResidualS>& _Al,
    FanFgResidualS* _Ptr,
    FanFgResidualS&& _V0);
}   // namespace f4m_142932b30

// @f4 0x142932cc0
// FanFgResidualS::FanFgResidualS
namespace f4m_142932cd0 {
// Copy constructor of a record holding two counters and four 32-byte elements; the elements are copied through the
// compiler's vector copy-constructor helper with the element copy constructor and destructor.
// src: reasoned name unknown; kept as the placeholder.

struct Element142932cd0 {
    uint8_t unk00[0x20];
};

struct Record142932cd0 {
    uint32_t a;
    uint32_t b;
    Element142932cd0 items[4];
};

void FR2MatrixVTC_ctor(Element142932cd0* element, const Element142932cd0* other);   // element copy constructor
void FR2MatrixVTC_dtor(Element142932cd0* element);                                  // element destructor
void eh_vector_copy_constructor_iterator(void* destination, const void* source, uint64_t size, int32_t count,
                   void (*copy)(Element142932cd0*, const Element142932cd0*), void (*destroy)(Element142932cd0*));

Record142932cd0* FanFgResidualS_ctor(Record142932cd0* record, const Record142932cd0* other)
{
    record->a = other->a;
    record->b = other->b;
    eh_vector_copy_constructor_iterator(record->items, other->items, sizeof(Element142932cd0), 4, FR2MatrixVTC_ctor, FR2MatrixVTC_dtor);
    return record;
}
}   // namespace f4m_142932cd0

// @f4 0x142932d10
// FanFgResidualS::FanFgResidualS
namespace f4m_142932d20 {
struct Object_142932d20 {
    char pad00[8];
    char items[4][0x20];  // 08
};
void FR2MatrixVTC_ctor_2(void* item);
void FR2MatrixVTC_dtor(void* item);
void eh_vector_constructor_iterator(void* items, size_t size, int count, void (*construct)(void*), void (*destroy)(void*));

// Constructs the four 0x20-byte items at +8.
Object_142932d20* FanFgResidualS_ctor_2(Object_142932d20* object)
{
    eh_vector_constructor_iterator(object->items, 0x20, 4, FR2MatrixVTC_ctor_2, FR2MatrixVTC_dtor);
    return object;
}
}   // namespace f4m_142932d20

// @f4 0x142932d60
// std::vector<short,std::allocator<short> >::~vector<short,std::allocator<short> >   vector:899
namespace f4m_142932d70 {
extern MemoryManager DAT_1438cc980;  // the memory manager instance
extern int DAT_1438cce00;            // its one-time initialisation state (2 once it is ready)
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// A heap buffer: the block pointer followed by two fields that are cleared when the block is released.
struct HeapBuffer {
    void* data;
    uint64_t unk08;
    uint64_t unk10;
};

// std_vector_dtor: releases the heap block of a buffer and clears the buffer.  src: reasoned name (placeholder kept)
void std_vector_dtor(HeapBuffer* buffer)
{
    void* block = buffer->data;
    if (block) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(block, false);
        buffer->data = 0;
        buffer->unk08 = 0;
        buffer->unk10 = 0;
    }
}
}   // namespace f4m_142932d70

// @f4 0x142932dc0
// FanFgResidualS::operator=
namespace f4m_142932dd0 {
namespace std
{
template <class T>
class allocator
{
};

template <class T, class A>
class vector
{
 public:
    T* data;
    uint64_t unk08;
    int64_t unk10;

    void resize(uint64_t count);
    T* data_ptr() const { return data; }
};
}

struct FR2MatrixVTC_float_64B_128B
{
    std::vector<float, std::allocator<float> > values;
    uint32_t cols;
    unsigned int rows;
};

struct FanFgResidualS
{
    float resOffset;
    float resScale;
    FR2MatrixVTC_float_64B_128B resMode[4];

    FanFgResidualS& operator=(FanFgResidualS const& __that);
};

void std_vector_resize(void* vector, uint64_t count);
void memcpy_f(void* dst, void const* src, int64_t size);

// src: PC_PDB_2019 0x142932dd0
FanFgResidualS& FanFgResidualS::operator=(FanFgResidualS const& __that)
{
    resOffset = __that.resOffset;
    resScale = __that.resScale;
    for (int32_t i = 0; 4 != i; ++i)
    {
        FR2MatrixVTC_float_64B_128B& dst = resMode[i];
        FR2MatrixVTC_float_64B_128B const& src = __that.resMode[i];
        if (&dst != &src)
        {
            dst.cols = src.cols;
            dst.rows = src.rows;
            std_vector_resize(&dst.values, (uint64_t)(dst.cols * dst.rows));
            memcpy_f(dst.values.data_ptr(), src.values.data_ptr(), (uint64_t)((&dst.rows)[0] * dst.cols) * 4);
        }
    }
    return *this;
}
}   // namespace f4m_142932dd0

// @f4 0x142932f30
// FR2MatrixVTC<float>::operator*   matrixvt.hpp:281
namespace f4m_142932f40 {
// permuter: matched under flags: /O2 /GS- /MD /EHsc /GR /fp:fast
// src: PC_PDB_2019 0x142932f40

extern __declspec(thread) unsigned int etMemContextS;

void fr2Assert_f(const char* __restrict file, int line);

inline void operator delete(void* memory)
{
    if (memory != 0)
        MemoryManager::Instance().Deallocate(memory, false);
}

struct FR2AllocTagScope {
    unsigned int prev;
    FR2AllocTagScope(unsigned int tag)
    {
        prev = etMemContextS;
        etMemContextS = tag;
    }
    ~FR2AllocTagScope()
    {
        etMemContextS = prev;
    }
};

template <class T>
class FR2MatrixVTC {
public:
    std::vector<T> m_data;
    unsigned int numRows;
    unsigned int numCols;

    FR2MatrixVTC() : m_data(), numRows(0), numCols(0) {}

    FR2MatrixVTC(unsigned int rows, unsigned int cols)
        : m_data(), numRows(rows), numCols(cols)
    {
        m_data.resize(numRows * numCols);
    }

    FR2MatrixVTC(const FR2MatrixVTC& other)
        : m_data(), numRows(other.numRows), numCols(other.numCols)
    {
        FR2AllocTagScope tag(0x4d);
        m_data.resize(numRows * numCols);
        if (m_data.size() != 0 && other.m_data.size() != 0)
            memcpy(&m_data[0], &other.m_data[0], numCols * numRows * sizeof(T));
    }

    ~FR2MatrixVTC() {}

    T* rowPtr(unsigned int row) { return &m_data[(size_t)row * numCols]; }
    const T* rowPtr(unsigned int row) const { return &m_data[(size_t)row * numCols]; }

    FR2MatrixVTC<T> operator*(const FR2MatrixVTC<T>& m) const;
};

template <class T>
FR2MatrixVTC<T> FR2MatrixVTC<T>::operator*(const FR2MatrixVTC<T>& m) const
{
    if (numCols != m.numRows)
        fr2Assert_f("g:\\_f4\\code\\gamesln\\facegen\\matrixVT.hpp", 0x11a);
    FR2MatrixVTC<T> newMat(numRows, m.numCols);
    for (unsigned int ii = 0; ii < numRows; ++ii) {
        for (unsigned int jj = 0; jj < m.numCols; ++jj) {
            T* out = newMat.rowPtr(ii);
            out[jj] = 0;
            unsigned int kk = 0;
            if (kk < numCols) {
                do {
                    const T* rA = rowPtr(ii);
                    const T* rB = m.rowPtr(kk);
                    // Q14: const-ref alias orders commutative mulss to match rB[jj] * rA[kk]
                    const T& a = rA[kk];
                    T& cell = out[jj];
                    cell += *(rB + jj) * a;
                    ++kk;
                } while (kk < numCols);
            }
        }
    }
    return newMat;
}

template class FR2MatrixVTC<float>;
}   // namespace f4m_142932f40

// @f4 0x1429331f0
// std::_Fill_n   xutility:2698
namespace f4m_142933200 {
uint64_t memset_f(uint64_t, uint32_t, uint64_t);

uint64_t std_Fill_n(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    memset_f(arg1, static_cast<uint32_t>(static_cast<uint8_t>(arg3)), arg2);
    return arg1 + arg2;
}
}   // namespace f4m_142933200

// @f4 0x1429332b0
// std::vector<FanFgResidualS,std::allocator<FanFgResidualS> >::_Grow_to   vector:1484
namespace f4m_1429332c0 {
size_t std_vector_Grow_to(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 136);
    const size_t maxSize = 0x1e1e1e1e1e1e1e1ULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace f4m_1429332c0

// @f4 0x142933310
// std::vector<char,std::allocator<char> >::_Inside   vector:1495
namespace f4m_142933320 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_142933320

// @f4 0x142933330
// std::vector<unsigned char,std::allocator<unsigned char> >::_Make_iter   vector:1001
namespace f4m_142933340 {
// std_vector_Make_iter: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_142933340 {
    Result_142933340(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_142933340 {
    uint64_t unk00;  // 00

    Result_142933340 std_vector_Make_iter(void* a_value);
};

Result_142933340 Object_142933340::std_vector_Make_iter(void* a_value)
{
    return Result_142933340(a_value);
}
}   // namespace f4m_142933340

// @f4 0x142933340
// std::vector<short,std::allocator<short> >::_Make_iter   vector:1001
namespace f4m_142933350 {
// std_vector_Make_iter_2: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_142933350 {
    Result_142933350(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_142933350 {
    uint64_t unk00;  // 00

    Result_142933350 std_vector_Make_iter_2(void* a_value);
};

Result_142933350 Object_142933350::std_vector_Make_iter_2(void* a_value)
{
    return Result_142933350(a_value);
}
}   // namespace f4m_142933350

// @f4 0x142933350
// std::vector<FanFgResidualS,std::allocator<FanFgResidualS> >::_Make_iter   vector:1001
namespace f4m_142933360 {
// An eight-byte result returned through memory.
struct Result_142933360
{
    Result_142933360(void* value) : value(value) {}

    void* value;
};

struct Object_142933360
{
    Result_142933360 std_vector_Make_iter_3(void* value);
};

// Wraps the value.
Result_142933360 Object_142933360::std_vector_Make_iter_3(void* value)
{
    return Result_142933360(value);
}
}   // namespace f4m_142933360

// @f4 0x142933360
// std::vector<char,std::allocator<char> >::_Orphan_range   vector:1693
namespace f4m_142933370 {
// Does nothing (an empty override or callback).
void std_vector_Orphan_range()
{
}
}   // namespace f4m_142933370

// @f4 0x142933370
// std::vector<unsigned char,std::allocator<unsigned char> >::_Reallocate   vector:1500
namespace f4m_142933380 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*);
inline MemoryManager& GetHeap() {
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}
inline void* operator new(size_t bytes) { return GetHeap().Allocate(bytes, 0, false); }
inline void operator delete(void* pointer) { GetHeap().Deallocate(pointer, false); }
// src: PC_PDB_2019 0x142933380
struct ByteVector : std::vector<unsigned char> {
    void std_vector_Reallocate_2(size_type count);
};
void ByteVector::std_vector_Reallocate_2(size_type count) {
    pointer buffer = _Getal().allocate(count);
    _Umove(_Myfirst, _Mylast, buffer);
    size_type oldSize = size();
    if (_Myfirst) {
        _Destroy(_Myfirst, _Mylast);
        _Getal().deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Orphan_all();
    _Myend = buffer + count;
    _Mylast = buffer + oldSize;
    _Myfirst = buffer;
}
}   // namespace f4m_142933380

// @f4 0x1429336c0
// std::vector<unsigned char,std::allocator<unsigned char> >::_Reserve   vector:1525
namespace f4m_1429336d0 {
// std::vector<uchar>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct uchar_Vector {
    // uchar: 1 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[1];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // Grows by half, or at least to count.  src: modding community (Buffout 4 PDB)
    size_t _Grow_to(size_t count) const
    {
        size_t newCapacity = capacity();
        newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
        if (newCapacity < count)
            newCapacity = count;
        return newCapacity;
    }
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate_2(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void uchar_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_2(_Grow_to(size() + count));
    }
}
}   // namespace f4m_1429336d0

// @f4 0x142933740
// std::vector<short,std::allocator<short> >::_Reserve   vector:1525
namespace f4m_142933750 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_142933750 {
    char data[0x2];
};
struct Vector_142933750 {
    Element_142933750* first;
    Element_142933750* last;
    Element_142933750* end;
};
void std_vector_Reallocate_3(Vector_142933750* vector, size_t capacity);

// The capacity to grow to for count elements (half again, at least count).
inline size_t GrowTo_142933750(const Vector_142933750* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0x7FFFFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}

// Makes room for count more 0x2-byte elements (reallocation by std_vector_Reallocate_3).
void std_vector_Reserve(Vector_142933750* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x7FFFFFFFFFFFFFFF - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_3(vector, GrowTo_142933750(vector, size + count));
    }
}
}   // namespace f4m_142933750

// @f4 0x1429337d0
// std::vector<FanFgResidualS,std::allocator<FanFgResidualS> >::_Reserve   vector:1525
namespace f4m_1429337e0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1429337e0 {
    char data[0x88];
};
struct Vector_1429337e0 {
    Element_1429337e0* first;
    Element_1429337e0* last;
    Element_1429337e0* end;
};
size_t std_vector_Grow_to(Vector_1429337e0* vector, size_t count);
void std_vector_Reallocate_4(Vector_1429337e0* vector, size_t capacity);

// Makes room for count more 0x88-byte elements (growth from std_vector_Grow_to, reallocation by std_vector_Reallocate_4).
void std_vector_Reserve_2(Vector_1429337e0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x1E1E1E1E1E1E1E1 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_4(vector, std_vector_Grow_to(vector, size + count));
    }
}
}   // namespace f4m_1429337e0

// @f4 0x142933870
// std::vector<short,std::allocator<short> >::_Tidy   vector:1535
namespace f4m_142933880 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void MemoryManager_UpdateInitState(void*, void*);

void std_vector_Tidy(Object* apThis)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	}
}
}   // namespace f4m_142933880

// @f4 0x142933920
// std::vector<unsigned char,std::allocator<unsigned char> >::_Xlen   vector:1666
namespace f4m_142933930 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142933930

// @f4 0x142933940
// std::vector<short,std::allocator<short> >::_Xlen   vector:1666
namespace f4m_142933950 {
// std_vector_Xlen_2: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_2()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142933950

// @f4 0x142933960
// std::vector<FanFgResidualS,std::allocator<FanFgResidualS> >::_Xlen   vector:1666
namespace f4m_142933970 {
// std_vector_Xlen_3: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_3()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142933970

// @f4 0x142933980
// std::_Wrap_alloc<std::allocator<unsigned char> >::allocate   xmemory0:875
namespace f4m_142933990 {
namespace std {
__declspec(dllimport, noreturn) void _Xbad_alloc();
}

class MemoryManager {
protected:
    static void UpdateInitState(char* cbuffer, unsigned int* fence);

public:
    void* Allocate(unsigned __int64 count, unsigned int flags, bool zero);
    unsigned char* std_Wrap_alloc_allocate(unsigned __int64 count);
};

extern "C" {
extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
}

unsigned char* MemoryManager::std_Wrap_alloc_allocate(unsigned __int64 count)
{
    unsigned char* block = nullptr;
    if (count != 0 && count <= (unsigned __int64)-1) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        block = static_cast<unsigned char*>(DAT_1438cc980.Allocate(count, 0, false));
    }
    if (count != 0 && block == nullptr)
        std::_Xbad_alloc();
    return block;
}
}   // namespace f4m_142933990

// @f4 0x1429339e0
// std::_Wrap_alloc<std::allocator<short> >::allocate   xmemory0:875
namespace f4m_1429339f0 {
// The global allocator's one-time initialisation guard and the manager it guards.
// src: modding community (engine memory manager)
extern uint32_t DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

extern "C" void MemoryManager_UpdateInitState(void* object, uint32_t* guard);
extern "C" void* MemoryManager_Allocate(void* manager, size_t bytes, unsigned int align, uint8_t aligned);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// Allocate storage for a run of two-byte elements through the engine's global
// allocator, returning null for an empty run and throwing on failure.
// src: reasoned name
void* AllocateWordRun(void* /*manager, unused*/, size_t count)
{
    void* block = nullptr;
    if (count != 0) {
        if (count <= 0x7fffffffffffffffull) {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            block = MemoryManager_Allocate(&DAT_1438cc980, count * 2, 0, 0);
        }
        if (block == nullptr)
            std::_Xbad_alloc();
    }
    return block;
}
}   // namespace f4m_1429339f0

// @f4 0x142933a50
// std::_Wrap_alloc<std::allocator<FanFgResidualS> >::allocate   xmemory0:875
namespace f4m_142933a60 {
// std_Wrap_alloc_allocate_2: allocates room for a_count 136-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_142933a60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_142933a60(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_142933a60 {
    Item_142933a60* std_Wrap_alloc_allocate_2(size_t a_count);
};

Item_142933a60* Allocator_142933a60::std_Wrap_alloc_allocate_2(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_142933a60) < a_count ||
               (block = HeapAllocate_142933a60(a_count * sizeof(Item_142933a60))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_142933a60*>(block);
}
}   // namespace f4m_142933a60

// @f4 0x142933ac0
// std::allocator<unsigned char>::allocate   xmemory0:590
namespace f4m_142933ad0 {
namespace std {

template <class T>
class allocator;

__declspec(noreturn, dllimport) void _Xbad_alloc();

} // namespace std

class MemoryManager {
public:
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool clear);

protected:
    static void UpdateInitState(char* manager, unsigned int* fence);

    friend class std::allocator<unsigned char>;
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

namespace std {

template <class T>
class allocator {
public:
    T* allocate(unsigned __int64 count);
};

// src: PC_PDB_2019 0x142933ad0
template <>
unsigned char* allocator<unsigned char>::allocate(unsigned __int64 count)
{
    unsigned char* block = 0;
    if (count != 0) {
        if (count > (unsigned __int64)-1) {
            goto bad_alloc;
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        block = static_cast<unsigned char*>(DAT_1438cc980.Allocate(count, 0, false));
        if (block == 0) {
            goto bad_alloc;
        }
    }
    return block;

bad_alloc:
    _Xbad_alloc();
}

} // namespace std
}   // namespace f4m_142933ad0

// @f4 0x142933b20
// std::allocator<short>::allocate   xmemory0:590
namespace f4m_142933b30 {
// src: PC_PDB_2019 0x142933b30
// short* std::allocator<short>::allocate(unsigned __int64 _Count)
// Original source file: FaceGen/FanFgFile.cpp

extern "C" void MemoryManager_UpdateInitState(char* pManager, unsigned int* pInitState);

namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

extern char         DAT_1438cc980;
extern unsigned int DAT_1438cce00;

extern "C" short* std_allocator_allocate(void* self, unsigned __int64 _Count);

short* std_allocator_allocate(void*, unsigned __int64 _Count)
{
	short* pResult = 0;
	if (_Count != 0) {
		if (_Count <= (unsigned __int64)(size_t(-1) / sizeof(short))) {
			if (DAT_1438cce00 != 2) {
				MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
			}
			pResult = (short*)((MemoryManager*)&DAT_1438cc980)->Allocate(_Count * sizeof(short), 0, false);
		}
		if (pResult == 0) {
			std::_Xbad_alloc();
		}
	}

	return pResult;
}
}   // namespace f4m_142933b30

// @f4 0x142933b90
// std::allocator<FanFgResidualS>::allocate   xmemory0:590
namespace f4m_142933ba0 {
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* instance, void* state);

// One 0x88-byte array element.  src: reasoned name
struct Element
{
    uint8_t m_auBytes[0x88];
};

// src: reasoned name — allocates an element array through the engine manager.
void* std_allocator_allocate_2(void* unused, size_t count)
{
    (void)unused;

    void* block = NULL;
    if (count != 0)
    {
        if (count > (size_t)-1 / sizeof(Element))
            goto fail;

        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

        block = ((MemoryManager*)DAT_1438cc980)->Allocate(count * sizeof(Element), 0, false);
        if (block == NULL)
            goto fail;
    }

    return block;

fail:
    std::_Xbad_alloc();
}
}   // namespace f4m_142933ba0

// @f4 0x142933ca0
// std::vector<FanFgResidualS,std::allocator<FanFgResidualS> >::clear   vector:1413
namespace f4m_142933cb0 {
struct Object_142933cb0
{
    uint64_t unk00;      
    uint8_t body[0x80];  
};

struct EntryList_142933cb0
{
    Object_142933cb0* begin;   
    Object_142933cb0* end;     
};

void eh_vector_destructor_iterator(void* item, uint32_t count, uint32_t stride, void* destructor);
void FR2MatrixVTC_dtor();

void std_vector_clear(EntryList_142933cb0* list)
{
    Object_142933cb0* end = list->end;
    Object_142933cb0* current = list->begin;

    if (current != end)
    {
        do
        {
            eh_vector_destructor_iterator(&current->body, 0x20, 0x20 - 0x1c, (void*)&FR2MatrixVTC_dtor);
            current = (Object_142933cb0*)((char*)current + 0x88);
        } while (current != end);
        list->begin = list->begin;
    }
    list->end = list->begin;
}
}   // namespace f4m_142933cb0

// @f4 0x142933d60
// std::allocator<FanFgResidualS>::construct   xmemory0:600
namespace f4m_142933d70 {
// src: PC_PDB_2019 0x142933d70

template <class T>
class FR2MatrixVTC
{
public:
	FR2MatrixVTC();
	~FR2MatrixVTC();

	T _data[8];
};

struct FanFgResidualS
{
	float resOffset;
	float resScale;
	FR2MatrixVTC<float> resMode[4];
};

namespace std
{
	template <class T>
	class allocator;

	template <>
	class allocator<FanFgResidualS>
	{
	public:
		void construct(FanFgResidualS* _Ptr);
	};

	void allocator<FanFgResidualS>::construct(FanFgResidualS* _Ptr)
	{
		new ((void*)_Ptr) FanFgResidualS;
	}
}
}   // namespace f4m_142933d70

// @f4 0x142933db0
// std::_Wrap_alloc<std::allocator<short> >::deallocate   xmemory0:886
namespace f4m_142933dc0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142933dc0

// @f4 0x142933df0
// std::allocator<short>::deallocate   xmemory0:585
namespace f4m_142933e00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_142933e00

// @f4 0x142933f90
// std::vector<FanFgResidualS,std::allocator<FanFgResidualS> >::erase   vector:1381
namespace f4m_142933fa0 {
struct Entry {
    void* object;
    void (*release)(void*);
};

struct IteratorTag {};

struct Iterator : IteratorTag {
    Entry* position;
    Iterator() : position(0) {}
    Iterator(Entry* start) : position(start) {}
};

struct EntryArray {
    Entry* first;
    Entry* last;
    Iterator std_vector_erase(Iterator from, Iterator to);
};

Entry* std_Move_3(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void std_vector_Destroy(EntryArray* array, Entry* from, Entry* to);
void std_vector_clear(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::std_vector_erase(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        std_vector_clear(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = std_Move_3(to.position, last, from.position, from);
        std_vector_Destroy(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace f4m_142933fa0

// @f4 0x142934120
// std::vector<char,std::allocator<char> >::push_back   vector:1184
namespace f4m_142934130 {
// std_vector_push_back: appends a byte to a vector of chars, growing it by one when full. Handles a value
// that lives inside the vector itself by re-reading it from its index after growing.

struct CharVector
{
    void std_vector_push_back(const char& a_value);
    void std_vector_Reserve_3(size_t a_count);

    char* first;
    char* last;
    char* end;
};

void CharVector::std_vector_push_back(const char& a_value)
{
    if (&a_value < last && first <= &a_value) {
        size_t index = &a_value - first;
        if (last == end) {
            std_vector_Reserve_3(1);
        }
        if (last) {
            *last = first[index];
        }
        ++last;
    } else {
        if (last == end) {
            std_vector_Reserve_3(1);
        }
        if (last) {
            *last = a_value;
        }
        ++last;
    }
}
}   // namespace f4m_142934130

// @f4 0x1429341b0
// std::vector<unsigned char,std::allocator<unsigned char> >::resize   vector:1059
namespace f4m_1429341c0 {
// src: PC_PDB_2019 0x1429341c0
// Resizes a byte vector, shrinking or zero-filling new elements as needed.

struct ByteVector;
extern void std_vector_Reallocate_2(ByteVector* vec, size_t count);

struct ByteVector
{
    uint8_t* first;
    uint8_t* last;
    uint8_t* end;

    struct Iter
    {
        uint8_t* ptr;
        Iter(uint8_t* p) : ptr(p) {}
        Iter operator+(size_t n) const { return Iter(ptr + n); }
        bool operator==(const Iter& other) const { return ptr == other.ptr; }
        bool operator!=(const Iter& other) const { return ptr != other.ptr; }
    };

    Iter Begin() { return Iter(first); }
    Iter End() { return Iter(last); }

    size_t Size() const
    {
        return static_cast<size_t>(last - first);
    }

    size_t Capacity() const
    {
        return static_cast<size_t>(end - first);
    }

    size_t GrowTo(size_t count) const
    {
        size_t cap = Capacity();
        cap = (static_cast<size_t>(-1) - (cap >> 1) < cap) ? 0 : (cap + (cap >> 1));
        if (cap < count)
            cap = count;
        return cap;
    }

    void ReserveExtra(size_t count)
    {
        if (static_cast<size_t>(end - last) < count)
        {
            if (static_cast<size_t>(-1) - Size() < count)
                std::_Xlength_error("vector<T> too long");
            std_vector_Reallocate_2(this, GrowTo(Size() + count));
        }
    }

    void std_vector_resize_2(size_t newSize);
};

void ByteVector::std_vector_resize_2(size_t newSize)
{
    if (newSize < Size())
    {
        Iter pos = Begin() + newSize;
        Iter finish = End();
        if (pos == Begin() && finish == End())
        {
            last = first;
        }
        else if (pos != finish)
        {
            last = std::move(finish.ptr, last, pos.ptr);
        }
    }
    else if (Size() < newSize)
    {
        ReserveExtra(newSize - Size());
        memset(last, 0, newSize - Size());
        last += newSize - Size();
    }
}
}   // namespace f4m_1429341c0

// @f4 0x1429342b0
// std::vector<short,std::allocator<short> >::resize   vector:1059
namespace f4m_1429342c0 {
struct ShortVec : std::vector<short, std::allocator<short> >
{
    void std_vector_resize_3(size_t _Newsize);
};

void ShortVec::std_vector_resize_3(size_t _Newsize)
{
    if (_Newsize < size())
        erase(begin() + _Newsize, end());
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        _Reserve(_Newsize - size());
        std::_Uninitialized_default_fill_n(this->_Mylast, _Newsize - size(), _Alval);
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace f4m_1429342c0

// @f4 0x1429343f0
// std::vector<FanFgResidualS,std::allocator<FanFgResidualS> >::resize   vector:1059
namespace f4m_142934400 {
template <class T>
struct FR2MatrixVTC
{
    std::vector<T> data;
    unsigned int nrows;
    unsigned int ncols;

    FR2MatrixVTC();
    ~FR2MatrixVTC();
};

struct FanFgResidualS
{
    float resOffset;
    float resScale;
    FR2MatrixVTC<float> resMode[4];
};

struct ResidualVec : std::vector<FanFgResidualS, std::allocator<FanFgResidualS> >
{
    void std_vector_resize_4(size_t _Newsize);
};

void ResidualVec::std_vector_resize_4(size_t _Newsize)
{
    if (_Newsize < size())
        erase(begin() + _Newsize, end());
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        _Reserve(_Newsize - size());
        size_t _Count = _Newsize - size();
        FanFgResidualS* _First = this->_Mylast;
        for (; 0 < _Count; --_Count, ++_First)
            _Alval.construct(_First);
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace f4m_142934400

// @f4 0x1429345b0
// FR2MatrixVTC<float>::subMatrix   matrixvt.hpp:1067
namespace f4m_1429345c0 {
// src: PC_PDB_2019 0x140003110
inline void __cdecl operator delete(void* p)
{
    MemoryManager::Instance().Deallocate(p, false);
}


void fr2Assert_f(const char* file, unsigned int line);

enum MEM_CONTEXT
{
};

// src: PC_PDB_2019 0x1400078e0
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }

    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

template <class T>
class FR2MatrixVTC
{
public:
    FR2MatrixVTC(unsigned int rows, unsigned int cols)
        : nrows(rows), ncols(cols)
    {
        data.resize(rows * cols);
    }

    // @f4-second-body 0x140692d30
    FR2MatrixVTC(const FR2MatrixVTC& from)
        : nrows(from.nrows), ncols(from.ncols)
    {
        AutoMemContext context(static_cast<MEM_CONTEXT>(77), false, 0, 0);
        const unsigned int& rows = nrows; // Q14: load the row count before the column count.
        data.resize(rows * ncols);
        if (data.size() && from.data.size())
            memcpy(data.data(), from.data.data(), sizeof(T) * (rows * ncols));
    }

    ~FR2MatrixVTC() {}

    FR2MatrixVTC subMatrix(unsigned int firstRow, unsigned int firstCol, unsigned int numRowsSub, unsigned int numColsSub) const;

    std::vector<T> data;
    unsigned int nrows;
    unsigned int ncols;
};

// src: PC_PDB_2019 0x1429345c0
template <>
FR2MatrixVTC<float> FR2MatrixVTC<float>::subMatrix(unsigned int firstRow, unsigned int firstCol, unsigned int numRowsSub, unsigned int numColsSub) const
{
    if (firstCol + numColsSub > ncols || firstRow + numRowsSub > nrows)
        fr2Assert_f("g:\\_f4\\code\\gamesln\\facegen\\matrixVT.hpp", 1069);

    FR2MatrixVTC<float> retval(numRowsSub, numColsSub);
    if (numRowsSub && numColsSub)
    {
        for (unsigned int row = 0; row < retval.nrows; ++row)
        {
            const float* srcRow = &data[static_cast<size_t>(firstRow + row) * ncols];
            const float* srcCol = &srcRow[firstCol]; // Q14: form the source column offset before the destination stride.
            memcpy(&retval.data[static_cast<size_t>(row) * retval.ncols], srcCol, sizeof(float) * retval.ncols);
        }
    }
    return retval;
}
}   // namespace f4m_1429345c0

// @f4 0x142b50d50
// `dynamic initializer for 'std::_Error_objects<int>::_Generic_object''   xmemory0:627
namespace f4m_142b50d60 {
void destroy_Generic_object();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Generic_object()
{
    atexit_f(destroy_Generic_object);
}
}   // namespace f4m_142b50d60

// @f4 0x142b50d60
// `dynamic initializer for 'std::_Error_objects<int>::_Iostream_object''   xmemory0:627
namespace f4m_142b50d70 {
void destroy_Iostream_object();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Iostream_object()
{
    atexit_f(destroy_Iostream_object);
}
}   // namespace f4m_142b50d70

// @f4 0x142b50d70
// `dynamic initializer for 'std::_Error_objects<int>::_System_object''   xmemory0:627
namespace f4m_142b50d80 {
void destroy_System_object();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_System_object()
{
    atexit_f(destroy_System_object);
}
}   // namespace f4m_142b50d80

// @f4 0x142b50d80
// `dynamic initializer for 'std::num_put<char,std::back_insert_iterator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::id''   xmemory0:627
namespace f4m_142b50d90 {
extern __int64 std_num_put_id;

void init_id()
{
	std_num_put_id = 0;
}
}   // namespace f4m_142b50d90

// @f4 0x142b50d90
// `dynamic initializer for 'std::num_put<wchar_t,std::back_insert_iterator<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > > >::id''   xmemory0:627
namespace f4m_142b50da0 {
extern __int64 std_num_put_id_2;

void init_id_2()
{
	std_num_put_id_2 = 0;
}
}   // namespace f4m_142b50da0

// @f4 0x142b50da0
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142b50db0 {
extern float DEG_1_f;
extern float DAT_142c52e94;
extern float DEG_10_f;

void init_DEG_10()
{
	DEG_10_f = DAT_142c52e94 * DEG_1_f;
}
}   // namespace f4m_142b50db0

// @f4 0x142b50dc0
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142b50dd0 {
extern float DEG_1_f;
extern float DAT_142c5617c;
extern float DEG_120_f;

void init_DEG_120()
{
	DEG_120_f = DAT_142c5617c * DEG_1_f;
}
}   // namespace f4m_142b50dd0

// @f4 0x142b50de0
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142b50df0 {
extern float DEG_1_f;
extern float DAT_142d39f80;
extern float DEG_135_f;

void init_DEG_135()
{
	DEG_135_f = DAT_142d39f80 * DEG_1_f;
}
}   // namespace f4m_142b50df0

// @f4 0x142b50e00
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142b50e10 {
extern float DEG_1_f;
extern float DAT_142d2bb88;
extern float DEG_150_f;

void init_DEG_150()
{
	DEG_150_f = DAT_142d2bb88 * DEG_1_f;
}
}   // namespace f4m_142b50e10

// @f4 0x142b50e20
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b50e30 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b50e30

// @f4 0x142b50e40
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142b50e50 {
extern float DEG_1_f;
extern float DAT_142c54434;
extern float DEG_180_f;

void init_DEG_180()
{
	DEG_180_f = DAT_142c54434 * DEG_1_f;
}
}   // namespace f4m_142b50e50

// @f4 0x142b50e60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b50e70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b50e70

// @f4 0x142b50e80
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142b50e90 {
extern float DEG_1_f;
extern float DEG_270_f;

// Derives DEG_270_f as 270 times DEG_1_f.
void init_DEG_270()
{
    DEG_270_f = DEG_1_f * 270.0f;
}
}   // namespace f4m_142b50e90

// @f4 0x142b50ea0
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142b50eb0 {
extern float DEG_1_f;
extern float DAT_142c6756c;
extern float DEG_30_f;

void init_DEG_30()
{
	DEG_30_f = DAT_142c6756c * DEG_1_f;
}
}   // namespace f4m_142b50eb0

// @f4 0x142b50ec0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142b50ed0 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_142b50ed0

// @f4 0x142b50ee0
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142b50ef0 {
extern float DEG_1_f;
extern float DAT_142c9737c;
extern float DEG_45_f;

void init_DEG_45()
{
	DEG_45_f = DAT_142c9737c * DEG_1_f;
}
}   // namespace f4m_142b50ef0

// @f4 0x142b50f00
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142b50f10 {
extern float DEG_5_f;
extern float DEG_1_f;
extern const float DAT_142c4b1b8;

// Initialises the scaled value from its base setting.
void init_DEG_5()
{
    DEG_5_f = DAT_142c4b1b8 * DEG_1_f;
}
}   // namespace f4m_142b50f10

// @f4 0x142b50f20
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142b50f30 {
extern float DEG_60_f;
extern float DEG_1_f;

// src: PDB 1.10.155 - dynamic initializer for 'DEG_60'
void init_DEG_60()
{
    DEG_60_f = DEG_1_f * 60.0f;
}
}   // namespace f4m_142b50f30

// @f4 0x142b50f40
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142b50f50 {
extern float DEG_1_f;
extern float DAT_142d2bb84;
extern float DEG_75_f;

void init_DEG_75()
{
	DEG_75_f = DAT_142d2bb84 * DEG_1_f;
}
}   // namespace f4m_142b50f50

// @f4 0x142b50f60
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142b50f70 {
extern float DEG_1_f;
extern float DAT_142c4cd98;
extern float DEG_90_f;

void init_DEG_90()
{
	DEG_90_f = DAT_142c4cd98 * DEG_1_f;
}
}   // namespace f4m_142b50f70

// @f4 0x142c0bea0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Generic_object''
namespace f4m_142c0beb0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Generic_object;

void destroy_Generic_object()
{
    std_Error_objects_Generic_object = &DAT_142c67040;
}
}   // namespace f4m_142c0beb0

// @f4 0x142c0beb0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_Iostream_object''
namespace f4m_142c0bec0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_Iostream_object;

void destroy_Iostream_object()
{
    std_Error_objects_Iostream_object = &DAT_142c67040;
}
}   // namespace f4m_142c0bec0

// @f4 0x142c0bec0
// `dynamic atexit destructor for 'std::_Error_objects<int>::_System_object''
namespace f4m_142c0bed0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c67040;
extern void* std_Error_objects_System_object;

void destroy_System_object()
{
    std_Error_objects_System_object = &DAT_142c67040;
}
}   // namespace f4m_142c0bed0
