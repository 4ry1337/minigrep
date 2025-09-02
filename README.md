# MINIGREP
```Bash
make && ./build/minigrep
```
## Usage
```
Options:
        -w      <search_word>   required
        -i      <input_dir>     optional, default = current path
        -o      <output_file>   optional, default = results.txt
        -t      <threads>       optional
```

# Test generator

```Bash
make generator && ./generator
```
## Usage:

Create `dict.txt`, and populate with words - one per line.

```
Options:
        -n <num_files>         Number of .txt files to generate (default 10)
        -l <lines_per_file>    Number of lines per file (default 1000)
        -w <words_per_line>    Words per line (default 10)
        -o <out_dir>           Output directory (default ./out)
        -d <dict_file>         Path to dictionary file (one word per line)
        -h                     Show this help
```
