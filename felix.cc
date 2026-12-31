#include <felix/types.h>
#include <felix/standard.h>
#include <felix/parse.h>
#include <iostream>
int main(int argc = 0, char* argv[] = nullptr) {
    if (2 > argc) return 1;
    rng random(0xC0FFEEull);
    char out[256];
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::freopen("train/train.jsonl", "r", stdin);
    standard::vector vec = standard::to_vector(argv[1]);
    unsigned int sum = standard::norm_sq(vec);
    std::string line, user, assistant, base;
    while (std::getline(std::cin, line)) {
        if (line.empty()) continue;
        if (0 == extract_field(line, "user", user)) continue;
        if (0 == extract_field(line, "assistant", assistant)) continue;
        assistant += base;
        standard::vector _user_vector = standard::to_vector(user.c_str());
        standard::vector _assistant_vector = standard::to_vector(assistant.c_str());
        if (standard::is_close(standard::dot(vec, _user_vector), sum, standard::norm_sq(_user_vector))) {
            standard::generate(_assistant_vector, 80, random, out);
            standard::print(out);
            return 0;
        }
    }
    return 1;
}