//
// exp1：中缀表达式计算器（仅必做功能：二元 + - * /、括号、小数、空格）。
// 使用自编的两个栈：操作数栈 Stack<double> 与运算符栈 Stack<char>。
//

#include "../../mystl/Stack.h"

#include <cctype>
#include <cmath>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

static int precedence ( char op ) {
    if ( op == '+' || op == '-' ) return 1;
    if ( op == '*' || op == '/' ) return 2;
    return 0;
}

static bool isDigit ( unsigned char c ) { return std::isdigit ( c ) != 0; }

//成功返回空字符串，并把结果写入result；失败返回一条错误信息。
static std::string evaluate ( std::string const& expr, double& result ) {
    Stack<double> values; //操作数栈
    Stack<char> ops; //运算符栈
    std::string error;

    auto applyTop = [&]() -> bool { //取出栈顶运算符和两个操作数，计算后结果入操作数栈
        char op = ops.top();
        ops.pop();
        double b = values.top();
        values.pop();
        double a = values.top();
        values.pop();
        double c = 0;
        switch ( op ) {
            case '+': c = a + b; break;
            case '-': c = a - b; break;
            case '*': c = a * b; break;
            case '/':
                if ( b == 0.0 ) { error = "除零错误"; return false; }
                c = a / b;
                break;
            default: error = "缺运算符"; return false;
        }
        values.push ( c );
        return true;
    };

    bool expectOperand = true; //下一个有效记号应当是操作数（数值或左括号）
    bool sawToken = false;
    std::size_t i = 0;
    std::size_t n = expr.size();

    while ( i < n ) {
        unsigned char uc = static_cast<unsigned char> ( expr[i] );
        if ( std::isspace ( uc ) ) { ++i; continue; }
        char c = expr[i];

        if ( isDigit ( uc ) || c == '.' ) { //读取一个十进制数（支持多位数、小数）
            if ( !expectOperand ) { error = "缺运算符"; return error; }
            std::size_t start = i;
            bool hasDigit = false;
            bool hasDot = false;
            while ( i < n ) {
                unsigned char d = static_cast<unsigned char> ( expr[i] );
                if ( isDigit ( d ) ) { hasDigit = true; ++i; }
                else if ( expr[i] == '.' ) {
                    if ( hasDot ) { error = "数值格式错误"; return error; }
                    hasDot = true;
                    ++i;
                } else break;
            }
            if ( !hasDigit ) { error = "数值格式错误"; return error; }
            try {
                double value = std::stod ( expr.substr ( start, i - start ) );
                values.push ( value );
            } catch ( ... ) {
                error = "数值格式错误";
                return error;
            }
            expectOperand = false;
            sawToken = true;
            continue;
        }

        if ( c == '(' ) { //左括号无条件入运算符栈
            if ( !expectOperand ) { error = "缺运算符"; return error; }
            ops.push ( '(' );
            expectOperand = true;
            sawToken = true;
            ++i;
            continue;
        }

        if ( c == ')' ) { //右括号：不断归约直到弹出左括号
            if ( expectOperand ) { error = "缺操作数"; return error; }
            bool matched = false;
            while ( !ops.empty() ) {
                if ( ops.top() == '(' ) { ops.pop(); matched = true; break; }
                if ( !applyTop() ) return error;
            }
            if ( !matched ) { error = "括号不匹配"; return error; }
            expectOperand = false;
            ++i;
            continue;
        }

        if ( c == '+' || c == '-' || c == '*' || c == '/' ) {
            if ( expectOperand ) {
                if ( c == '+' || c == '-' ) error = "缺操作数（不支持一元正负号）";
                else error = "缺操作数";
                return error;
            }
            //当前运算符入栈前，先归约栈顶所有优先级不低于它的运算符（保证左结合）
            while ( !ops.empty() && ops.top() != '(' &&
                    precedence ( ops.top() ) >= precedence ( c ) ) {
                if ( !applyTop() ) return error;
            }
            ops.push ( c );
            expectOperand = true;
            sawToken = true;
            ++i;
            continue;
        }

        error = std::string ( "非法字符: " ) + c;
        return error;
    }

    if ( !sawToken ) { error = "空表达式"; return error; }
    if ( expectOperand ) { error = "缺操作数"; return error; }

    while ( !ops.empty() ) {
        if ( ops.top() == '(' ) { error = "括号不匹配"; return error; }
        if ( !applyTop() ) return error;
    }
    if ( values.size() != 1 ) { error = "缺操作数"; return error; }
    result = values.top();
    if ( result == 0.0 ) result = 0.0; //消除-0
    return "";
}

static std::string formatNumber ( double value ) {
    std::ostringstream out;
    out << std::setprecision ( 15 ) << value;
    return out.str();
}

static bool processStream ( std::istream& in ) {
    std::string line;
    bool first = true;
    while ( std::getline ( in, line ) ) {
        if ( first ) {
            first = false;
            if ( line.size() >= 3 && static_cast<unsigned char> ( line[0] ) == 0xEF &&
                 static_cast<unsigned char> ( line[1] ) == 0xBB &&
                 static_cast<unsigned char> ( line[2] ) == 0xBF )
                line.erase ( 0, 3 ); //跳过UTF-8 BOM
        }
        if ( !line.empty() && line.back() == '\r' ) line.pop_back();
        double result = 0;
        std::string error = evaluate ( line, result );
        if ( error.empty() ) std::cout << formatNumber ( result ) << '\n';
        else std::cout << error << '\n';
    }
    return true;
}

static void demo() {
    const char* cases[] = {
        "2 + 3 * (4 - 1)",
        "8 / 4 / 2",
        "10.5 + 0.5",
        "1 / (2 - 2)",
        "(1 + 2",
        "3 +",
        "2 + a"
    };
    std::cout << "== exp1 表达式计算器演示 ==\n";
    for ( const char* expr : cases ) {
        double result = 0;
        std::string error = evaluate ( expr, result );
        std::cout << expr << "  =>  ";
        if ( error.empty() ) std::cout << formatNumber ( result ) << '\n';
        else std::cout << error << '\n';
    }
    std::cout << "用法：exp1 <表达式文件>   或   exp1 -（从标准输入逐行读取）\n";
}

int main ( int argc, char** argv ) {
    std::ios::sync_with_stdio ( false );
    std::cin.tie ( nullptr );
    if ( argc == 1 ) {
        demo();
        return 0;
    }
    if ( argc == 2 && ( std::strcmp ( argv[1], "-" ) == 0 || std::strcmp ( argv[1], "--stdin" ) == 0 ) ) {
        return processStream ( std::cin ) ? 0 : 1;
    }
    if ( argc == 2 ) {
        std::ifstream in ( argv[1] );
        if ( !in ) {
            std::cerr << "无法打开输入文件: " << argv[1] << '\n';
            return 1;
        }
        return processStream ( in ) ? 0 : 1;
    }
    std::cerr << "用法: exp1 [表达式文件 | -]\n";
    return 1;
}
