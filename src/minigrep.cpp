#include "minigrep.h"

void Minigrep::set_files() {
  for (const auto &entry : fs::directory_iterator(m_input_path))
    if (entry.is_regular_file() && entry.path().extension() == s_extention)
      m_files.emplace(entry.path());

  if (m_files.empty()) {
    std::cerr << "No " << s_extention << " files found in directory "
              << m_input_path << ".\n"
              << std::flush;
    exit(0);
  }
}

void Minigrep::set_output_file() {
  m_output_file = std::ofstream(m_output_path);
  if (!m_output_file.is_open()) {
    std::cerr << "No " << s_extention << " files found in directory "
              << m_input_path << ".\n"
              << std::flush;
    exit(0);
  }
  m_output_file << "word to find \"" << m_search_word << "\"\n";
}

void Minigrep::scan_file(std::size_t thread_id) {
  while (true) {
    fs::path m_file;
    {
      std::unique_lock lock(m_mutex);
      if (m_files.empty())
        return;
      m_file = m_files.front();
      m_files.pop();
    }

    std::ifstream in_file(m_file);
    if (!in_file.is_open()) {
      std::unique_lock lock(m_mutex);
      std::cerr << "Error: Cannot open file " << m_file << "\n";
      continue;
    }

    std::string line;
    std::size_t line_num = 0;
    while (std::getline(in_file, line)) {
      ++line_num;
      auto column = line.find(m_search_word);
      if (column != std::string::npos) {
        {
          std::unique_lock lock(m_mutex);
          m_output_file << "thread id: \"" << thread_id << "\" " << m_file
                        << " line: " << line_num << " column: " << column
                        << "\n";
        }
      }
    }
  }
}

void Minigrep::run() {
  std::vector<std::jthread> l_threads;
  for (std::size_t i{0}; i < m_thread_count; ++i) {
    l_threads.push_back(std::jthread{&Minigrep::scan_file, this, i + 1});
  }
}
