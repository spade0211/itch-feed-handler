#include <array>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <ios>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

constexpr std::size_t kLengthSize = 2;

std::vector<unsigned char> load_file(const std::string& path) {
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

struct MessageCounts {
  std::uint64_t total = 0;
  std::array<std::uint64_t, 256> by_type{};
};

MessageCounts count_messages(const std::vector<unsigned char>& data) {
  MessageCounts counts;
  std::size_t pos = 0;

  while (data.size() - pos >= kLengthSize) {
    const std::size_t length = (std::size_t{data[pos]} << 8) | data[pos + 1];
    if (length == 0) {
      throw std::runtime_error("Message length is zero at byte " +
                               std::to_string(pos));
    }
    if (pos + length + kLengthSize > data.size()) {
      throw std::runtime_error("Message cut at byte " + std::to_string(pos));
    }
    const unsigned char message_type = data[pos + kLengthSize];
    ++counts.by_type[message_type];
    ++counts.total;
    pos += length + kLengthSize;
  }
  if (data.size() - pos == 1) {
    throw std::runtime_error("One byte left over at byte " +
                             std::to_string(pos));
  }
  return counts;
}

void print_counts(const MessageCounts& counts) {
  std::cout << "Message count: " << counts.total << '\n';
  for (std::size_t i = 0; i < counts.by_type.size(); ++i) {
    if (counts.by_type[i]) {
      std::cout << static_cast<unsigned char>(i) << ' ' << counts.by_type[i]
                << '\n';
    }
  }
}

int main(int argc, char** argv) {
  if (argc < 2) {
    std::cerr << "Usage: itch_count <file>\n";
    return 1;
  }

  try {
    const auto data = load_file(argv[1]);
    const MessageCounts counts = count_messages(data);

    print_counts(counts);

  } catch (const std::exception& error) {
    std::cerr << argv[1] << ": " << error.what() << '\n';
    return 1;
  }

  return 0;
}
