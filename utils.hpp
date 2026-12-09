#include <cmath>
#include <limits>
#include <map>
#include <scn/scan.h>
#include <chrono>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <print>
#include <charconv>
#include <concepts>
#include <optional>
#include <string_view>
#include <system_error>

#define INPUT_FILE "input.txt"
#define SAMPLE_FILE "sample.txt"
#define SAMPLE_FILE2 "sample2.txt"

typedef int8_t i8;
typedef uint8_t u8;
typedef int16_t i16;
typedef uint16_t u16;
typedef int32_t i32;
typedef uint32_t u32;
typedef int64_t i64;
typedef uint64_t u64;

#define sassert(value, expected) {\
if(value != expected) { std::println("\033[31m""Expected {}, but got: {}""\033[0m", expected, value); exit(1); }\
}

static inline std::string read_file(std::string path){
    std::ifstream file{path};
    sassert(file.is_open(), true);

    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str(); 
}

static inline std::vector<std::string> split_string(const std::string& input, const std::string& delimiter) {
    std::vector<std::string> result;
    size_t start = 0;
    size_t end = input.find(delimiter);

    while (end != std::string::npos) {
        result.push_back(input.substr(start, end - start));
        start = end + delimiter.length();
        end = input.find(delimiter, start);
    }
    result.push_back(input.substr(start));
    return result;
}

static inline std::vector<std::string> read_file_lines(std::string path){
    std::ifstream file{path};
    sassert(file.is_open(), true);
    std::string line;
    std::vector<std::string> lines;
    lines.reserve(4);
    while (std::getline(file, line)) {
        lines.emplace_back(std::move(line));
    }
    return lines;
}

template <std::integral T> // In C++17, replace with: typename T
std::optional<T> parse_int(std::string_view str, int base = 10) {
    T value{};
    const char* begin = str.data();
    const char* end = begin + str.size();

    auto [ptr, ec] = std::from_chars(begin, end, value, base);

    // Ensure no error occurred AND the entire string was consumed
    if (ec == std::errc{} && ptr == end) {
        return value;
    }
    return std::nullopt;
}

template <std::integral T>
static inline std::vector<T> read_file_lines_as_num(std::string path){
    std::ifstream file{path};
    sassert(file.is_open(), true);
    std::string line;
    std::vector<T> lines;
    lines.reserve(4);
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        lines.emplace_back(parse_int<T>(line).value());
    }
    return lines;
}

static inline std::vector<std::vector<char>> read_file_line_chars(std::string path){
    const auto lines = read_file_lines(path);
    std::vector<std::vector<char>> lines_chars;
    lines_chars.reserve(lines.size());
    for(const auto &line: lines){
        std::vector<char> chars;
        chars.reserve(line.size());
        for(const char c: line){
            chars.emplace_back(c);
        }
        lines_chars.emplace_back(std::move(chars));
    }
    return lines_chars;
}

static inline std::chrono::time_point<std::chrono::steady_clock, std::chrono::duration<long long, std::ratio<1LL, 1000000000LL>>> TIME_START;
static inline void time_start(){
    TIME_START = std::chrono::high_resolution_clock::now();
}
static inline void time_end(){
    auto TIME_END = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> duration = TIME_END - TIME_START;
    std::println("\033[0;34mProgram Time: {} ms\033[0m", duration.count());
}

struct PairHash {
    template <typename T1, typename T2>
    std::size_t operator()(const std::pair<T1, T2>& p) const {
        auto h1 = std::hash<T1>{}(p.first);
        auto h2 = std::hash<T2>{}(p.second);
        
        return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
    }
};

static inline uint32_t to_num(std::string str) { return std::stoul(str, NULL); }

template<class K, class V>
void multimap_erase(std::multimap<K, V> &multimap, const K &key, const V &value) {
    auto [begin, end] = multimap.equal_range(key);
    for (auto it = begin; it != end; ++it) {
        if (it->second == value) {
            multimap.erase(it);
            break;
        }
    }
}

template<class K, class V>
void multimap_erase_all(std::multimap<K, V> &multimap, const K &key, const V &value) {
    auto [begin, end] = multimap.equal_range(key);
    for (auto it = begin; it != end; ++it) {
        if (it->second == value) {
            multimap.erase(it);
        }
    }
}

static inline std::vector<double> solve_linear_system(std::vector<std::vector<double>> aug) {
    const int rows = (int)aug.size();
    const int cols = (int)aug[0].size() - 1;

    std::vector<int> pivot_col(rows, -1);
    int pivot_row = 0;

    for (int col = 0; col < cols && pivot_row < rows; col++) {
        int best = pivot_row;
        for (int r = pivot_row + 1; r < rows; r++)
            if (std::abs(aug[r][col]) > std::abs(aug[best][col]))
                best = r;

        if (std::abs(aug[best][col]) < 1e-9) continue;

        std::swap(aug[pivot_row], aug[best]);

        const double scale = aug[pivot_row][col];
        for (auto &v : aug[pivot_row]) v /= scale;

        for (int r = 0; r < rows; r++) {
            if (r == pivot_row || std::abs(aug[r][col]) < 1e-9) continue;
            const double factor = aug[r][col];
            for (int c = col; c <= cols; c++)
                aug[r][c] -= factor * aug[pivot_row][c];
        }

        pivot_col[pivot_row] = col;
        pivot_row++;
    }

    std::vector<double> solution(cols, std::numeric_limits<double>::quiet_NaN());
    for (int r = 0; r < rows; r++)
        if (pivot_col[r] != -1)
            solution[pivot_col[r]] = aug[r][cols];

    return solution;
}