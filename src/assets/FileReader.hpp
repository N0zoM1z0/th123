#pragma once

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *handle);
extern "C" __declspec(dllimport) int __stdcall WriteFile(
    void *file, const void *buffer, unsigned long bytes_to_write,
    unsigned long *bytes_written, void *overlapped);
extern "C" __declspec(dllimport) unsigned long __stdcall SetFilePointer(
    void *file, long distance, long *distance_high, unsigned long origin);
extern "C" __declspec(dllimport) void *__stdcall CreateFileA(
    const char *path, unsigned long access, unsigned long share_mode,
    void *security_attributes, unsigned long creation_disposition,
    unsigned long flags, void *template_file);

namespace th123 {

typedef void *FileHandle;
typedef unsigned long FileSize;

class FileReaderOwner;

} // namespace th123

class CFileReader {
public:
    CFileReader() : file(0) {}
    explicit CFileReader(const char *path);
    virtual ~CFileReader();
    virtual bool read(void *destination, th123::FileSize size);
    virtual th123::FileSize last_read_size() const;
    virtual long seek(long offset, int origin);
    virtual th123::FileSize size() const;

    bool is_open() const { return file != 0; }

protected:
    friend class th123::FileReaderOwner;

    th123::FileHandle file;
    th123::FileSize bytes_read;
};

namespace th123 {

using ::CFileReader;

} // namespace th123

class CFileWriter {
public:
    explicit CFileWriter(const char *path)
    {
        file = CreateFileA(path, 0x40000000u, 0, 0, 2, 0x80, 0);
        if (file == reinterpret_cast<th123::FileHandle>(-1))
            file = 0;
    }

    virtual ~CFileWriter()
    {
        if (file != 0)
            CloseHandle(file);
    }

    virtual bool write(const void *source, th123::FileSize size)
    {
        return WriteFile(file, source, size, &bytes_written, 0) != 0;
    }

    virtual th123::FileSize last_write_size() const { return bytes_written; }

    virtual long seek(long offset, int origin)
    {
        return SetFilePointer(file, offset, 0, origin);
    }

    bool is_open() const { return file != 0; }

protected:
    th123::FileHandle file;
    th123::FileSize bytes_written;
};

namespace th123 {

using ::CFileWriter;

} // namespace th123

class CPackageFileReader : public CFileReader {
public:
    explicit CPackageFileReader(const char *path);
    virtual bool read(void *destination, th123::FileSize size);
    virtual long seek(long offset, int origin);
    virtual th123::FileSize size() const;

    th123::FileSize entry_size;
    th123::FileSize entry_offset;
    th123::FileSize position;
    unsigned char xor_key;
    unsigned char reserved_19[3];
};

namespace th123 {

using ::CPackageFileReader;

class FileReaderOwner {
public:
#ifdef TH123_FILE_READER_OWNER_CTOR_OUT_OF_LINE
    FileReaderOwner();
#else
    FileReaderOwner() : reader(0) {}
#endif
#ifdef TH123_FILE_READER_OWNER_DTOR_VISIBLE
    ~FileReaderOwner()
    {
        if (reader != 0)
            delete reader;
    }
#else
    ~FileReaderOwner();
#endif

    bool open(const char *path);

    CFileReader *reader;
};

FileHandle __stdcall open_package_file_entry(
    const char *path,
    FileSize *entry_size,
    FileSize *entry_offset);

} // namespace th123
