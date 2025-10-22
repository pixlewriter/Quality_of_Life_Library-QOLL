#pragma once
#include <vector>
#include <string>
#include <iostream>
#include <array>

namespace QOLL {

	template <typename T>
	void printVector(std::vector<T>& items, std::string seperator = ",", std::string ending = "") {
		//Print each item in the vector
		int i = 0;
		for (T item : items) {
			i++;
			if (i >= items.size()) {
				break;
			}
			std::cout << item << seperator;
		}
		std::cout << items[items.size() - 1] << ending << std::endl;
	}

	template <typename T, int S>
	void printArray(std::array<T, S>& items, std::string seperator = ",", std::string ending = "") {
		//Print each item in the vector
		int i = 0;
		for (T item : items) {
			i++;
			if (i >= items.size()) {
				break;
			}
			std::cout << item << seperator;
		}
		std::cout << items[items.size() - 1] << ending << std::endl;
	}

	template <typename T>
	void multiplyElements(int factor, std::vector<T>& items) {
		for (int i = 0; i < items.size(); i++) {
			items[i] *= factor;
		}
	}

	int getRandomNum(int min, int max);
	std::string stringToLower(std::string text);
	int rollDice(int num, std::string dice);
	std::string validateAnswer(std::string question, std::vector<std::string> answers); //TODO Overload with Regex's?
	int validateAnswer(std::string question, int start, int end);
	std::string center(std::string text, unsigned int width);


}
