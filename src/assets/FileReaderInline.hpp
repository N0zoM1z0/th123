#pragma once

#include "FileReader.hpp"

extern "C" __declspec(dllimport) int __stdcall ReadFile(
    void *file, void *buffer, unsigned long bytes_to_read,
    unsigned long *bytes_read, void *overlapped);
extern "C" __declspec(dllimport) unsigned long __stdcall GetFileSize(
    void *file, unsigned long *size_high);

inline CFileReader::CFileReader(const char *path)
{
    file = CreateFileA(path, 1, 1, 0, 3, 0x80, 0);
    if (file == reinterpret_cast<th123::FileHandle>(-1))
        file = 0;
}

inline CFileReader::~CFileReader()
{
    if (file != 0)
        CloseHandle(file);
}

inline bool CFileReader::read(void *destination, th123::FileSize size)
{
    return ReadFile(file, destination, size, &bytes_read, 0) != 0;
}

inline th123::FileSize CFileReader::last_read_size() const
{
    return bytes_read;
}

inline long CFileReader::seek(long offset, int origin)
{
    return SetFilePointer(file, offset, 0, origin);
}

inline th123::FileSize CFileReader::size() const
{
    return GetFileSize(file, 0);
}
