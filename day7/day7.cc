#include "../utils.hpp"
#include <unordered_map>
#include <unordered_set>
#include <vector>

typedef std::pair<i32, i32> Coordinates;

#define SAMPLE_1 Coordinates{10185, 13797}
#define SAMPLE_2 -1

typedef std::vector<std::vector<double>> LocationInstructionEquations;
struct XYLocationInstructionEquations {
    std::unordered_map<std::string, u32> identifier_id_maps;
    LocationInstructionEquations x_equations;
    LocationInstructionEquations y_equations;
};

std::unordered_set<std::string> collect_identifiers(const std::string &line) {
    std::unordered_set<std::string> identifiers;
    if(line.contains(" is at ")) {
        auto scan = scn::scan<std::string, i32, i32>(line, "{} is at {}, {}");
        if(!scan) exit(1);
        auto [identifier, _, __] = scan->values();
        identifiers.insert(identifier);
    }
    else if(line.contains(" from ")) {
        auto scan = scn::scan<std::string, i32, i32, std::string>(line, "{} is {},{} from {}");
        if(!scan) exit(1);
        auto [identifier, _, __, from_identifier] = scan->values();
        identifiers.insert(identifier);
        identifiers.insert(from_identifier);
    }
    else { // between
        auto scan = scn::scan<std::string, std::string, std::string>(line, "{} is between {} and {}");
        if(!scan) exit(1);
        auto [identifier, other_identifier_a, other_identifier_b] = scan->values();
        identifiers.insert(identifier);
        identifiers.insert(other_identifier_a);
        identifiers.insert(other_identifier_b);
    }
    return identifiers;
}

XYLocationInstructionEquations get_xy_location_instruction_equations(const std::string &path) {
    u32 set_id = 0;
    std::unordered_map<std::string, u32> identifier_id_maps;
    const auto lines = read_file_lines(path);
    
    for(const auto &line: lines) {
        auto identifiers = collect_identifiers(line);
        for(const auto &identifier: identifiers)
            if(!identifier_id_maps.contains(identifier)) 
                identifier_id_maps[identifier] = set_id++;
    }

    LocationInstructionEquations x_equations(set_id, std::vector<double>(set_id + 1, 0));
    LocationInstructionEquations y_equations(set_id, std::vector<double>(set_id + 1, 0));

    u32 row = 0;
    for(const auto &line: lines) {
        if(line.contains(" is at ")) {
            auto scan = scn::scan<std::string, i32, i32>(line, "{} is at {}, {}");
            if(!scan) exit(1);
            auto [identifier, x_coord, y_coord] = scan->values();

            auto id = identifier_id_maps[identifier];
            
            x_equations[row][id] = 1;
            x_equations[row][x_equations[row].size() - 1] = x_coord;
            
            y_equations[row][id] = 1;
            y_equations[row][y_equations[row].size() - 1] = y_coord;
        }
        else if(line.contains(" from ")) {
            auto scan = scn::scan<std::string, i32, i32, std::string>(line, "{} is {},{} from {}");
            if(!scan) exit(1);
            auto [identifier, x_offest, y_offset, from_identifier] = scan->values();

            auto id = identifier_id_maps[identifier];
            auto from_id = identifier_id_maps[from_identifier];
            
            x_equations[row][id] = 1;
            x_equations[row][from_id] = -1;
            x_equations[row][x_equations[row].size() - 1] = x_offest;
            
            y_equations[row][id] = 1;
            y_equations[row][from_id] = -1;
            y_equations[row][y_equations[row].size() - 1] = y_offset;
        }
        else { // between
            auto scan = scn::scan<std::string, std::string, std::string>(line, "{} is between {} and {}");
            if(!scan) exit(1);
            auto [identifier, other_identifier_a, other_identifier_b] = scan->values();
            
            auto id = identifier_id_maps[identifier];
            auto other_id_a = identifier_id_maps[other_identifier_a];
            auto other_id_b = identifier_id_maps[other_identifier_b];
            
            x_equations[row][id] = 2;
            x_equations[row][other_id_a] = -1;
            x_equations[row][other_id_b] = -1;
            x_equations[row][x_equations[row].size() - 1] = 0;
            
            y_equations[row][id] = 2;
            y_equations[row][other_id_a] = -1;
            y_equations[row][other_id_b] = -1;
            y_equations[row][y_equations[row].size() - 1] = 0;
        }
        row++;
    }

    return {std::move(identifier_id_maps), std::move(x_equations), std::move(y_equations)};
}

Coordinates solve(const XYLocationInstructionEquations &xy_location_instruction_equations, const std::string &identifier) {
    const u32 identifier_id = xy_location_instruction_equations.identifier_id_maps.at(identifier);
    const auto solution_x = solve_linear_system(xy_location_instruction_equations.x_equations);
    const auto solution_y = solve_linear_system(xy_location_instruction_equations.y_equations);
    return {solution_x[identifier_id], solution_y[identifier_id]};
}

Coordinates sol1(const std::string &path){
    const XYLocationInstructionEquations xy_location_instruction_equations = get_xy_location_instruction_equations(path);
    return solve(xy_location_instruction_equations, "SHOVEL");
}

Coordinates sol2(const std::string &path){
    const XYLocationInstructionEquations xy_location_instruction_equations = get_xy_location_instruction_equations(path);
    return solve(xy_location_instruction_equations, "X");
}

int main(){
    time_start();
    const auto sol1_sample_result = sol1(SAMPLE_FILE);
    std::println("Solution1-Sample: {}", sol1_sample_result);
    sassert(sol1_sample_result, SAMPLE_1);

    const auto sol1_real_result = sol1(INPUT_FILE);
    std::println("Solution1-Real  : {}", sol1_real_result);
    std::println("");

    // const auto sol2_sample_result = sol2(SAMPLE_FILE);
    // std::println("Solution2-Sample: {}", sol2_sample_result);
    // sassert(sol2_sample_result, SAMPLE_2);

    const auto sol2_real_result = sol2(INPUT_FILE);
    std::println("Solution2-Real  : {}", sol2_real_result);
    time_end();
    return 0;
}