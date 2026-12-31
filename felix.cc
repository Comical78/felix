#include <felix/types.h>
#include <felix/standard.h>
int main(int argc = 0, char* argv[] = nullptr) {
    if (2 > argc) return 1;
    standard::vector vec = standard::to_vector(argv[1]);
    unsigned int sum = standard::norm_sq(vec);
    return 0;
}