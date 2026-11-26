#ifndef __COMMON_UTILS_H__
#define __COMMON_UTILS_H__

#include <filesystem>
#include <vector>

enum PEArchitecture
{
    PE_ARCH_ERROR = -1,
    PE_ARCH_UNKNOWN = 0,
    PE_ARCH_X86 = 1,    // 32-bit (0x014c)
    PE_ARCH_X64 = 2     // 64-bit (0x8664)
};

std::wstring Utf8ToWide(const std::string& utf8);
std::string WideToUtf8(const std::wstring& wide);
bool readRawFile(const std::string& utf8_path, std::vector<uint8_t>& data);
std::filesystem::path getExecutablePath();
std::filesystem::path getSystemPath();
bool isFileExists(const std::filesystem::path &path);
bool isFileReadOnly(const std::filesystem::path &path);
PEArchitecture GetPEArchitecture(const char* filePath);
bool RunProcessSilent(const std::string& cmd, std::string& output);
std::string OpenChooseFileDialogNative(void* hwnd, const wchar_t *title = nullptr, const wchar_t *filter = nullptr, unsigned long flags = 0x1808); // OFN_NOCHANGEDIR | OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST
std::string OpenSaveFileDialogNative(void* hwnd, const wchar_t *title = nullptr, const wchar_t *filter = nullptr, unsigned long flags = 0x200E); // OFN_HIDEREADONLY | OFN_CREATEPROMPT | OFN_NOCHANGEDIR | OFN_CREATEPROMPT
std::string OpenFolderDialogNative(void* hwnd, const wchar_t *title = nullptr, unsigned int flags = 0x41);

#endif /* __COMMON_UTILS_H__ */