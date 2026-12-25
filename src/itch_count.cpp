#include <array>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <filesystem>
#include <fstream>
#include <ios>
#include <iostream>
#include <string>
#include <vector>

std::vector<unsigned char> load_file(const std::string& path) {
  std::ifstream in(path, std::ios::binary);
  if (!in) {
    throw std::runtime_error("Cannot open " + path);
  }
  const auto size = std::filesystem::file_size(path);
  if (size == 1) {
    throw std::runtime_error("Invalid File; size of one byte " + path);
  }
  std::vector<unsigned char> data(size);
  in.read(reinterpret_cast<char*>(data.data()),
          static_cast<std::streamsize>(data.size()));
  if (!in) {
    throw std::runtime_error("Cannot read " + path);
  }
  return data;
}

int main(int argc, char** argv) {
  if (argc < 2) {
    std::cerr << "Usage: itch_count <file>\n";
    return 1;
  }

  try {
    const auto data = load_file(argv[1]);
    std::cout << "File size: " << data.size() << '\n';
    
    std::size_t pos = 0, message_count = 0;
    std::array<uint64_t, 256> counts{};

    while (data.size() - pos >= 2) {
      const std::size_t length = (std::size_t{data[pos]} << 8) | data[pos + 1];
      if (length == 0) {
        throw std::runtime_error("Invalid read; Length cannot be zero " + std::string(argv[1]));
      }
      else if (pos + length + 2 > data.size()) {
        throw std::runtime_error("Invalid File; Data cut " + std::string(argv[1]));
      }
      unsigned char message_type = data[pos + 2];
      counts [message_type]++;
      message_count++;
      pos += length + 2;
    }
    if (data.size() - pos == 1) {
      throw std::runtime_error("File read error; One bit gap" + std::string(argv[1]));
    }
    std::cout << "Number of messages: " << message_count << '\n';

    for (std::size_t i = 0; i < 256; i++) {
      if (counts[i]) {
        std::cout << static_cast<char>(i) << ' ' << counts[i] << '\n';
      }
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }


  return 0;
}
