#include "../utils.hpp"
#include <unordered_map>
#include <algorithm>

#define SAMPLE_1 16
#define SAMPLE_2 32

std::string get_next_waypoints(const std::string &path) {
    return read_file(path);
}

uint64_t sol1(const std::string &next_waypoints){
    // roygbv
    std::unordered_map<char, uint32_t> wapoint_index_map = {
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5},
    };

    uint32_t previous_index = 0;
    uint64_t total_distance = 0;
    for(const char waypoint : next_waypoints) {
        auto index = wapoint_index_map[waypoint];
        if(previous_index == index) total_distance += 6;
        else if(previous_index < index) total_distance += index - previous_index;
        else total_distance += 6 - previous_index + index;
        previous_index = index;
    }
    return total_distance;
}

std::string repeat(char c, uint32_t count) {
    std::string str(count, c);
    return str;
}

std::string get_best_next_waypoints(const std::string &sorted_used, const std::unordered_map<char, uint32_t> &waypoint_counter, size_t size) {
    std::string best_next_waypoints;
    best_next_waypoints.reserve(size);
    for(const auto c : sorted_used) best_next_waypoints += repeat(c, waypoint_counter.at(c));
    return best_next_waypoints;
}

std::string get_best_permutations(std::string s) {
    std::sort(s.begin(), s.end());
    
    uint64_t best_value = 0;
    std::string best_str = s;

    do {
        auto res = sol1(s);
        if(res > best_value) {
            best_value = res;
            best_str = s;
        }
    } while (std::next_permutation(s.begin(), s.end()));
    
    return best_str;
}

uint64_t sol2(const std::string &next_waypoints){
    std::unordered_map<char, uint32_t> waypoint_counter = {
        {'r', 0},
        {'o', 0},
        {'y', 0},
        {'g', 0},
        {'b', 0},
        {'v', 0},
    };
    for(const auto waypoint : next_waypoints) waypoint_counter[waypoint]++;
    std::string used;
    for(const auto [waypoint, count] : waypoint_counter) used += waypoint;

    std::string best_permutation = get_best_permutations(used);

    return sol1(get_best_next_waypoints(best_permutation, waypoint_counter, next_waypoints.size()));
}

int main(){
    time_start();
    const auto sol1_sample_result = sol1(get_next_waypoints(SAMPLE_FILE));
    std::println("Solution1-Sample: {}", sol1_sample_result);
    sassert(sol1_sample_result, SAMPLE_1);

    const auto sol1_real_result = sol1(get_next_waypoints(INPUT_FILE));
    std::println("Solution1-Real  : {}", sol1_real_result);
    std::println("");

    const auto sol2_sample_result = sol2(get_next_waypoints(SAMPLE_FILE));
    std::println("Solution2-Sample: {}", sol2_sample_result);
    sassert(sol2_sample_result, SAMPLE_2);

    const auto sol2_real_result = sol2(get_next_waypoints(INPUT_FILE));
    std::println("Solution2-Real  : {}", sol2_real_result);
    time_end();
    return 0;
}