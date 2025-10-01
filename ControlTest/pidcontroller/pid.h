#ifndef PID_H
#define PID_H

#include <QObject>
#include <QDebug>
#include <QFile>
#include <QElapsedTimer>
#include <QString>
#include <QTextStream>

class pid : public QObject
{
    Q_OBJECT
public:
    explicit pid(QObject *parent = nullptr);
    ~pid();

    void Compute(float _sensor, float _target); // функция, которая выполняет вычисления за тик контроллера
public slots:
    void get(QByteArray input); // слот для выполнения регуляции
private:
    QFile *logfile;
    QElapsedTimer *timer;
    QTextStream *ts;
    float dt, kp, kd, ki, i_sum, d_preverror, t; //переменные для работы регулятора
signals:
    void setInput(float obj_input); //сигнал, который будем посылать на объект управления
    void setReference(float reference); //сигнал, который будем посылать на объект управления
};

#endif // PID_H
