#include "minigrep.h"

struct Config {
  std::string search_word = "";
  std::string input_dir = "";
  std::string output_file = "./results.txt";
  std::size_t threads = 0;
};

void print_usage(std::string app_name) {
  std::cout << "Usage: " << app_name << "\n"
            << "\t-w\t<search_word>\trequired\n"
            << "\t-i\t<input_dir>\toptional, default = current path\n"
            << "\t-o\t<output_file>\toptional, default = results.txt\n"
            << "\t-t\t<threads>\toptional\n";
}

int main(int argc, char *argv[]) {
  Config cfg;
  std::string l_app_name = argv[0];

  for (int i = 1; i < argc; ++i) {
    std::string a = argv[i];
    if (a == "-w" && i + 1 < argc) {
      cfg.search_word = argv[++i];
    } else if (a == "-i" && i + 1 < argc) {
      cfg.input_dir = argv[++i];
    } else if (a == "-o" && i + 1 < argc) {
      cfg.output_file = argv[++i];
    } else if (a == "-t" && i + 1 < argc) {
      try {
        cfg.threads = std::stoul(argv[++i]);
      } catch (const std::exception &e) {
        std::cerr << "Error: Thread count must be a positive integer.\n";
        return 1;
      }
      if (0 < cfg.threads && cfg.threads < 1) {
        std::cerr << "Error: Thread count must be a positive integer.\n";
        return 1;
      }
    } else if (a == "-h") {
      print_usage(argv[0]);
      return 0;
    } else {
      std::cerr << "Unknown option: " << a << "\n";
      print_usage(argv[0]);
      return 1;
    }
  }
  if (cfg.search_word.empty()) {
    std::cout << "Error: No search word provided. Try " << l_app_name
              << " -h\n";
    return 1;
  }

  fs::path l_input_path = fs::current_path();
  if (!cfg.input_dir.empty()) {
    if (!fs::exists(cfg.input_dir)) {
      std::cerr << "Error: Path \"" << cfg.input_dir << "\" does not exist.\n";
      return 1;
    }
    l_input_path = fs::canonical(cfg.input_dir);
    if (!fs::is_directory(l_input_path)) {
      std::cerr << "Error: Path " << l_input_path << " is not a directory.\n";
      return 1;
    }
  }

  fs::path l_output_path = fs::current_path();
  l_output_path.append(cfg.output_file);
  if (l_output_path.extension() != ".txt" || fs::is_directory(l_output_path)) {
    std::cerr << "Error: Output file should be a txt file.\n";
    return 1;
  }

  Minigrep grep(l_app_name, cfg.search_word, l_input_path, l_output_path,
                cfg.threads);

  auto start = std::chrono::high_resolution_clock::now();

  grep.run();

  auto end = std::chrono::high_resolution_clock::now();

  auto duration =
      std::chrono::duration_cast<std::chrono::microseconds>(end - start);

  std::cout << "Execution time: " << duration.count() << " microseconds\n";
  return 0;
}
