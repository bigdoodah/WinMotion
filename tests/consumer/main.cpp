#include <winmotion/winmotion.hpp>
int main() {
    winmotion::Reader motion;
    return motion.snapshot().status == winmotion::Status::stopped ? 0 : 1;
}
