#include "calculator.h"
#include <QtMath>
#include <QStack>
#include <cmath>
#include <limits>

// Giới hạn số chữ số tối đa
#define MAX_DIGITS 15
#define MAX_VALUE  1e15

Calculator::Calculator(QObject *parent)
    : QObject(parent)
    , m_display("0")
    , m_expression("")
    , m_currentNumber("")
    , m_lastOperator("")
    , m_newNumber(true)
    , m_calculated(false)
{
}

QString Calculator::display() const { return m_display; }

void Calculator::setDisplay(const QString &value)
{
    if (m_display != value) {
        m_display = value;
        emit displayChanged();
    }
}

QString Calculator::expression() const { return m_expression; }

void Calculator::setExpression(const QString &value)
{
    if (m_expression != value) {
        m_expression = value;
        emit expressionChanged();
    }
}

void Calculator::appendNumber(const QString &number)
{
    if (m_calculated) {
        clear();
    }

    if (m_newNumber) {
        if (number == ".") {
            setDisplay("0.");
        } else {
            setDisplay(number);
        }
        m_newNumber = false;
        return;
    }

    // Không cho nhập dấu chấm thứ 2
    if (number == "." && m_display.contains(".")) {
        return;
    }

    // Đếm số chữ số, không tính dấu - và dấu .
    QString digits = m_display;
    digits.remove('-').remove('.');
    if (number != "." && digits.length() >= MAX_DIGITS) {
        return;
    }

    if (m_display == "0" && number != ".") {
        setDisplay(number);
    } else {
        setDisplay(m_display + number);
    }
}

void Calculator::appendOperator(const QString &op)
{
    if (m_calculated) {
        m_calculated = false;
    }

    if (!m_expression.isEmpty() && !m_newNumber) {
        calculate();
    }

    // Nếu display đang báo lỗi thì không làm gì
    if (m_display == "Loi" || m_display == "So qua lon" ||
        m_display == "Khong the chia cho 0") {
        return;
    }

    m_currentNumber = m_display;
    m_lastOperator  = op;
    setExpression(m_display + " " + op);
    m_newNumber = true;
}

void Calculator::calculate()
{
    if (m_expression.isEmpty() || m_newNumber) {
        return;
    }

    QString fullExpression = m_expression + " " + m_display;

    QString evalExpr = fullExpression;
    evalExpr.replace(QString::fromUtf8("×"), "*");
    evalExpr.replace(QString::fromUtf8("÷"), "/");
    evalExpr.replace(" ", "");

    bool ok = false;
    double result = evaluateExpression(evalExpr, ok);

    // Xử lý lỗi
    if (!ok || std::isnan(result)) {
        setDisplay("Loi");
        setExpression("");
        m_newNumber  = true;
        m_calculated = true;
        return;
    }

    if (std::isinf(result)) {
        setDisplay("Khong the chia cho 0");
        setExpression("");
        m_newNumber  = true;
        m_calculated = true;
        return;
    }

    if (result > MAX_VALUE || result < -MAX_VALUE) {
        setDisplay("So qua lon");
        setExpression("");
        m_newNumber  = true;
        m_calculated = true;
        return;
    }

    // Format kết quả - dùng std::modf thay vì qRound
    QString resultStr;
    double intPart  = 0.0;
    double fracPart = std::modf(result, &intPart);

    if (std::fabs(fracPart) < 1e-9) {
        resultStr = QString::number(static_cast<long long>(intPart));
    } else {
        resultStr = QString::number(result, 'g', 10);
    }

    emit calculationComplete(fullExpression, resultStr);

    setDisplay(resultStr);
    setExpression("");
    m_newNumber    = true;
    m_calculated   = true;
    m_lastOperator = "";
}

void Calculator::clear()
{
    setDisplay("0");
    setExpression("");
    m_currentNumber = "";
    m_lastOperator  = "";
    m_newNumber     = true;
    m_calculated    = false;
}

void Calculator::clearEntry()
{
    setDisplay("0");
    m_newNumber = true;
}

void Calculator::backspace()
{
    if (m_newNumber || m_calculated) return;

    if (m_display.length() > 1) {
        m_display.chop(1);
        emit displayChanged();
    } else {
        setDisplay("0");
        m_newNumber = true;
    }
}

void Calculator::negate()
{
    if (m_display == "0") return;

    double value    = m_display.toDouble();
    value           = -value;
    double intPart  = 0.0;
    double fracPart = std::modf(value, &intPart);

    if (std::fabs(fracPart) < 1e-9) {
        setDisplay(QString::number(static_cast<long long>(intPart)));
    } else {
        setDisplay(QString::number(value, 'g', 10));
    }
}

void Calculator::percentage()
{
    if (m_display == "0") return;
    double value = m_display.toDouble() / 100.0;
    setDisplay(QString::number(value, 'g', 10));
}

double Calculator::evaluateExpression(const QString &expr, bool &ok)
{
    ok = true;
    QStack<double> values;
    QStack<QChar>  operators;

    int i   = 0;
    int len = expr.length();

    while (i < len) {
        QChar ch = expr[i];

        // Đọc số
        if (ch.isDigit() || ch == '.') {
            QString numStr;
            while (i < len && (expr[i].isDigit() || expr[i] == '.')) {
                numStr += expr[i++];
            }
            bool numOk = false;
            double num = numStr.toDouble(&numOk);
            if (!numOk) { ok = false; return 0; }
            values.push(num);
            continue;
        }

        // Số âm ở đầu hoặc sau toán tử
        if (ch == '-' && (i == 0 || (!values.isEmpty() && values.size() <= operators.size()))) {
            i++;
            QString numStr = "-";
            while (i < len && (expr[i].isDigit() || expr[i] == '.')) {
                numStr += expr[i++];
            }
            bool numOk = false;
            double num = numStr.toDouble(&numOk);
            if (!numOk) { ok = false; return 0; }
            values.push(num);
            continue;
        }

        // Toán tử
        if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {
            while (!operators.isEmpty() &&
                   getPrecedence(operators.top()) >= getPrecedence(ch)) {
                if (values.size() < 2) { ok = false; return 0; }
                QChar  op = operators.pop();
                double b  = values.pop();
                double a  = values.pop();
                values.push(applyOperator(a, b, op));
            }
            operators.push(ch);
        }

        i++;
    }

    while (!operators.isEmpty()) {
        if (values.size() < 2) { ok = false; return 0; }
        QChar  op = operators.pop();
        double b  = values.pop();
        double a  = values.pop();
        values.push(applyOperator(a, b, op));
    }

    if (values.isEmpty()) { ok = false; return 0; }
    return values.top();
}

int Calculator::getPrecedence(const QChar &op)
{
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

double Calculator::applyOperator(double a, double b, const QChar &op)
{
    switch (op.toLatin1()) {
    case '+': return a + b;
    case '-': return a - b;
    case '*': return a * b;
    case '/':
        if (b == 0.0) return std::numeric_limits<double>::infinity();
        return a / b;
    default: return 0;
    }
}
