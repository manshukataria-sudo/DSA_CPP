# DSA CPP

A collection of C++ implementations and practice programs for data structures, algorithms, object-oriented programming, and competitive programming topics.

## Repository Structure

The repository is organized by topic:

| Directory | Topics covered |
|---|---|
| `Array`, `strings`, `prefix Sum`, `slidingWindow` | Array and string problems |
| `linked List`, `stack`, `Queue`, `Tree`, `Trie`, `Heap` | Core data structures |
| `Graphs` | Graph representations and algorithms |
| `Recursion`, `DP` | Recursion and dynamic programming |
| `Greedy`, `basic sorting algorithm`, `advance sorting` | Greedy methods and sorting algorithms |
| `Binary search`, `Hash Sets`, `bit_manipulation`, `Math` | Searching and problem-solving techniques |
| `Time & Space complexity` | Complexity analysis examples |
| `OOPS`, `DAA`, `PRACTICE`, `lab04`, `ds_lab_exam` | OOP, DAA, and lab/practice exercises |

Standalone files such as `test.cpp`, `exceptionHandling.cpp`, and `fileHandling.cpp` contain additional C++ examples.

## Requirements

- A C++ compiler (GCC or Clang)
- Any terminal or IDE that supports C++

A compiler can be checked with:

```bash
g++ --version
```

## Running a Program

Navigate to the repository and compile a source file:

```bash
git clone https://github.com/manshukataria-sudo/DSA_CPP.git
cd DSA_CPP
g++ -std=c++17 -Wall -Wextra -pedantic path/to/program.cpp -o program
./program
```

For example:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic test.cpp -o test
./test
```

## Contributing

Contributions are welcome.

1. Fork the repository.
2. Create a branch for your change:

   ```bash
   git checkout -b add-topic
   ```

3. Add or update C++ files in the appropriate topic directory.
4. Compile and test the program before submitting it.
5. Open a pull request describing the change.

Please keep code clear and well formatted. The repository includes a `.clang-format` configuration for consistent formatting.

## License

No license has been specified for this repository.
