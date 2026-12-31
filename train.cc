#include <felix/types.h>
#include <felix/standard.h>
#include <felix/parse.h>
#include <iostream>
#include <fstream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::freopen("train/train.jsonl", "r", stdin);
    std::string line, user, assistant;
    std::ofstream user_vector("train/user_vector.txt"), user_norm("train/user_norm.txt"), assistant_vector("train/assistant_vector.txt");
    while (std::getline(std::cin, line)) {
        if (line.empty()) continue;
        if (0 == extract_field(line, "user", user)) continue;
        if (0 == extract_field(line, "assistant", assistant)) continue;
        standard::vector _user_vector = standard::to_vector(user.c_str());
        standard::vector _assistant_vector = standard::to_vector(assistant.c_str());
        user_norm << standard::norm_sq(_user_vector) << "\n";
        for (size_t a = 0; a < _user_vector.size(); ++a) {
            user_vector << unsigned(_user_vector[a]) << " ";
            assistant_vector << unsigned(_assistant_vector[a]) << " ";
        }
        user_vector << "\n";
        assistant_vector << "\n";
    }
    return 0;
}