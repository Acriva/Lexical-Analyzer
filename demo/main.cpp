#include "Lexical.h"



int main() {
	std::string input;
	std::string line;
	std::cout << "请输入C语言代码（输入EOF结束）：\n";
	while (std::getline(std::cin, line)) {
		input += line + "\n";
	}

	Lexer lexer(input);
	lexer.tokenize();
	lexer.printTokens();
}