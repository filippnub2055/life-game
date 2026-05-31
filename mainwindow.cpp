#include "mainwindow.h"
#include "life_widget.h"
#include <QFont>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), lifeWidget(new LifeWidget(this))
{
    auto *centralWidget = new QWidget(this);
    auto *mainLayout = new QVBoxLayout(centralWidget);
    auto *buttonLayout = new QHBoxLayout();
    auto *startButton = new QPushButton("start",centralWidget);
    auto *stopButton = new QPushButton("stop",centralWidget);
    auto *stepButton = new QPushButton("step", centralWidget);
    auto *clearButton = new QPushButton("clear", centralWidget);
    buttonLayout->addWidget(startButton);
    buttonLayout->addWidget(stopButton);
    buttonLayout->addWidget(stepButton);
    buttonLayout->addWidget(clearButton);
    mainLayout->addSpacing(15);
    mainLayout->addWidget(lifeWidget,0,Qt::AlignCenter);
    mainLayout->addSpacing(15);
    mainLayout->addLayout(buttonLayout);
    connect(startButton,&QPushButton::clicked,lifeWidget,&LifeWidget::startSimulation);
    connect(stopButton,&QPushButton::clicked,lifeWidget,&LifeWidget::stopSimulation);
    connect(stepButton,&QPushButton::clicked,lifeWidget,&LifeWidget::nextGeneration);
    connect(clearButton,&QPushButton::clicked,lifeWidget,&LifeWidget::clearField);
    centralWidget->setStyleSheet
            (
                "QWidget {"
                "background-color:#f5f8fc;"
                "}"
                "QPushButton {"
                " background-color: #228be6;"
                " color: white;"
                " border: none;"
                " border-radius: 6px;"
                " padding: 9px 18px;"
                " font-size: 14px;"
                "}"
                "QPushButton:hover {"
                " background-color: #1971c2;"
                "}"
                "QPushButton:pressed {"
                " background-color: #1864ab;"
                "}"
            );
    setCentralWidget(centralWidget);
    setWindowTitle("life game");
    adjustSize();
}
