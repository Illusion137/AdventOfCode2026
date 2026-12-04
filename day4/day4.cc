#include "../utils.hpp"
#include <cstdint>

#define SAMPLE_1 16
#define SAMPLE_2 16

std::vector<std::string> get_barcodes(const std::string &path) {
    return read_file_lines(path);
}

uint64_t barcode_cost(const std::string &barcode) {
    for(int i = 1; i < barcode.size(); i++) {
        bool passed_total = true;
        for(int j = 0; j < i; j++) {
            bool passed_inner = true;
            char letter = '?';
            for(int k = j; k < barcode.size(); k += i) {
                if(barcode[k] == '?') continue;
                if(letter == '?') letter = barcode[k];
                else if(barcode[k] != letter) {
                    passed_inner = false;
                    break;
                }
            }
            if(!passed_inner) {
                passed_total = false;
                break;
            }
        }
        if(passed_total) return i;
    }
    return barcode.size();
}

uint64_t sol1(std::vector<std::string> barcodes){
    uint64_t sum = 0;
    for(auto &barcode: barcodes) {
        sum += barcode_cost(barcode);
    }
    return sum;
}

uint64_t sol2(std::vector<std::string> barcodes){
    std::string full_barcode;
    for(auto &barcode: barcodes) full_barcode += barcode;
    return barcode_cost(full_barcode);
}

int main(){
    time_start();
    const auto sol1_sample_result = sol1(get_barcodes(SAMPLE_FILE));
    std::println("Solution1-Sample: {}", sol1_sample_result);
    sassert(sol1_sample_result, SAMPLE_1);

    const auto sol1_real_result = sol1(get_barcodes(INPUT_FILE));
    std::println("Solution1-Real  : {}", sol1_real_result);
    std::println("");

    const auto sol2_sample_result = sol2(get_barcodes("sample2.txt"));
    std::println("Solution2-Sample: {}", sol2_sample_result);
    sassert(sol2_sample_result, SAMPLE_2);

    const auto sol2_real_result = sol2(get_barcodes(INPUT_FILE));
    std::println("Solution2-Real  : {}", sol2_real_result);
    time_end();
    return 0;
}