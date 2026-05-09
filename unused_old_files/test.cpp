#include <iostream>
#include <vector>
#include <algorithm> // Required for std::begin, std::end (C++11+)

int main() {
    std::vector<int> vec1 = {10, 20, 30};
    std::vector<int> vec2 = {40, 50, 60};

    vec1.insert(vec1.end(), vec2.begin(), vec2.end());

    for (int e : vec1) {
        std::cout << e << " "; 
    }
    std::cout << std::endl;

    return 0;
}
