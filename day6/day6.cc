#include "../utils.hpp"
#include <algorithm>
#include <cstdint>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#define SAMPLE_1 6
#define SAMPLE_2 std::pair<u32, u32>{12, 22}

typedef std::unordered_map<u32, std::unordered_set<u32>> InstructionManual;

InstructionManual get_manual(const std::string &path){
    InstructionManual manual;
    const auto &lines = read_file_lines(path);
    manual.reserve(lines.size());
    for(const auto &line: lines) {
        const auto &line_split = split_string(line, "-");
        const auto &csv_split = split_string(line_split[1], ",");
        const u32 node = to_num(line_split[0]);
        std::for_each(csv_split.begin(), csv_split.end(), [node, &manual](std::string csv_item) { 
            const u32 to_node = to_num(csv_item);
            manual[node].insert(to_node);
            manual[to_node].insert(node);
        });
    }
    return manual;
}

std::array<u32, 4> get_corner_nodes(const InstructionManual &manual) {
    std::array<u32, 4> corner_nodes;
    u32 i = 0;
    for(const auto &[node, connections]: manual) {
        if(connections.size() == 2) corner_nodes[i++] = node;
    }
    return corner_nodes;
}

std::unordered_map<u32, u32> get_node_distance_map(const InstructionManual &manual, const u32 from_node) {
    std::unordered_map<u32, u32> node_distance_map;
    std::queue<std::pair<u32, u32>> node_distance_queue;
    node_distance_queue.push({from_node, 0});
    std::unordered_set<u32> seen{from_node};
    while(!node_distance_queue.empty()){
        const auto [node, node_distance] = node_distance_queue.front();
        node_distance_map[node] = node_distance;
        node_distance_queue.pop();
        for(const auto connceted_node: manual.at(node)) {
            if(!seen.contains(connceted_node)) {
                seen.insert(connceted_node);
                node_distance_queue.push({connceted_node, node_distance + 1});
            }
        }
    }
    return node_distance_map;
}

u64 sol1(const InstructionManual &manual){
    std::array<u32, 4> corner_nodes = get_corner_nodes(manual);
    std::array<std::unordered_map<u32, u32>, 4> corner_nodes_node_distance_maps = {
        get_node_distance_map(manual, corner_nodes[0]),
        get_node_distance_map(manual, corner_nodes[1]),
        get_node_distance_map(manual, corner_nodes[2]),
        get_node_distance_map(manual, corner_nodes[3])
    };

    u32 center_node = 0;
    u32 minimum_maximum_distance = UINT32_MAX;
    for(const auto &[node, _]: manual) {
        const u32 max_distance = std::max({corner_nodes_node_distance_maps[0][node], corner_nodes_node_distance_maps[1][node], corner_nodes_node_distance_maps[2][node], corner_nodes_node_distance_maps[3][node]});
        if(max_distance < minimum_maximum_distance) { center_node = node; minimum_maximum_distance = max_distance; }
    }
    return center_node;
}

typedef std::vector<std::vector<u32>> Grid;

std::pair<u32, u32> find_coordinate(const Grid &grid, u32 target) {
    for(u32 i = 0; i < grid.size(); i++)
        for(u32 j = 0; j < grid[i].size(); j++)
            if(grid[i][j] == target) return {i, j};
    return {0, 0};
}

Grid create_grid(const InstructionManual &manual) {
    std::array<u32, 4> corner_nodes = get_corner_nodes(manual);
    std::array<std::unordered_map<u32, u32>, 4> corner_nodes_node_distance_maps = {
        get_node_distance_map(manual, corner_nodes[0]),
        get_node_distance_map(manual, corner_nodes[1]),
        get_node_distance_map(manual, corner_nodes[2]),
        get_node_distance_map(manual, corner_nodes[3])
    };

    const u32 top_left_corner_index = 0;
    u32 bottom_right_corner_index = 1;
    for(u32 i = 2; i < 4; i++)
        if(corner_nodes_node_distance_maps[top_left_corner_index][corner_nodes[i]] > 
            corner_nodes_node_distance_maps[top_left_corner_index][corner_nodes[bottom_right_corner_index]]) 
                bottom_right_corner_index = i;

    u32 top_right_corner_index = UINT32_MAX, bottom_left_corner_index = UINT32_MAX;
    for(u32 i = 1; i < 4; i++) {
        if(i == bottom_right_corner_index) continue;
        if(top_right_corner_index == UINT32_MAX) top_right_corner_index = i; else bottom_left_corner_index = i;
    }

    const u32 size = corner_nodes_node_distance_maps[top_left_corner_index][corner_nodes[top_right_corner_index]];
    Grid grid(size + 1, std::vector<u32>(size + 1, UINT32_MAX));

    for(const auto &[node, _]: manual) {
        const u32 row_index = (corner_nodes_node_distance_maps[top_left_corner_index][node] + corner_nodes_node_distance_maps[top_right_corner_index][node] - size) / 2;
        const u32 column_index = (corner_nodes_node_distance_maps[top_left_corner_index][node] + corner_nodes_node_distance_maps[bottom_left_corner_index][node] - size) / 2;
        grid[row_index][column_index] = node;
    }
    return grid;
}

void mirror_grid(Grid &grid) {
    for(auto &row: grid) std::reverse(row.begin(), row.end());
}

void rotate_grid_90_clockwise(Grid &grid) {
    const u32 N = grid.size();
    for(int i = 0; i < N; i++) {
        for(int j = i + 1; j < N; j++) {
            std::swap(grid[i][j], grid[j][i]);
        }
    }
    mirror_grid(grid);
}

bool is_grid_aligned(Grid &grid, const std::unordered_map<u32, std::pair<u32, u32>> &known_positions) {
    constexpr u32 GRID_SIZE = 2048; // very arbitrary :3

    bool offset_initialized = false;
    i32 row_offset = 0, column_offset = 0;
    for(const auto &[node, real_position]: known_positions) {
        const auto [compact_row_position, compact_column_position] = find_coordinate(grid, node);
        const i32 node_row_offset = (i32)real_position.first  - (i32)compact_row_position;
        const i32 node_column_offset = (i32)real_position.second - (i32)compact_column_position;
        if(!offset_initialized) { row_offset = node_row_offset; column_offset = node_column_offset; offset_initialized = true; }
        else if(node_row_offset != row_offset || node_column_offset != column_offset) return false;
    }
    const u32 compact_grid_size = grid.size();
    Grid shifted_grid(GRID_SIZE, std::vector<u32>(GRID_SIZE, UINT32_MAX));
    for(u32 row = 0; row < compact_grid_size; row++)
        for(u32 column = 0; column < compact_grid_size; column++)
            if(grid[row][column] != UINT32_MAX)
                shifted_grid[(u32)((i64)row + row_offset)][(u32)((i64)column + column_offset)] = grid[row][column];
    grid = std::move(shifted_grid);
    return true;
}


std::pair<u32, u32> sol2(const InstructionManual &manual, u32 target, const std::unordered_map<u32, std::pair<u32, u32>> &known_positions){
    Grid grid = create_grid(manual);
    for(u32 i = 0; i < 4; i++) {
        if(is_grid_aligned(grid, known_positions)) return find_coordinate(grid, target);
        rotate_grid_90_clockwise(grid);
    }
    mirror_grid(grid);
    for(u32 i = 0; i < 4; i++) {
        if(is_grid_aligned(grid, known_positions)) return find_coordinate(grid, target);
        rotate_grid_90_clockwise(grid);
    }
    return { 0, 0 };
}

int main(){
    time_start();
    const auto sol1_sample_result = sol1(get_manual(SAMPLE_FILE));
    std::println("Solution1-Sample: {}", sol1_sample_result);
    sassert(sol1_sample_result, SAMPLE_1);

    const auto sol1_real_result = sol1(get_manual(INPUT_FILE));
    std::println("Solution1-Real  : {}", sol1_real_result);
    std::println("");

    const auto sol2_sample_result = sol2(get_manual(SAMPLE_FILE), 7, {{1, {11, 20}}, {2, {10, 22}}, {3, {12, 20}}});
    std::println("Solution2-Sample: {}", sol2_sample_result);
    sassert(sol2_sample_result, SAMPLE_2);

    const auto sol2_real_result = sol2(get_manual(INPUT_FILE), 2026, {{1, {47, 30}}, {2, {29, 59}}, {3, {56, 35}}});
    std::println("Solution2-Real  : {}", sol2_real_result);
    time_end();
    return 0;
}