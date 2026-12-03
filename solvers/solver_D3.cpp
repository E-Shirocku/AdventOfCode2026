#include <fstream>
#include <string>
#include <iostream>
#include <vector>
#include <map>
#include <set>

int main(int argc, char *argv[]) {
	if (argc != 2)return -1;
	int counter = 0;
	std::vector<std::string> strings;
	std::ifstream file(argv[1]);
	std::string str;
	while (std::getline(file, str)){
		strings.push_back(str);
	}
	size_t lastLine = strings.size();
	size_t lineSize = strings[0].size();
	std::map<size_t, std::set <size_t>> sharpCollector;
	for (size_t i = 0 ; i < lastLine ; i++) {
		sharpCollector.emplace(i, std::set<size_t>{});
		for (size_t j = 0 ; j < lineSize ; j++) {
			if (strings[i].at(j) == '#')sharpCollector.at(i).insert(j);
		}
	}
	for (auto line : sharpCollector) {
		size_t actualLine = line.first;
		std::set<size_t> sharpSet = line.second;
		std::set<size_t>sharpSet2 = sharpSet;
		for (auto sharp1 : sharpSet) {
			sharpSet2.erase(sharp1);
			for (auto sharp2 : sharpSet2) {
				size_t nextLine = actualLine + sharp2 - sharp1;
				if (nextLine < lastLine && sharpCollector.count(nextLine)) {
					if (sharpCollector.at(nextLine).count(sharp1)
						&& sharpCollector.at(nextLine).count(sharp2))counter++;
				}
			}
		}
	}
	std::cout << counter << "\n";
	return 0;
}
