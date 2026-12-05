#include "../utils.hpp"
#include <cstdint>
#include <memory>
#include <numeric>
#include <unordered_set>

#define SAMPLE_1 4268
#define SAMPLE_2 35332647

uint32_t to_num(std::string str) { return std::stoul(str, NULL); }

struct Button { virtual uint32_t process(uint32_t value) const = 0; virtual ~Button() = default; };
struct NumberButton: public Button {
    NumberButton(uint32_t n): number(n) {};
    uint32_t process(uint32_t value) const override { return value == 0 ? number : (value * 10) + number; }
    uint32_t number;
};
struct MultiplyButton: public Button {
    MultiplyButton(uint32_t n): number(n) {};
    uint32_t process(uint32_t value) const override { return value * number; }
    uint32_t number;
};
struct DivideButton: public Button {
    DivideButton(uint32_t n): number(n) {};
    uint32_t process(uint32_t value) const override { return value / number; }
    uint32_t number;
};
struct ReplaceButton: public Button {
    ReplaceButton(char f, char w): from(f), with(w) {};
    uint32_t process(uint32_t value) const override {
        std::string str = std::to_string(value);
        std::replace(str.begin(), str.end(), from, with);
        return to_num(str);
    }
    char from;
    char with;
};
struct OctButton: public Button {
    uint32_t process(uint32_t value) const override {
        std::string oct_str = std::format("{:o}", value);
        return to_num(oct_str);
    }
};
struct BackspaceButton: public Button  {
    uint32_t process(uint32_t value) const override { return value / 10; }
};

typedef std::vector<std::unique_ptr<Button>> Buttons;

Buttons get_buttons(const std::string &path) {
    Buttons buttons;
    std::string line = read_file(path);
    std::vector<std::string> button_strings = split_string(line.substr(1, line.size() - 2), "] [");
    for(const auto &button_string: button_strings) {
        if(button_string[0] == '*') buttons.push_back(std::make_unique<MultiplyButton>(to_num(button_string.substr(1)))); 
        else if(button_string[0] == '/') buttons.push_back(std::make_unique<DivideButton>(to_num(button_string.substr(1)))); 
        else if(button_string[0] == 'o') buttons.push_back(std::make_unique<OctButton>()); 
        else if(button_string[0] == 'b') buttons.push_back(std::make_unique<BackspaceButton>());
        else if(button_string.contains("->")) {
            auto split = split_string(button_string, "->");
            buttons.push_back(std::make_unique<ReplaceButton>(split[0][0], split[1][0]));
        }
        else buttons.push_back(std::make_unique<NumberButton>(to_num(button_string)));
    }
    return buttons;
}

void sol1_rec(const Buttons &buttons, std::unordered_set<uint32_t> &possible_numbers, uint32_t value = 0, uint32_t used = 0){
    if(used) possible_numbers.insert(value);
    if(used == 3) return;
    for(int i = 0; i < buttons.size(); i++) {
        uint32_t new_value = buttons[i]->process(value);
        sol1_rec(buttons, possible_numbers, new_value, used + 1);
    }
}
uint64_t sol1(const Buttons &buttons){
    std::unordered_set<uint32_t> possible_numbers{};
    sol1_rec(buttons, possible_numbers);
    return std::accumulate(possible_numbers.begin(), possible_numbers.end(), 0);
}

bool safe_process(const std::unique_ptr<Button> &button, uint32_t value, uint32_t &out_value) {
    out_value = button->process(value);
    if(out_value > 9999) return false;
    return true;
}
void sol2_rec(const Buttons &buttons, std::unordered_set<uint32_t> &possible_numbers, uint32_t value = 0){
    if(possible_numbers.contains(value)) return;
    possible_numbers.insert(value);
    for(int i = 0; i < buttons.size(); i++) {
        uint32_t new_value;
        if(!safe_process(buttons[i], value, new_value)) continue;
        sol2_rec(buttons, possible_numbers, new_value);
    }
}
uint64_t sol2(const Buttons &buttons){
    std::unordered_set<uint32_t> possible_numbers{};
    sol2_rec(buttons, possible_numbers);
    return std::accumulate(possible_numbers.begin(), possible_numbers.end(), 0);
}

int main(){
    time_start();
    const auto sol1_sample_result = sol1(get_buttons(SAMPLE_FILE));
    std::println("Solution1-Sample: {}", sol1_sample_result);
    sassert(sol1_sample_result, SAMPLE_1);

    const auto sol1_real_result = sol1(get_buttons(INPUT_FILE));
    std::println("Solution1-Real  : {}", sol1_real_result);
    std::println("");

    const auto sol2_sample_result = sol2(get_buttons(SAMPLE_FILE));
    std::println("Solution2-Sample: {}", sol2_sample_result);
    sassert(sol2_sample_result, SAMPLE_2);

    const auto sol2_real_result = sol2(get_buttons(INPUT_FILE));
    std::println("Solution2-Real  : {}", sol2_real_result);
    time_end();
    return 0;
}