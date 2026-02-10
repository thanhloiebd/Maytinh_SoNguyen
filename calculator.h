#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <QObject>
#include <QString>
#include <QStack>

class Calculator : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString display READ display WRITE setDisplay NOTIFY displayChanged)
    Q_PROPERTY(QString expression READ expression WRITE setExpression NOTIFY expressionChanged)

public:
    explicit Calculator(QObject *parent = nullptr);

    QString display() const;
    void setDisplay(const QString &value);

    QString expression() const;
    void setExpression(const QString &value);

    Q_INVOKABLE void appendNumber(const QString &number);
    Q_INVOKABLE void appendOperator(const QString &op);
    Q_INVOKABLE void calculate();
    Q_INVOKABLE void clear();
    Q_INVOKABLE void clearEntry();
    Q_INVOKABLE void backspace();
    Q_INVOKABLE void negate();
    Q_INVOKABLE void percentage();

signals:
    void displayChanged();
    void expressionChanged();
    void calculationComplete(const QString &expr, const QString &result);

private:
    QString m_display;
    QString m_expression;
    QString m_currentNumber;
    QString m_lastOperator;
    bool m_newNumber;
    bool m_calculated;

    // Thêm tham số bool &ok để báo lỗi
    double evaluateExpression(const QString &expr, bool &ok);
    int getPrecedence(const QChar &op);
    double applyOperator(double a, double b, const QChar &op);
};

#endif // CALCULATOR_H
