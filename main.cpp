#include "xsd.h"

#include <filesystem>

#include <iostream>
#include <string>
#include <sstream>
#include <vector>

inline char separator() {
#ifdef _WIN32
    return '\\';
#else
    return '/';
#endif
}

auto get_directory(const std::string &path) {
    std::string directory;
    const auto sep = separator();
    if (const size_t last_slash_idx = path.rfind(sep); std::string::npos != last_slash_idx) {
        directory = path.substr(0, last_slash_idx);
    }

    return directory;
}

bool validate_file(const std::string &path) {
    const auto file_directory = get_directory(path);

    const auto wd = std::filesystem::current_path();

    std::filesystem::current_path(file_directory);

    const auto result = validate(path.c_str());

    std::filesystem::current_path(wd);

    return result == 0;
}

bool path_in_ignore_list(const std::vector<std::string> &ignore_list, const std::string &path) {
    for (const auto &ignore: ignore_list) {
        if (path == ignore) {
            return true;
        }
    }

    return false;
}

auto get_relative_path(const std::string &path, const std::string &root) {
    auto out_path = path;
    out_path.replace(out_path.find(root), root.length(), "");

    return out_path;
}

auto run(const std::string &root_directory, const std::vector<std::string> &ignore_list) {
    using std::filesystem::recursive_directory_iterator;
    std::vector<std::string> result;
    for (const auto &entry: recursive_directory_iterator(root_directory)) {
        if (const auto path = entry.path().string(); path.ends_with(".xsd")) {
            if (path_in_ignore_list(ignore_list, path)) {
                continue;
            }
            if (validate_file(path)) {
                const auto out_path = get_relative_path(path, root_directory);
                result.emplace_back(out_path);
            }
        }
    }

    return result;
}

int main(const int argc, char *argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " root_directory" << " [files to ignore]" << std::endl;
        return 1;
    }

    const auto root = std::string(argv[1]);
    std::vector<std::string> ignore_list{};
    for (int i = 2; i < argc; ++i) {
        ignore_list.emplace_back(argv[i]);
    }

    const auto result = run(root, ignore_list);
    if (result.empty()) {
        std::cerr << "No valid files found!" << std::endl;
        return 1;
    }

    for (const auto &directory: result) {
        std::cout << directory << std::endl;
    }

    return 0;
}
