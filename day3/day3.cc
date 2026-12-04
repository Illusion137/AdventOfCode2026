#include "../utils.hpp"
#include <cstdint>
#include <unordered_set>

#define SAMPLE_1 1
#define SAMPLE_2 5

std::vector<std::string> get_map(const std::string &path){
    return read_file_lines(path);
}

uint64_t sol1(const std::vector<std::string> &map){
    uint64_t sum = 0;
    std::unordered_set<std::pair<uint32_t, uint32_t>, PairHash> trees;
    for(uint32_t i = 0; i < map.size(); i++)
        for(uint32_t j = 0; j < map[i].size(); j++)
            if(map[i][j] == '#') trees.insert({i, j});

    for(const auto &[tree_x, tree_y]: trees) {
        for(int i = 1; i < map.size() - std::min(tree_x, tree_y); i++) {
            const bool down = trees.contains({tree_x, tree_y + i});
            const bool right = trees.contains({tree_x + i, tree_y});
            const bool diagonal = trees.contains({tree_x + i, tree_y + i});
            if(down && right && diagonal) sum++;
        }
    }

    return sum;
}

uint64_t sol2(const std::vector<std::string> &map){
    uint64_t sum = 0;

    std::unordered_set<std::pair<int32_t, int32_t>, PairHash> trees;
    for(uint32_t i = 0; i < map.size(); i++)
        for(uint32_t j = 0; j < map.size(); j++)
            if(map[i][j] == '#') trees.insert({i, j});

    for(const auto &[tree_x, tree_y]: trees) {
        for(int dx = 1; dx < map.size(); dx++) {
            for(int dy = 0; dy < (int32_t)map.size(); dy++) {
                const bool down = trees.contains({tree_x + dx, tree_y + dy});
                const bool right = trees.contains({tree_x - dy, tree_y + dx});
                const bool diagonal = trees.contains({tree_x + dx - dy, tree_y + dy + dx});
                if(down && right && diagonal) sum++;
            }
        }
    }

    return sum;
}

int main(){
    time_start();
    const auto sol1_sample_result = sol1(get_map(SAMPLE_FILE));
    std::println("Solution1-Sample: {}", sol1_sample_result);
    sassert(sol1_sample_result, SAMPLE_1);

    const auto sol1_real_result = sol1(get_map(INPUT_FILE));
    std::println("Solution1-Real  : {}", sol1_real_result);
    std::println("");

    const auto sol2_sample_result = sol2(get_map(SAMPLE_FILE));
    std::println("Solution2-Sample: {}", sol2_sample_result);
    sassert(sol2_sample_result, SAMPLE_2);

    const auto sol2_real_result = sol2(get_map(INPUT_FILE));
    std::println("Solution2-Real  : {}", sol2_real_result);
    time_end();
    return 0;
}