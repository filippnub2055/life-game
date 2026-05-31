#ifndef LIFE_WIDGET_H
#define LIFE_WIDGET_H
#include <QWidget>
#include <QTimer>
#include <QSize>
#include <QVector>

class QMouseEvent;
class QPaintEvent;

class LifeWidget: public QWidget{
    Q_OBJECT

public:
    explicit LifeWidget(QWidget *parent = nullptr);
    QSize sizeHint() const override;

public slots:
    void startSimulation();
    void stopSimulation();
    void nextGeneration();
    void clearField();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private:
    int cntAliveNeighbours(int row, int column) const;
    bool isInsideField(int row,int column) const;
    static constexpr int Rows = 25;
    static constexpr int Columns = 40;
    static constexpr int CellSize = 22;
    static constexpr int TimerInterval = 250;
    QVector <QVector <bool>> Cells;
    QTimer Timer;
};

#endif // LIFE_WIDGET_H

