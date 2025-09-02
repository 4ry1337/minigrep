#ifndef MINIGREP_H
#define MINIGREP_H

#include <cmath>
#include <condition_variable>
#include <cstddef>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <mutex>
#include <ostream>
#include <queue>
#include <string>
#include <thread>
#include <vector>

namespace fs = std::filesystem;

static std::string s_extention = ".txt";

class Minigrep {
private:
  std::string m_app_name;
  std::string m_search_word;
  fs::path m_input_path;
  fs::path m_output_path;
  std::size_t m_thread_count;

  std::queue<fs::path> m_files;
  std::ofstream m_output_file;
  std::mutex m_mutex;
  void set_files();
  void set_output_file();
  void scan_file(std::size_t thread_id);
  std::size_t core_count() {
    std::size_t l_cores = std::thread::hardware_concurrency();
    // return 1 if something wrong
    return l_cores > 0 ? l_cores : 1;
  }

public:
  Minigrep(std::string app_name, std::string search_word, fs::path input_path,
           fs::path output_path, std::size_t thread_count = 0)
      : m_app_name(app_name), m_search_word(search_word),
        m_input_path(input_path), m_output_path(output_path),
        m_thread_count(thread_count) {
    set_files();
    set_output_file();

    if (m_thread_count == 0) {
      std::size_t l_core_count = core_count();
      m_thread_count = std::ceil(m_files.size() / l_core_count) * l_core_count;
      if (l_core_count > m_files.size())
        m_thread_count = m_files.size();
    }

    std::cout << "word to find \"" << m_search_word << "\"\n"
              << "\tinput_dir = " << m_input_path << "\n"
              << "\toutput_file = " << m_output_path << "\n"
              << "\tfiles = " << m_files.size() << "\n"
              << "\tthreads = " << m_thread_count << "\n";
  }

  ~Minigrep() {
    if (m_output_file.is_open()) {
      std::cout << "Finished writing into the file\n";
      m_output_file.close();
    }
  }

  void run();
};

#endif // !MINIGREP_H
