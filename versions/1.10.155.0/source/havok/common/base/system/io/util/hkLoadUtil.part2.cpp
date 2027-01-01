#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141a82410
// hkLoadUtil::toArray   hkloadutil.cpp:37
namespace f4m_141a82420 {
class hkSeekableStreamReader;

// Havok 2014.1 hkStreamReader.h
class hkStreamReader : public hkReferencedObject
{
public:
	virtual hkBool isOk() const = 0;
	virtual int read(void* buf, int nbytes) = 0;
	virtual int skip(int nbytes);
	virtual int peek(void* buf, int n);
	virtual hkSeekableStreamReader* isSeekTellSupported() { return 0; }
};

class hkSeekableStreamReader : public hkStreamReader
{
public:
	enum SeekWhence { STREAM_SET = 0, STREAM_CUR = 1, STREAM_END = 2 };
	virtual hkResult seek(int offset, SeekWhence whence) = 0;
	virtual int tell() const = 0;
};

// Havok 2014.1 hkFileSystem.h
class hkFileSystem : public hkReferencedObject
{
public:
	enum Result
	{
		RESULT_OK = 0,
		RESULT_ERROR,
		RESULT_NOT_IMPLEMENTED
	};

	enum OpenFlags
	{
		OPEN_BUFFERED = 1,
		OPEN_TRUNCATE = 2,
		OPEN_DEFAULT_READ = OPEN_BUFFERED,
		OPEN_DEFAULT_WRITE = OPEN_BUFFERED | OPEN_TRUNCATE
	};

	struct TimeStamp
	{
		TimeStamp() : m_time(0) {}
		hkUint64 m_time;
	};

	struct Entry
	{
		enum FlagValues
		{
			F_ISFILE = 1,
			F_ISDIR = 2,
			F_ISUNKNOWN = 4
		};
		typedef hkFlags<FlagValues, hkUint32> Flags;

		Entry() : m_fs(0), m_mtime(), m_size(-1), m_flags(0) {}
		hkInt64 getSize() const { return m_size; }

		// Entry::openReader (name not in the symbol map)
		hkRefNew<hkStreamReader> hkFileSystem_Entry_openReader(OpenFlags flags) const;

		hkFileSystem* m_fs;
		hkStringPtr m_path;
		TimeStamp m_mtime;
		hkInt64 m_size;
		Flags m_flags;
	};

	virtual hkRefNew<hkStreamReader> openReader(const char* name, OpenFlags flags = OPEN_DEFAULT_READ) = 0;
	virtual void* openWriter(const char* name, OpenFlags flags = OPEN_DEFAULT_WRITE) = 0;
	virtual Result remove(const char* path);
	virtual Result mkdir(const char* path);
	virtual Result stat(const char* path, Entry& entryOut) = 0;
};

extern hkFileSystem* hkSingleton_s_instance;   // hkSingleton<hkFileSystem>::s_instance (static member name not in the symbol map)

// Havok 2014.1 hkLoadUtil.h
class hkLoadUtil
{
public:
	bool toArray(hkArrayBase<char>& out, hkMemoryAllocator& mem);

private:
	const char* m_fileName;
	hkRefPtr<hkStreamReader> m_reader;
};

// src: PC_PDB_2019 0x141a82420
bool hkLoadUtil::toArray(hkArrayBase<char>& out, hkMemoryAllocator& mem)
{
	hkRefPtr<hkStreamReader> sr;
	hkLong pos = -1;
	if (m_fileName)
	{
		hkFileSystem::Entry entry;
		switch (hkSingleton_s_instance->stat(m_fileName, entry))
		{
			case hkFileSystem::RESULT_OK:
			{
				sr = entry.hkFileSystem_Entry_openReader(hkFileSystem::OPEN_DEFAULT_READ);
				if (sr == 0)
				{
					return false;
				}
				out._reserve(mem, out.getSize() + int(entry.getSize()));
				break;
			}
			case hkFileSystem::RESULT_ERROR:
			{
				return false;
			}
			case hkFileSystem::RESULT_NOT_IMPLEMENTED:
			{
				sr = hkSingleton_s_instance->openReader(m_fileName);
				if (sr == 0)
				{
					return false;
				}
				break;
			}
		}
	}
	else if (m_reader && m_reader->isOk())
	{
		sr = m_reader;
		if (hkSeekableStreamReader* s = sr->isSeekTellSupported())
		{
			pos = s->tell();
		}
	}
	else
	{
		return false;
	}

	char buf[4096];
	bool ok;
	while (1)
	{
		int n = sr->read(buf, sizeof(buf));
		if (n <= 0)
		{
			ok = (n == 0);
			break;
		}
		int oldSize = out.getSize();
		if (out._trySetSize(mem, oldSize + n) != HK_SUCCESS)
		{
			ok = false;
			break;
		}
		hkMemUtil::memCpy(out.begin() + oldSize, buf, n);
	}
	if (pos != -1)
	{
		sr->isSeekTellSupported()->seek(int(pos), hkSeekableStreamReader::STREAM_SET);
	}
	return ok;
}
}   // namespace f4m_141a82420
