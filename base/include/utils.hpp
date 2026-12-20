#pragma once

#include <filesystem>
#include <string>

#if defined(_WINDOWS)
  #include <windows.h>
#elif defined(_MACOSX)
  #include <mach-o/dyld.h>
#elif defined(_LINUX)
  #include <unistd.h>
  #include <limits.h>
#endif

namespace RTVE {
  static std::filesystem::path getExePath() {
#if defined(_WINDOWS)
    wchar_t buffer[MAX_PATH];
    GetModuleFileNameW(NULL, buffer, MAX_PATH);
    return std::filesystem::path(buffer).parent_path();
  
#elif defined(_MACOSX)
    char buffer[PATH_MAX];
    uint32_t size = sizeof(buffer);
    if (_NSGetExecutablePath(buffer, &size) == 0)
      return std::filesystem::canonical(std::filesystem::path(buffer)).parent_path();
    return std::filesystem::current_path(); // Fallback
  
#elif defined(_LINUX)
    char buffer[PATH_MAX];
    ssize_t len = readlink("/proc/self/exe", buffer, sizeof(buffer) - 1);
    if (len != -1) {
      buffer[len] = '\0';
      return std::filesystem::path(buffer).parent_path();
    }
    return std::filesystem::current_path(); // Fallback
#else
    return std::filesystem::current_path(); // Generic fallback
#endif
  }


  class Path {
  public:
    Path(const std::filesystem::path& pPath, bool pRelativeToExe = true) {
      if (pRelativeToExe) {
        mPath = sExePath;
        mPath /= pPath;
      }
      else mPath = pPath;
    }
    Path(std::filesystem::path&& pPath, bool pRelativeToExe = true) {
      if (pRelativeToExe) {
        mPath = sExePath;
        mPath /= std::move(pPath);
      }
      else mPath = std::move(pPath);
    }

    std::string string() const {
      return mPath.string();
    }

    const char* c_str() {
      return mPath.c_str();
    }

    std::filesystem::path mPath;
    inline static const std::filesystem::path sExePath {getExePath()};
  private:
  };
}
