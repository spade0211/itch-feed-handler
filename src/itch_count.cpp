#include <filesystem>
#include <system_error>
#include <vector>
#include <fstream>
#include <ios>
#include <iostream>

int main (int argc, char** argv) {
  
  if (argc < 2) {
    std::cerr << "Usage: itch_count <file>\n";
    return 1;
  }
  
  std::ifstream in (argv[1], std::ios::binary);
  if (!in) {
    std::cerr << "Cannot open " << argv[1] << "\n";
    return 1;
  }
  std::error_code error;
  const auto size = std::filesystem::file_size(argv[1], error);
  if (error) {
    std::cerr << "Cannot get size of " << argv[1] << "\n";
    return 1;
  }
  std::vector <unsigned char> data (size);
  in.read (reinterpret_cast<char*>(data.data()), static_cast<std::streamsize>(data.size()));
  if (!in) {
    std::cerr << "Cannot Read " << argv[1] << "\n";
    return 1;
  }
  std::cout << data.size() << "\n";
}
