#include <fstream>
#include <string>
#include <iostream>
#include <map>
#include <algorithm>

int main(int argc, char *argv[]){

    if (argc != 2)return -1;

    int resultP1 = 0;
    char current = 'r';
    std::map<char, int> charPairing;
    charPairing.emplace('r', 0);
    charPairing.emplace('o', 1);
    charPairing.emplace('y', 2);
    charPairing.emplace('g', 3);
    charPairing.emplace('b', 4);
    charPairing.emplace('v', 5);
    std::ifstream file(argv[1]);
    std::string str;
    std::getline(file, str);
    std::string order = "rvbgyo";
    std::sort(str.begin(), str.end(), [&](char a, char b) {
        return order.find(a) < order.find(b);
    });
    for (char next : str) {
        if (next == current)resultP1 += 6;
        else {
            int nextValue = charPairing.at(next);
            int currentValue = charPairing.at(current);
            if (nextValue < currentValue) resultP1 += 6 - currentValue + nextValue;
            else resultP1 += nextValue - currentValue;
            current = next;
        }
    }
    std::cout << resultP1 << "\n";
    return 0;
}
