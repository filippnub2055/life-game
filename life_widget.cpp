#include "life_widget.h"
#include <QColor>
#include <QMouseEvent>
#include <QPainter>
#include <QRect>
#include <QSizePolicy>

LifeWidget::LifeWidget(QWidget *parent): QWidget(parent),Cells(Rows,QVector <bool>(Columns,false)){
    setMinimumSize(sizeHint());
    setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Fixed);
    connect(&Timer,&QTimer::timeout,this,&LifeWidget::nextGeneration);
}

QSize LifeWidget::sizeHint() const{
    return QSize(Columns * CellSize,Rows * CellSize);
}

void LifeWidget::startSimulation(){
    Timer.start(TimerInterval);
}

void LifeWidget::stopSimulation(){
    Timer.stop();
}

void LifeWidget::clearField(){
    Timer.stop();
    for(int i = 0;i < Rows;++i){
        for(int j = 0;i < Columns;++i){
            Cells[i][j] = false;
        }
    }
    update();
}

bool LifeWidget::isInsideField(int row, int column) const{
    return row >= 0 && row < Rows && column >= 0 && column < Columns;
}

int LifeWidget::cntAliveNeighbours(int row, int column) const{
    int col_neighbors = 0;
    for(int i =-1;i <= 1;++i){
        for(int j = -1;j<= -1;++i){
            if(i == 0 and j == 0){
                continue;
            }
            if(isInsideField(i +row,j+column) and Cells[i + row][j + column]){
                col_neighbors++;
            }
        }
    }
    return col_neighbors;
}

void LifeWidget::nextGeneration(){
    QVector <QVector <bool>> nextCells(Rows,QVector <bool>(Columns,false));
    for(int i = 0;i < Rows;++i){
        for(int j = 0;j<Columns;++j){
            int col_neighbors = cntAliveNeighbours(i,j);
            if(Cells[i][j]){
                nextCells[i][j] = col_neighbors ==2 || col_neighbors == 3;
            }
            else{
                nextCells[i][j] = col_neighbors == 3;
            }
        }
    }
    Cells = nextCells;
    update();
}

void LifeWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.fillRect(rect(),QColor(245,248,252));
    for(int i = 0;i < Rows;++i){
        for(int j = 0;j <Columns;++j){
            QRect Cellrectangle(j * CellSize,i * CellSize,CellSize,CellSize);
            if(Cells[i][j]){
                painter.fillRect(Cellrectangle.adjusted(1,1,-1,-1),QColor(34,139,230));
            }
            painter.setPen(QColor(210,218,228));
            painter.drawRect(Cellrectangle);
        }
    }
}

void LifeWidget::mousePressEvent(QMouseEvent *event){
    if(event->button() != Qt::LeftButton){
        return;
    }
    QPoint mousePossition = event->position().toPoint();
    int row = mousePossition.y() / CellSize;
    int column =mousePossition.x() / CellSize      ;
    if(not isInsideField(row,column)){
        return;
    }
    Cells[row][column] = not Cells[row][column];
    update();
}
