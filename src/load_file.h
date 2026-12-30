#pragma once
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <ios>
#include <stdexcept>
#include <string>
#include <vector>

constexpr std::size_t kLengthSize = 2;

inline std::vector<unsigned char> load_file(const std::string& path) {
  std::ifstream in(path, std::ios::binary);
  if (!in) {
    throw std::runtime_error("Cannot open");
  }
  const auto size = std::filesystem::file_size(path);
  std::vector<unsigned char> data(size);
  in.read(reinterpret_cast<char*>(data.data()),
          static_cast<std::streamsize>(data.size()));
  if (!in) {
    throw std::runtime_error("Cannot read");
  }
  return data;
}
