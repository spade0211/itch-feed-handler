#include <exception>
#include <iostream>

#include "decode.h"
#include "load_file.h"

int main(int argc, char** argv) {
  if (argc < 2) {
    std::cerr << "Usage: itch_print <file>\n";
    return 1;
  }

  try {
    const auto data = load_file(argv[1]);
    std::cout << "File size: " << data.size() << "\n";
  } catch (const std::exception& error) {
    std::cerr << argv[1] << ": " << error.what() << "\n";
    return 1;
  }

  return 0;
}
