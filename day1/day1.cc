#include "../utils.hpp"
#include <cstdint>
#include <queue>
#include <unordered_map>

#define SAMPLE_1 186276
#define SAMPLE_2 193050

std::vector<uint32_t> bucket_ids(const std::string &path) {
    return read_file_lines_as_num<uint32_t>(path);
}

uint64_t sol1(const std::vector<uint32_t> &ids){
    std::unordered_map<uint32_t, uint32_t> map{};
    for(const auto id : ids) map[id]++;

    std::priority_queue<std::pair<uint32_t, uint32_t>> k_most_common;
    for(const auto [id, count] : map) k_most_common.push({count, id});

    uint64_t res = 1;
    for(uint32_t i = 0; i < 3; i++, k_most_common.pop()) res *= k_most_common.top().second;

    return res;
}

uint64_t sol2(const std::vector<uint32_t> &ids){
    std::unordered_map<uint32_t, uint32_t> map{};
    for(const auto id : ids) map[id]++;

    std::priority_queue<std::pair<uint32_t, uint32_t>> k_least_common;
    for(const auto [id, count] : map) k_least_common.push({-count, id});

    uint64_t res = 1;
    for(uint32_t i = 0; i < 3; i++, k_least_common.pop()) res *= k_least_common.top().second;

    return res;
}

int main(){
    time_start();
    const auto sol1_sample_result = sol1(bucket_ids(SAMPLE_FILE));
    std::println("Solution1-Sample: {}", sol1_sample_result);
    sassert(sol1_sample_result, SAMPLE_1);

    const auto sol1_real_result = sol1(bucket_ids(INPUT_FILE));
    std::println("Solution1-Real  : {}", sol1_real_result);
    std::println("");

    const auto sol2_sample_result = sol2(bucket_ids(SAMPLE_FILE));
    std::println("Solution2-Sample: {}", sol2_sample_result);
    sassert(sol2_sample_result, SAMPLE_2);

    const auto sol2_real_result = sol2(bucket_ids(INPUT_FILE));
    std::println("Solution2-Real  : {}", sol2_real_result);
    time_end();
    return 0;
}