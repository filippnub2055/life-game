#pragma once

#include <QMainWindow>

class LifeWidget;

class MainWindow: public QMainWindow{
public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    LifeWidget *lifeWidget;
};
