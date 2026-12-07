#include "../utils.hpp"
#include <map>
#include <queue>
#include <unordered_map>
#include <variant>

typedef std::pair<i32, i32> Coordinates;

#define SAMPLE_1 Coordinates{10185, 13797}
#define SAMPLE_2 -1

struct LocationAt {
    Coordinates coords;
};
struct LocationReference {
    Coordinates offset;
    std::string from_identifier;
};
struct LocationBetween {
    std::string other_identifier_a;
    std::string other_identifier_b;
};
typedef std::variant<LocationAt, LocationReference, LocationBetween> LocationInstruction;

struct LocationInstructionWithDependencies {
    std::unordered_map<std::string, LocationInstruction> location_instructions;
    std::multimap<std::string, std::string> location_instruction_dependencies;
    std::multimap<std::string, std::string> location_instruction_dependents;
};

LocationInstructionWithDependencies get_location_instructions_with_dependencies(const std::string &path) {
    std::unordered_map<std::string, LocationInstruction> location_instructions;
    std::multimap<std::string, std::string> location_instruction_dependencies;
    std::multimap<std::string, std::string> location_instruction_dependents;
    
    const auto lines = read_file_lines(path);
    for(const auto &line: lines) {
        std::string identifier = line.substr(0, line.find_first_of(' '));
        if(line.contains(" is at ")) {
            auto scan = scn::scan<std::string, i32, i32>(line, "{} is at {}, {}");
            if(!scan) exit(1);
            auto [_, coords_x, coords_y] = scan->values();
            LocationAt at = {{coords_x, coords_y}};
            location_instructions[identifier] = at;
        }
        else if(line.contains(" from ")) {
            auto scan = scn::scan<std::string, i32, i32, std::string>(line, "{} is {},{} from {}");
            if(!scan) exit(1);
            auto [_, coords_x, coords_y, from_identifier] = scan->values();
            LocationReference reference = {{coords_x, coords_y}, from_identifier};
            location_instructions[identifier] = reference;
            location_instruction_dependencies.emplace(identifier, from_identifier);
            location_instruction_dependents.emplace(from_identifier, identifier);
        }
        else { // between
            auto scan = scn::scan<std::string, std::string, std::string>(line, "{} is between {} and {}");
            if(!scan) exit(1);
            auto [_, other_identifier_a, other_identifier_b] = scan->values();
            LocationBetween between = {other_identifier_a, other_identifier_b};
            location_instructions[identifier] = between;
            location_instruction_dependencies.emplace(identifier, other_identifier_a);
            location_instruction_dependencies.emplace(identifier, other_identifier_b);
            location_instruction_dependents.emplace(other_identifier_a, identifier);
            location_instruction_dependents.emplace(other_identifier_b, identifier);

        }
    }
    return { location_instructions, location_instruction_dependencies, location_instruction_dependents };
}

void insert_into_location_map(LocationInstructionWithDependencies &location_instructions_with_dependencies, std::unordered_map<std::string, Coordinates> &location_map, const std::string &identifier, LocationInstruction &instruction) {
    if(instruction.index() == 0) location_map[identifier] = std::get<0>(instruction).coords;
    if(instruction.index() == 1) {
        const auto reference = std::get<1>(instruction);
        const auto from_location = location_map.at(reference.from_identifier);
        location_map[identifier] = {
            from_location.first + reference.offset.first,
            from_location.second + reference.offset.second
        };
    }
    if(instruction.index() == 2) {
        const auto between = std::get<2>(instruction);
        const auto other_location_a = location_map.at(between.other_identifier_a);
        const auto other_location_b = location_map.at(between.other_identifier_b);
        location_map[identifier] = {
            (other_location_a.first + other_location_b.first) / 2,
            (other_location_a.second + other_location_b.second) / 2,
        };
    }
}

std::unordered_map<std::string, Coordinates> get_location_map(LocationInstructionWithDependencies &location_instructions_with_dependencies) {
    std::unordered_map<std::string, Coordinates> location_map;
    std::queue<std::string> queue;
    for(const auto &[identifier, instruction]: location_instructions_with_dependencies.location_instructions)
        if(instruction.index() == 0) queue.push(identifier);

    while(!queue.empty()) {
        const std::string identifier = queue.front();
        queue.pop();
        LocationInstruction instruction = location_instructions_with_dependencies.location_instructions.at(identifier);

        auto range = location_instructions_with_dependencies.location_instruction_dependents.equal_range(identifier);
        for (auto it = range.first; it != range.second; it++) {
            const std::string &dependent_identifier = it->second;
            multimap_erase(location_instructions_with_dependencies.location_instruction_dependencies, dependent_identifier, identifier);
            if(location_instructions_with_dependencies.location_instruction_dependencies.count(dependent_identifier) == 0) {
                queue.push(dependent_identifier);
            }
        }
        
        insert_into_location_map(location_instructions_with_dependencies, location_map, identifier, instruction);
    }
    return location_map;
}

Coordinates sol1(const std::string &path){
    LocationInstructionWithDependencies location_instructions_with_dependencies = get_location_instructions_with_dependencies(path);
    std::unordered_map<std::string, Coordinates> location_map = get_location_map(location_instructions_with_dependencies);
    return location_map.at("SHOVEL");
}

Coordinates sol2(const std::string &path){
    LocationInstructionWithDependencies location_instructions_with_dependencies = get_location_instructions_with_dependencies(path);
    std::unordered_map<std::string, Coordinates> location_map = get_location_map(location_instructions_with_dependencies);

    // auto range = location_instructions_with_dependencies.location_instruction_dependencies.equal_range("X");
    // for (auto it = range.first; it != range.second; it++) {
    //     std::println("{}", it->second);
    // }
    return location_map.at("X");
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