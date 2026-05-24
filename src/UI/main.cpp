#include "mainwindow.hpp"
#include <QApplication>
#include <QDebug>
#include <exception>
#include <iostream>

int main(int argc, char *argv[])
{
    qDebug() << "=== Starting application ===";
    
    try 
    {
        QApplication a(argc, argv);
        qDebug() << "QApplication created";
        
        MainWindow w;
        qDebug() << "MainWindow created";
        
        w.show();
        qDebug() << "MainWindow shown";
        
        qDebug() << "Starting event loop...";
        int result = a.exec();
        
        qDebug() << "Application finished with code:" << result;
        return result;
    }
    catch (...)
    {
        qDebug() << "UNKNOWN EXCEPTION";
        std::cerr << "UNKNOWN EXCEPTION" << std::endl;
        return 1;
    }
}