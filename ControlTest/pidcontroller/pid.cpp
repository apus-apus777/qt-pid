#include "pid.h"
#include "qdatetime.h"
#include "qdebug.h"
#include "qfile.h"
#include <cmath>

pid::pid(QObject *parent)
    : QObject{parent}
{
    kp=37;
    kd=294;
    ki=0.6;
    i_sum=0;
    t=0;
    d_preverror=0;
    timer = new QElapsedTimer();
    dt=-1;
    QString filename = QString("log%1.txt").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd-hh-mm-ss-zzz"));
    logfile = new QFile(filename);
    logfile->open(QIODevice::WriteOnly);
    ts = new QTextStream(logfile);
    qDebug() << "pid created";
}

pid::~pid()
{
    logfile->close();
    delete logfile;
    delete timer;
    qDebug() << "pid destroyed";
}

void pid::Compute(float _sensor, float _target) //реализация логики pid контроллера
{
    if (dt<0)
    {
        dt=1;
        timer->start();
    }
    else
    {
        dt = (float)timer->elapsed()/20;
        if (dt>10) { dt=1; t=0; } // если потеряли связь надолго, сбрасываем коэффициент чтоб избежать перерегулирования
        timer->restart();
    }
    t+=dt*0.02;
    float error = _target-_sensor;
    float P = error * kp;
    float D = (error-d_preverror) * kd / dt;
    i_sum+=error*dt;
    float I = i_sum*ki;
    d_preverror=error;
    float inp=P+I+D;
    *ts << _sensor <<' '<<_target<<' '<<dt<<' '<<inp<<'\n';
    float u = 70-10*std::exp(-0.1*t) * ((-std::pow(t-2,2)+60*t)/100) * std::sin(t/2);
    emit setReference(u);
    emit setInput(inp);
}

void pid::get(QByteArray input)
{
    //слот, здесь получаем сигнал от датчиков объекта управления и разбираем его
    qDebug() << input.toHex(' '); // выводим то что получили для отладки
    qint8 sum = 0x00;
    for (int i=0;i<11;i++)
    {
        sum+= *(reinterpret_cast<qint8*>(input.data()+i));
    }
    qDebug() << sum;
    float sensor = *(reinterpret_cast<float*>(input.data()+2));
    float target = *(reinterpret_cast<float*>(input.data()+6));
    qDebug() << sensor <<", " <<target;
    if (sum==-1) Compute(sensor, target);
}
