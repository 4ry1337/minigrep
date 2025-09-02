# Comparison:

Environment:
- OS: Arch Linux
- CXX: g++
- flags: -O3 -std=c++20

Test samples, I generated two test folders with 100 files, 100 lines per file
and 100 words per line, and same with 1000. [See](#Test-Samples)

Dictionary avialable: `./dict.txt`

# Results:
| Threads | flw (100,100,100) in microseconds | flw (1000,1000,1000) in microseconds |
| --- | --- | --- |
| 1 | 34439 | 3984791 |
| 4 | 26367 | 4299801 |
| 16 | 29930 | 4526583 |
| core = 16 | 29283 (96 threads) | 4740937 (992 threads) |

As you can see multithreading and cuncurrency is not always faster than
single-threaded application. For smaller (100 files) we some benefit in 4 threads.

In my opinion,for I/O-bound tasks like file reading, creating and managing
threads gave too much overhead that it exceeded the benefits of multithreading.
Moreover, adding more threads actually hurts performance.
Initializing 992 threads on 16 cores is heavy memory pressure.
The optimal thread count would be close to the number of CPU cores (16 in my
case). 

## Future work
For this exact task I don't think I wrote most optimal code, and tests where as thorough as possible.

Improvements:
- [ ] Optimize code more
- [ ] Test suite

# Tests
## files = 100
### threads = 1
```
❯ ./build/minigrep -w made -o results_1_100.txt -i ./test_100 -t 1
word to find "made"
        input_dir = "/mnt/windows/Users/thego/Documents/NU/CSCI 525 Parallel Systems and GPU Programming/practice/lab3/test_100"
        output_file = "/mnt/windows/Users/thego/Documents/NU/CSCI 525 Parallel Systems and GPU Programming/practice/lab3/results_1_100.txt"
        files = 100
        threads = 1
Execution time: 34439 microseconds
Finished writing into the file
```
result: 34439 microseconds

### threads = 4
```
❯ ./build/minigrep -w made -o results_4_100.txt -i ./test_100 -t 4
word to find "made"
        input_dir = "/mnt/windows/Users/thego/Documents/NU/CSCI 525 Parallel Systems and GPU Programming/practice/lab3/test_100"
        output_file = "/mnt/windows/Users/thego/Documents/NU/CSCI 525 Parallel Systems and GPU Programming/practice/lab3/results_4_100.txt"
        files = 100
        threads = 4
Execution time: 26367 microseconds
Finished writing into the file
```
result: 26367 microseconds

### threads = 16
```
❯ ./build/minigrep -w made -o results_16_100.txt -i ./test_100 -t 16
word to find "made"
        input_dir = "/mnt/windows/Users/thego/Documents/NU/CSCI 525 Parallel Systems and GPU Programming/practice/lab3/test_100"
        output_file = "/mnt/windows/Users/thego/Documents/NU/CSCI 525 Parallel Systems and GPU Programming/practice/lab3/results_16_100.txt"
        files = 100
        threads = 16
Execution time: 29930 microseconds
Finished writing into the file
```
result: 29930 microseconds

### core = 16
```
❯ ./build/minigrep -w made -o results_100.txt -i ./test_100
word to find "made"
        input_dir = "/mnt/windows/Users/thego/Documents/NU/CSCI 525 Parallel Systems and GPU Programming/practice/lab3/test_100"
        output_file = "/mnt/windows/Users/thego/Documents/NU/CSCI 525 Parallel Systems and GPU Programming/practice/lab3/results_100.txt"
        files = 100
        threads = 96
Execution time: 29283 microseconds
Finished writing into the file
```
result: 29283 microseconds

## files = 1000
### threads = 1
```
❯ ./build/minigrep -w made -o results_1_1000.txt -i ./test_1000 -t 1
word to find "made"
        input_dir = "/mnt/windows/Users/thego/Documents/NU/CSCI 525 Parallel Systems and GPU Programming/practice/lab3/test_1000"
        output_file = "/mnt/windows/Users/thego/Documents/NU/CSCI 525 Parallel Systems and GPU Programming/practice/lab3/results_1_1000.txt"
        files = 1000
        threads = 1
Execution time: 3984791 microseconds
Finished writing into the file
```
result: 3984791 microseconds

### threads = 4
```
❯ ./build/minigrep -w made -o results_4_1000.txt -i ./test_1000 -t 4
word to find "made"
        input_dir = "/mnt/windows/Users/thego/Documents/NU/CSCI 525 Parallel Systems and GPU Programming/practice/lab3/test_1000"
        output_file = "/mnt/windows/Users/thego/Documents/NU/CSCI 525 Parallel Systems and GPU Programming/practice/lab3/results_4_1000.txt"
        files = 1000
        threads = 4
Execution time: 4299801 microseconds
Finished writing into the file
```
result: 4299801 microseconds

### threads = 16
```
❯ ./build/minigrep -w made -o results_16_1000.txt -i ./test_1000 -t 16
word to find "made"
        input_dir = "/mnt/windows/Users/thego/Documents/NU/CSCI 525 Parallel Systems and GPU Programming/practice/lab3/test_1000"
        output_file = "/mnt/windows/Users/thego/Documents/NU/CSCI 525 Parallel Systems and GPU Programming/practice/lab3/results_16_1000.txt"
        files = 1000
        threads = 16
Execution time: 4526583 microseconds
Finished writing into the file
```
result: 4526583 microseconds

### core = 16
```
❯ ./build/minigrep -w made -o results_1000.txt -i ./test_1000
word to find "made"
        input_dir = "/mnt/windows/Users/thego/Documents/NU/CSCI 525 Parallel Systems and GPU Programming/practice/lab3/test_1000"
        output_file = "/mnt/windows/Users/thego/Documents/NU/CSCI 525 Parallel Systems and GPU Programming/practice/lab3/results_1000.txt"
        files = 1000
        threads = 992
Execution time: 4740937 microseconds
Finished writing into the file
```
result: 4740937 microseconds

# Test Samples
100 files, 100 lines and 100 words per line:
```
❯ ./generator -n 100 -l 100 -w 100 -d ./dict.txt -o ./test_100

Generator config:
        files: 100
        lines/file: 100
        words/line: 100
        out_dir: "./test_100"
        dict: ./dict.txt [109 words]
Written 100 / 100 files
Done. Generated files are in: "./test_100"
```

1000 files, 1000 lines and 1000 words per line:
```
❯ ./generator -n 1000 -l 1000 -w 1000 -d ./dict.txt -o ./test_1000
Generator config:
        files: 1000
        lines/file: 1000
        words/line: 1000
        out_dir: "./test_1000"
        dict: ./dict.txt [109 words]
Written 1000 / 1000 files
Done. Generated files are in: "./test_1000"
```
