#include "Lexical.h"


void Lexer::advance() {
	if (peek() == '\n') {
		line++;
		col = 1;
	}
	else {
		col++;
	}
	pos++;
}

void Lexer::skipWhitespace() {
	while (pos < source.size()) {
		char ch = peek();
		if (ch == ' ' || ch == '\t' 
			|| ch == '\n' || ch == '\r') 
			advance();
		else break;
	}
}

void Lexer::readIdentifier() {
	int startCol = col;
	int startPos = pos;
	while (pos < source.size() 
		&& (isalnum(peek()) || peek() == '_'))
		advance();

	std::string lexeme = source.substr(startPos, pos - startPos);
	std::string lowerLexeme = lexeme;
	for (char& c : lowerLexeme) c = tolower(c);

	Token tk;
	tk.lexeme = lexeme;
	tk.line = line;
	tk.col = startCol;

	if (keywords.count(lowerLexeme)) {
		tk.tokenType = { 1, lexeme };
		tk.type = "关键字";
	}
	else {
		tk.tokenType = { 6, lexeme };
		tk.type = "标识符";
	}
	tokens.push_back(tk);
}

void Lexer::readNumber() {
	int startCol = col;
	int startPos = pos;
	while (pos < source.size()
		&& (isalnum(peek()) || peek() == '_'))
		advance();
	std::string lexeme = source.substr(startPos, pos - startPos);
	
	Token tk;
	tk.lexeme = lexeme;
	tk.tokenType = { 7, lexeme };
	tk.type = "常数";
	tk.line = line;
	tk.col = startCol;
	tokens.push_back(tk);
}

void Lexer::readOperator() {
	int startCol = col;
	std::string twoChar;
	if (pos + 1 < source.size()) {
		twoChar = source.substr(pos, 2);
	}
	// 先尝试匹配双字符运算符
	if (operators.count(twoChar)) {
		std::string lexeme = twoChar;
		auto op = operators.at(lexeme);
		Token tk;
		tk.lexeme = lexeme;
		tk.tokenType = { op.first, lexeme };
		tk.type = op.second;
		tk.line = line;
		tk.col = startCol;
		tokens.push_back(tk);
		advance(); advance(); // 跳过两个字符
	}
	// 单字符运算符/界符
	else if (operators.count(std::string(1, peek()))) {
		std::string lexeme(1, peek());
		auto op = operators.at(lexeme);
		Token tk;
		tk.lexeme = lexeme;
		tk.tokenType = { op.first, lexeme };
		tk.type = op.second;
		tk.line = line;
		tk.col = startCol;
		tokens.push_back(tk);
		advance(); // 跳过一个字符
	}
	// 非法字符（错误处理）
	else {
		std::string lexeme(1, peek());
		Token tk;
		tk.lexeme = lexeme;
		tk.tokenType = { -1, lexeme };
		tk.type = "错误";
		tk.line = line;
		tk.col = startCol;
		tokens.push_back(tk);
		advance();
	}
}

void Lexer::tokenize() {
	while (pos < source.size()) {
		skipWhitespace();
		if (pos >= source.size()) break;

		char ch = peek();
		if (isalnum(ch) || ch == '_') {
			readIdentifier();
		}
		else if (isdigit(ch)) {
			readNumber();
		}
		else {
			readOperator();
		}
	}
}

void Lexer::printTokens() const {
	std::cout << "| " << std::left
		<< std::setw(17) << "单词" << "| "
		<< std::setw(25) << "二元序列" << "| "
		<< std::setw(15) << "类型" << "| "
		<< std::setw(12) << "位置" << "|" << std::endl;

	std::cout << "|----------------|----------------------|--------------|--------------|" << std::endl;

	for (const auto& tk : tokens) {
		std::cout << "| " << std::left
			<< std::setw(15) << tk.lexeme << "| ("
			<< std::setw(7) << tk.tokenType.first << ","
			<< std::setw(9) << tk.tokenType.second << ") | "
			<< std::setw(18) << tk.type << "| ("
			<< std::setw(2) << tk.line << ", "
			<< std::setw(2) << tk.col << ") |" << std::endl;
	}
}