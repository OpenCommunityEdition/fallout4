#include "f4_common.h"
#include "MemoryManager.h"
#include <string>
#include <vector>
#include <cstdio>
#include <string.h>

// @f4 0x142930720
// fanWriteFgFile   fanfgfile.cpp:643
namespace f4m_142930730 {
inline void operator delete(void *memory) throw() {
    MemoryManager::Instance().Deallocate(memory, false);
}

class FutBinaryFileC {
  public:
    explicit FutBinaryFileC(const std::string &fileId);
    virtual ~FutBinaryFileC() { close(); }
    virtual bool openForRead(const std::string &);
    virtual bool openForOverwrite(const std::string &);
    virtual bool openForUpdate(const std::string &);
    virtual bool openForAppend(const std::string &);
    virtual bool writeHeader(const void *, unsigned, unsigned);
    virtual bool readHeader(void *, unsigned, unsigned);
    virtual bool read(void *, unsigned, unsigned);
    virtual bool write(const void *, unsigned, unsigned);
    virtual bool seek(long);
    virtual void close();
    std::string m_fname;
    std::string fileId;
    FILE *fptr;
};
template <class T> struct FR2MatrixVTC {
  public:
    std::vector<T> data;
    unsigned nrows, ncols;
};
struct FanFgResidualS {
    float resOffset, resScale;
    FR2MatrixVTC<float> resMode[2][2];

    float sampleValue(int row, int col, unsigned index) const {
        return resMode[row][col].data.begin()[index];
    }
};
struct FanFgFileDataS {
    unsigned egmKey, egtKey;
    FR2MatrixVTC<float> coord[2][2];
    std::vector<FanFgResidualS> residualCtrls;
    std::vector<unsigned char> detailTexJpeg;
};

extern bool writeCoordData(FutBinaryFileC *, unsigned, unsigned, unsigned, unsigned,
                           const FR2MatrixVTC<float> *, const FR2MatrixVTC<float> *,
                           const FR2MatrixVTC<float> *, const FR2MatrixVTC<float> *);
extern void fr2Assert(const char *file, int line);
// This call consumes the samples after quantization and the JPEG bytes in the output file.
extern bool FutBinaryFileC_write(FutBinaryFileC *, const void *, unsigned, unsigned);
enum FutErrorCodeE { FutInvalidData = 6 };
extern void futSetLastError(FutErrorCodeE, std::string);

static inline short quantize(float value) {
    double scaled = value * 1000.0 + 0.5;
    int integer = static_cast<int>(scaled);
    if (scaled <= 0 && double(integer) != scaled)
        --integer;
    return static_cast<short>(integer);
}

// src: PC_PDB_2019 0x142930730
bool fanWriteFgFile(const std::string &fname, const FanFgFileDataS &fgData) {
    FutBinaryFileC bfile("FRFG0001");
    if (!bfile.openForOverwrite(fname))
        return false;
    unsigned residuals = static_cast<unsigned>(fgData.residualCtrls.size());
    bool detailTexture = fgData.detailTexJpeg.size() != 0;
    if (!writeCoordData(&bfile, fgData.egmKey, fgData.egtKey, residuals, detailTexture ? 1 : 0,
                        &fgData.coord[0][0], &fgData.coord[0][1], &fgData.coord[1][0],
                        &fgData.coord[1][1]))
        return false;
    std::vector<short> tmpVect;
    if (residuals) {
        for (unsigned i = 0; i < residuals; ++i) {
            for (int row = 0; row < 2; ++row) {
                for (int col = 0; col < 2; ++col) {
                    unsigned count = fgData.residualCtrls[i].resMode[row][col].ncols;
                    if (count != fgData.coord[row][col].nrows)
                        fr2Assert("FanFgFile.cpp", 679);
                    if (count != fgData.coord[row][col].nrows) {
                        futSetLastError(FutInvalidData, fname);
                        return false;
                    }
                    tmpVect.resize(count);
                    for (unsigned j = 0; j < count; ++j) {
                        short &dest = tmpVect[j];
                        const float sample = fgData.residualCtrls[i].sampleValue(row, col, j);
                        dest = quantize(sample);
                    }
                    if (!FutBinaryFileC_write(&bfile, tmpVect.data(), sizeof(short), count))
                        return false;
                }
            }
            if (!FutBinaryFileC_write(&bfile, &fgData.residualCtrls[i].resOffset, sizeof(float), 1))
                return false;
        }
    }
    if (detailTexture) {
        unsigned bufferSize = static_cast<unsigned>(fgData.detailTexJpeg.size());
        if (!FutBinaryFileC_write(&bfile, &bufferSize, sizeof(bufferSize), 1))
            return false;
        if (!FutBinaryFileC_write(&bfile, fgData.detailTexJpeg.data(), 1, bufferSize))
            return false;
    }
    return true;
}
}   // namespace f4m_142930730

// @f4 0x142930cf0
// fanWriteFgToBuffer   fanfgfile.cpp:748
namespace f4m_142930d00 {
inline void* operator new(size_t size)
{
	return MemoryManager::Instance().Allocate(size, 0, false);
}

inline void operator delete(void* memory)
{
	MemoryManager::Instance().Deallocate(memory, false);
}

template <class T>
class FR2MatrixVTC
{
public:
	std::vector<T> data;
	unsigned int nrows;
	unsigned int ncols;

	unsigned int numRows() const { return nrows; }
	unsigned int numCols() const { return ncols; }
	const T& rc(size_t row, size_t col) const { return data[row * ncols + col]; }

	// row view; layout (p, n) as in the symbols of the unit
	class RowConstT
	{
	public:
		RowConstT(const T* p_, size_t n_) : p(p_), n(n_) {}
		const T& operator[](size_t i) const { return p[i]; }
	private:
		const T* p;
		const size_t n;
	};
	RowConstT operator[](size_t row) const { return RowConstT(data.data() + row * ncols, ncols); }
};

struct FanFgResidualS
{
	float resOffset;
	float resScale;
	FR2MatrixVTC<float> resMode[2][2];
};

struct FanFgFileDataS
{
	unsigned int egmKey;
	unsigned int egtKey;
	FR2MatrixVTC<float> coord[2][2];
	std::vector<FanFgResidualS> residualCtrls;
	std::vector<unsigned char> detailTexJpeg;
};

enum FutErrorCodeE
{
	futErrorFileFormat = 6
};

void futSetLastError(FutErrorCodeE code, std::string message);

// @f4-second-body 0x142931fc0
void appendToBuffer(std::vector<char>& buffer, const void* data, unsigned int elemSize, unsigned int numElems)
{
	const char* bytes = (const char*)data;
	for (unsigned int i = 0; i < numElems; ++i)
	{
		for (unsigned int j = 0; j < elemSize; ++j)
			buffer.push_back(bytes[j]);
		bytes += elemSize;
	}
}

// Q14: rounding helper of the unit (scale to fixed point, round half up)
inline short fanCoordToShort(float val)
{
	const double scale = 1000.0;
	double scaled = val * scale + 0.5;
	int result = (int)scaled;
	if (!(scaled > 0.0) && (double)result != scaled)
		--result;
	return (short)result;
}

inline void fanCoordToShort(float val, short& out)
{
	out = fanCoordToShort(val);
}

static const char* const fanFgFileId = "FRFG0001";

// src: PC_PDB_2019 0x142930d00
bool fanWriteFgToBuffer(std::vector<char>& buffer, const FanFgFileDataS& fgData)
{
	buffer.resize(8);
	memcpy(&buffer[0], fanFgFileId, 8);

	unsigned int numResiduals = (unsigned int)fgData.residualCtrls.size();
	unsigned int hasDetailImg = fgData.detailTexJpeg.size() > 0;
	unsigned int numGs = fgData.coord[0][0].numRows();
	unsigned int numGa = fgData.coord[0][1].numRows();
	unsigned int numTs = fgData.coord[1][0].numRows();
	unsigned int numTa = fgData.coord[1][1].numRows();

	appendToBuffer(buffer, &fgData.egmKey, 4, 1);
	appendToBuffer(buffer, &fgData.egtKey, 4, 1);
	appendToBuffer(buffer, &numGs, 4, 1);
	appendToBuffer(buffer, &numGa, 4, 1);
	appendToBuffer(buffer, &numTs, 4, 1);
	appendToBuffer(buffer, &numTa, 4, 1);
	appendToBuffer(buffer, &numResiduals, 4, 1);
	appendToBuffer(buffer, &hasDetailImg, 4, 1);

	unsigned int bufferSize = 40;

	if (numGs > 0)
	{
		std::vector<short> tmpVect;
		tmpVect.resize(numGs);
		for (unsigned int i = 0; i < numGs; ++i)
			tmpVect[i] = fanCoordToShort(fgData.coord[0][0].rc(i, 0));
		appendToBuffer(buffer, &tmpVect[0], 2, numGs);
		bufferSize += numGs * 2;
	}
	if (numGa > 0)
	{
		std::vector<short> tmpVect;
		tmpVect.resize(numGa);
		for (unsigned int i = 0; i < numGa; ++i)
			tmpVect[i] = fanCoordToShort(fgData.coord[0][1].rc(i, 0));
		appendToBuffer(buffer, &tmpVect[0], 2, numGa);
		bufferSize += numGa * 2;
	}
	if (numTs > 0)
	{
		std::vector<short> tmpVect;
		tmpVect.resize(numTs);
		for (unsigned int i = 0; i < numTs; ++i)
			tmpVect[i] = fanCoordToShort(fgData.coord[1][0].rc(i, 0));
		appendToBuffer(buffer, &tmpVect[0], 2, numTs);
		bufferSize += numTs * 2;
	}
	if (numTa > 0)
	{
		std::vector<short> tmpVect;
		tmpVect.resize(numTa);
		for (unsigned int i = 0; i < numTa; ++i)
			tmpVect[i] = fanCoordToShort(fgData.coord[1][1].rc(i, 0));
		appendToBuffer(buffer, &tmpVect[0], 2, numTa);
		bufferSize += numTa * 2;
	}

	if (numResiduals > 0)
	{
		std::vector<short> tmpVect;
		for (unsigned int i = 0; i < numResiduals; ++i)
		{
			for (int a = 0; a < 2; ++a)
			{
				for (int b = 0; b < 2; ++b)
				{
					unsigned int numElems = fgData.residualCtrls[i].resMode[a][b].numCols();
					if (numElems != fgData.coord[a][b].numRows())
					{
						futSetLastError(futErrorFileFormat, "string buffer");
						return false;
					}
					tmpVect.resize(numElems);
					for (unsigned int j = 0; j < numElems; ++j)
					{
						fanCoordToShort(fgData.residualCtrls[i].resMode[a][b][0][j], *(tmpVect.begin() + j));
					}
					appendToBuffer(buffer, &tmpVect[0], 2, numElems);
					bufferSize += numElems * 2;
				}
			}
			appendToBuffer(buffer, &fgData.residualCtrls[i].resOffset, 4, 1);
			bufferSize += 4;
		}
	}

	if (hasDetailImg)
	{
		unsigned int imgSize = (unsigned int)fgData.detailTexJpeg.size();
		appendToBuffer(buffer, &imgSize, 4, 1);
		appendToBuffer(buffer, &fgData.detailTexJpeg[0], 1, imgSize);
		bufferSize += 4 + imgSize;
	}

	return bufferSize == buffer.size();
}
}   // namespace f4m_142930d00
