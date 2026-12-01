#include <fstream>
#include <string>
#include <iostream>
#include <map>

int getMaxOut(std::map<int, int>& idMap) {
    std::pair<int, int> max = {0, 0};
    for (auto pair : idMap) {
        if (pair.second > max.second) {
            max.first = pair.first;
            max.second = pair.second;
        }
    }
    idMap.erase(max.first);
    return max.first;
}


int main(int argc, char *argv[]){

    if (argc != 2)return -1;

    std::map<int, int> idMap; //map containing ID and number of instances of said ID
    std::ifstream file(argv[1]);
    std::string str;
    while (std::getline(file, str)){
        int currentId = stoi(str);
        if (!idMap.count(currentId)) {
            idMap.emplace(currentId, 1);
        }else(idMap.at(currentId))++;
    }
    int result = 1;
    for (int i = 0 ; i < 3 ; i++) {
        result *= getMaxOut(idMap);
    }
    std::cout << result;
    return result;
}