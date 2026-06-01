#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <iomanip>


const std::unordered_set<std::string> keywords = {
	"auto", "break", "case", "char", "const", "continue", "default", "do",
	"double", "else", "enum", "extern", "float", "for", "goto", "if",
	"inline", "int", "long", "register", "restrict", "return", "short",
	"signed", "sizeof", "static", "struct", "switch", "typedef",
	"union", "unsigned", "void", "volatile", "while"
};

// 运算符/界符表： 词素 -> (种别码, 类型描述)
const std::unordered_map<std::string, std::pair<int, std::string>> operators = {
    // 关系运算符 (种别码4)
    {"=", {4, "关系运算符"}}, {"==", {4, "关系运算符"}},
    {"<", {4, "关系运算符"}}, {"<=", {4, "关系运算符"}},
    {">", {4, "关系运算符"}}, {">=", {4, "关系运算符"}},
    {"!=", {4, "关系运算符"}},
    // 算术运算符 (种别码3)
    {"+", {3, "算术运算符"}}, {"-", {3, "算术运算符"}},
    {"*", {3, "算术运算符"}}, {"/", {3, "算术运算符"}},
    {"%", {3, "算术运算符"}}, {"++", {3, "算术运算符"}}, {"--", {3, "算术运算符"}},
    // 界符 (种别码2)
    {";", {2, "界符"}}, {",", {2, "界符"}},
    {"(", {2, "界符"}}, {")", {2, "界符"}},
    {"{", {2, "界符"}}, {"}", {2, "界符"}},
    {"[", {2, "界符"}}, {"]", {2, "界符"}},
};

// 单词信息结构
struct Token {
    std::string lexeme;                      // 单词本身
	std::pair<int, std::string> tokenType;  // (种别码, 类型描述)
    std::string type;                       // 类型描述
	int line;                               // 行号
	int col;                                // 列号
};

class Lexer {
private:
    std::string source;
    int pos;
    int line;
    int col;
	std::vector<Token> tokens;
    // 获取当前字符
    char peek() const {
		if (pos >= source.size()) return '\0';
		return source[pos];
    }

	void advance();         // 移动到下一个字符
	void skipWhitespace();  // 跳过空白字符
	void readIdentifier();  // 读取标识符或关键字
	void readNumber();      // 读取数字
	void readOperator();    // 读取运算符或界符

public:
	Lexer(const std::string& src) : source(src), pos(0), line(1), col(1) {}
	void tokenize();            // 进行词法分析
	void printTokens() const;   // 打印所有识别的单词
};