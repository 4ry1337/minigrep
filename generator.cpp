#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>
#include <thread>

namespace fs = std::filesystem;

struct Config {
  int num_files = 10;
  int lines_per_file = 1000;
  int words_per_line = 10;
  std::string out_dir = "./test";
  std::string dict_file = "./dict.txt";
};

void print_usage(const char *prog) {
  std::cout
      << "Usage: " << prog << " [options]\n\n"
      << "Options:\n"
      << "\t-n <num_files>         Number of .txt files to generate (default "
         "10)\n"
      << "\t-l <lines_per_file>    Number of lines per file (default 1000)\n"
      << "\t-w <words_per_line>    Words per line (default 10)\n"
      << "\t-o <out_dir>           Output directory (default ./out)\n"
      << "\t-d <dict_file>         Path to dictionary file (one word per "
         "line)\n"
      << "\t-h                     Show this help\n\n"
      << "Example:\n"
      << prog << " -n 100 -l 20000 -w 12 -d ./dict.txt -o ./test\n";
}

std::size_t core_count() {
  std::size_t l_cores = std::thread::hardware_concurrency();
  // return 1 if something wrong
  return l_cores > 0 ? l_cores : 1;
}

std::vector<std::string> load_dictionary(const std::string &path) {
  std::vector<std::string> dict;
  if (path.empty())
    return dict;
  std::ifstream in(path);
  if (!in) {
    std::cerr << "Warning: cannot open dictionary file '" << path << "'.\n";
    exit(1);
  }
  std::string w;
  while (in >> w)
    if (!w.empty())
      dict.push_back(w);
  return dict;
}

int main(int argc, char **argv) {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  unsigned long long seed = std::random_device{}();
  Config cfg;

  for (int i = 1; i < argc; ++i) {
    std::string a = argv[i];
    if (a == "-n" && i + 1 < argc) {
      cfg.num_files = std::stoi(argv[++i]);
    } else if (a == "-l" && i + 1 < argc) {
      cfg.lines_per_file = std::stoi(argv[++i]);
    } else if (a == "-w" && i + 1 < argc) {
      cfg.words_per_line = std::stoi(argv[++i]);
    } else if (a == "-o" && i + 1 < argc) {
      cfg.out_dir = argv[++i];
    } else if (a == "-d" && i + 1 < argc) {
      cfg.dict_file = argv[++i];
    } else if (a == "-h") {
      print_usage(argv[0]);
      return 0;
    } else {
      std::cerr << "Unknown option: " << a << "\n";
      print_usage(argv[0]);
      return 1;
    }
  }

  if (cfg.num_files <= 0 || cfg.lines_per_file <= 0 ||
      cfg.words_per_line <= 0) {
    std::cerr
        << "num_files, lines_per_file, and words_per_line must be positive.\n";
    return 1;
  }

  std::vector<std::string> dict = load_dictionary(cfg.dict_file);

  fs::path out_path = fs::path(cfg.out_dir);
  std::error_code ec;
  fs::create_directories(out_path, ec);
  if (ec) {
    std::cerr << "Failed to create output directory: " << ec.message() << "\n";
    return 1;
  }

  std::mt19937_64 rng(seed);
  std::uniform_int_distribution<size_t> word_dist(0, dict.size() - 1);

  std::cout << "Generator config:\n";
  std::cout << "\tfiles: " << cfg.num_files << "\n";
  std::cout << "\tlines/file: " << cfg.lines_per_file << "\n";
  std::cout << "\twords/line: " << cfg.words_per_line << "\n";
  std::cout << "\tout_dir: " << out_path << "\n";
  std::cout << "\tdict: " << cfg.dict_file << " [" << dict.size()
            << " words]\n";

  for (int f = 1; f <= cfg.num_files; ++f) {
    std::ostringstream file_name;
    file_name << "file_" << std::setw(4) << std::setfill('0') << f << ".txt";
    fs::path out_file_path = out_path / file_name.str();
    std::ofstream out(out_file_path, std::ios::binary);
    if (!out) {
      std::cerr << "Failed to open " << out_file_path << " for writing\n";
      return 1;
    }

    for (int ln = 0; ln < cfg.lines_per_file; ++ln) {
      for (int w = 0; w < cfg.words_per_line; ++w) {
        if (w != 0)
          out << ' ';
        out << dict[word_dist(rng)];
      }
      out << '\n';
    }
    out.close();

    if (f % 10 == 0 || f == cfg.num_files) {
      std::cout << "Written " << f << " / " << cfg.num_files << " files\r"
                << std::flush;
    }
  }
  std::cout << "\nDone. Generated files are in: " << out_path << "\n";
  return 0;
}
