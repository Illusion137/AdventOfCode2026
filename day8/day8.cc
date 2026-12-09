#include "../utils.hpp"

#define SAMPLE_1 "dceacbed"
#define SAMPLE_2 "edebcaac"

struct PasswordGen {
    std::string seed;
    u64 start;
    u64 length;
};

PasswordGen get_password_gen(const std::string &path) {
    std::string file = read_file(path);
    auto scan = scn::scan<std::string, u64, u64>(file, "Seed: {}\nPassword start: {}\nPassword length: {}");
    if(!scan) exit(1);
    const auto [seed, start, length] = scan->values();
    return { seed, start, length };
}

std::string sol1(const PasswordGen &password_gen){
    std::string password = password_gen.seed;
    password.reserve(password_gen.start + password_gen.length);
    u32 i = 1;
    while(password.length() < password_gen.start + password_gen.length) {
        std::string appendage = password.substr(i - 1, i);
        std::reverse(appendage.begin(), appendage.end());
        password += appendage;
        i++;
    }
    return password.substr(password_gen.start - 1, password_gen.length);
}

char solve_letter(const PasswordGen &password_gen, u64 target_index) {
    const u64 base_len = password_gen.seed.length();
    if(target_index < base_len) return password_gen.seed[target_index];
    u64 block_index_ends = base_len - 1;
    u64 block = 1;
    while(block_index_ends < target_index) {
        block_index_ends += block;
        block++;
    }
    const u64 distance_from_end_of_block = block_index_ends - target_index;
    const u64 previous_target_index = block - 2 + distance_from_end_of_block;
    return solve_letter(password_gen, previous_target_index);
}

std::string sol2(PasswordGen password_gen){
    password_gen.start += 100000000000000;
    std::string password;
    password.reserve(password_gen.length);
    for(u32 i = 0; i < password_gen.length; i++) {
        u64 index = password_gen.start - 1 + i;
        password += solve_letter(password_gen, index);
    }
    return password;
}

int main(){
    time_start();
    const auto sol1_sample_result = sol1(get_password_gen(SAMPLE_FILE));
    std::println("Solution1-Sample: {}", sol1_sample_result);
    sassert(sol1_sample_result, SAMPLE_1);

    const auto sol1_real_result = sol1(get_password_gen(INPUT_FILE));
    std::println("Solution1-Real  : {}", sol1_real_result);
    std::println("");

    const auto sol2_sample_result = sol2(get_password_gen(SAMPLE_FILE));
    std::println("Solution2-Sample: {}", sol2_sample_result);
    sassert(sol2_sample_result, SAMPLE_2);

    const auto sol2_real_result = sol2(get_password_gen(INPUT_FILE));
    std::println("Solution2-Real  : {}", sol2_real_result);
    time_end();
    return 0;
}