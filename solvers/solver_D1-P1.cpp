#include <fstream>
#include <string>
#include <iostream>
#include <map>
#include <climits>

int getMinOut(std::map<int, int>& idMap) {
	std::pair<int, int> min = {0, INT_MAX};
	for (auto pair : idMap) {
		if (pair.second < min.second) {
			min.first = pair.first;
			min.second = pair.second;
		}
	}
	idMap.erase(min.first);
	return min.first;
}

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
    int resultP1 = 1;
    int resultP2 = 1;
    for (int i = 0 ; i < 3 ; i++) {
        resultP1 *= getMaxOut(idMap);
        resultP2 *= getMinOut(idMap);
    }
    std::cout << resultP1 << "\n";
    std::cout << resultP2 << "\n";
    return 0;
}