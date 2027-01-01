#include <exception>
#include <iostream>
#include <string_view>

#include "decode.h"
#include "load_file.h"

int main(int argc, char** argv) {
  if (argc < 2) {
    std::cerr << "Usage: itch_print <file>\n";
    return 1;
  }

  try {
    const auto data = load_file(argv[1]);
    auto message_start = data.data() + kLengthSize;
    std::cout << "Message type: " << message_start[0] << '\n';
    std::cout << "Stock Locate: " << load_be16(message_start + 1) << '\n';
    std::cout << "Tracking Number: " << load_be16(message_start + 3) << '\n';
    std::cout << "Timestamp: " << load_be48(message_start + 5) << '\n';
    std::cout << "Order Reference Number: " << load_be64(message_start + 11) << '\n';
    std::cout << "Buy / Sell: " << message_start[19] << '\n';
    std::cout << "Shares: " << load_be32(message_start + 20) << '\n';
    std::cout << "Stock : " << std::string_view(reinterpret_cast<const char*>(message_start + 24), 8) << "\n";
    std::cout << "Price : " << load_be32(message_start + 32) << '\n';
  } catch (const std::exception& error) {
    std::cerr << argv[1] << ": " << error.what() << "\n";
    return 1;
  }

  return 0;
}
